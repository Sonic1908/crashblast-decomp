#!/usr/bin/env python3
"""Splits and rebuilds Crash Bandicoot Blast! (GBA, multiboot).

  rom.py extract   baserom.gba -> build/loader.bin, program.bin, iwram.bin
  rom.py build     build/*.bin -> build/crashblast.gba, and verifies the SHA-1
"""
import hashlib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build"
SHA1 = "30ba9e987d909f6f497c472b266d8bcb70069b68"

LZ_OFFSET = 0x1BC        # start of the LZ77 stream inside the file
LOAD_ADDR = 0x020000E0   # load address of the decompressed program
IWRAM_OFF = 0x19540      # 0x02019620 - LOAD_ADDR; copied to 0x03000000
ROM_SIZE = 0x17130


def decompress(data, start):
    """BIOS LZ77 (type 0x10)."""
    if data[start] != 0x10:
        sys.exit("no LZ77 stream at the expected position")
    size = int.from_bytes(data[start + 1:start + 4], "little")
    pos = start + 4
    out = bytearray()
    while len(out) < size:
        flags = data[pos]
        pos += 1
        for bit in range(8):
            if len(out) >= size:
                break
            if flags & (0x80 >> bit):
                a, b = data[pos], data[pos + 1]
                pos += 2
                disp = ((a & 15) << 8 | b) + 1
                for _ in range((a >> 4) + 3):
                    out.append(out[-disp])
            else:
                out.append(data[pos])
                pos += 1
    return bytes(out)


def compress(src):
    """Reproduces the original compressor: greedy, nearest match,
    minimum distance 2 (VRAM safe)."""
    size = len(src)
    out = bytearray([0x10]) + size.to_bytes(3, "little")
    table = {}
    added = i = 0
    while i < size:
        flag_pos = len(out)
        out.append(0)
        for bit in range(8):
            if i >= size:
                break
            while added < i:
                table.setdefault(src[added:added + 3], []).append(added)
                added += 1
            best = best_disp = 0
            limit = min(18, size - i)
            for j in reversed(table.get(src[i:i + 3], [])):
                disp = i - j
                if disp > 4096:
                    break
                if disp < 2:
                    continue
                n = 0
                while n < limit and src[j + n] == src[i + n]:
                    n += 1
                if n > best:
                    best, best_disp = n, disp
                if best == limit:
                    break
            if best >= 3:
                out[flag_pos] |= 0x80 >> bit
                value = (best - 3) << 12 | (best_disp - 1)
                out += value.to_bytes(2, "big")
                i += best
            else:
                out.append(src[i])
                i += 1
    return bytes(out)


def sha1(data):
    return hashlib.sha1(data).hexdigest()


def extract():
    rom = (ROOT / "baserom.gba").read_bytes()
    if sha1(rom) != SHA1:
        sys.exit(f"baserom.gba does not match: {sha1(rom)} (expected {SHA1})")
    program = decompress(rom, LZ_OFFSET)
    BUILD.mkdir(exist_ok=True)
    (BUILD / "loader.bin").write_bytes(rom[:LZ_OFFSET])
    (BUILD / "program.bin").write_bytes(program[:IWRAM_OFF])
    (BUILD / "iwram.bin").write_bytes(program[IWRAM_OFF:])
    print(f"extracted: {len(program)} bytes decompressed")


def build():
    loader = (BUILD / "loader.bin").read_bytes()
    program = (BUILD / "program.bin").read_bytes() + (BUILD / "iwram.bin").read_bytes()
    rom = loader + compress(program)
    rom += bytes(max(0, ROM_SIZE - len(rom)))
    (BUILD / "crashblast.gba").write_bytes(rom)
    ok = sha1(rom) == SHA1
    print("crashblast.gba: OK" if ok else f"crashblast.gba: MISMATCH ({sha1(rom)})")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    actions = {"extract": extract, "build": build}
    if len(sys.argv) != 2 or sys.argv[1] not in actions:
        sys.exit(__doc__)
    actions[sys.argv[1]]()
