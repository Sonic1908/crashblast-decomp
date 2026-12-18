# Crash Bandicoot Blast! (GBA) - decomp

Status: the binary is rebuilt identically from its parts. `Base`, `Object`, `Screen`,
the game class (`C02000a74`: round logic and hit detection) and most of the menus match
when compiled, vtables included: 8108 of 35,824 code bytes (22.63 %, not counting IWRAM).
The rebuild does not use that C++ yet. `make match` checks everything and shows progress.

## Usage

Copy your ROM into this folder as `baserom.gba` and run `make`.

- Expected SHA-1: `30ba9e987d909f6f497c472b266d8bcb70069b68` (94,512 bytes)
- Header: title `CRASH4-BLAST`, game code `0000`, maker `52`

Do not commit `baserom.gba` or `build/`: they contain the game.

## Binary layout

| File offset | Contents |
|---|---|
| `0x000`-`0x0BF` | header |
| `0x0C0`-`0x1BB` | ARM loader: copies itself to VRAM and decompresses from there |
| `0x1BC`-`0x1712D` | whole program, LZ77 compressed (BIOS, SWI 0x11) |
| `0x1712E`-`0x1712F` | padding |

## Decompressed program (106,868 bytes, loaded at `0x020000E0`)

| Address | Contents |
|---|---|
| `0x020000E0` | crt0: stacks, `RegisterRamReset`, IWRAM copy and jump to main |
| `0x02002D39` | main function (Thumb) |
| up to about `0x02009000` | code, mostly Thumb (estimated boundary) |
| after that | data |
| `0x02019500`-`0x02019620` | gap before the IWRAM image (probably BSS) |
| `0x02019620`-`0x0201A254` | image copied to `0x03000000` (`0xC34` bytes) |

## Compiler

C++ with `agbcp` (agbccpp, GCC 2.9), the `cp` branch of https://github.com/notyourav/agbcc.
Flags: `-O2 -mthumb-interwork -fno-rtti -fno-exceptions -fno-implement-inlines
-fno-thread-jumps`. `old_agbcp` does not match. Without `-fno-thread-jumps`, two jumps
in `base.cpp` come out differently; still to be confirmed for the whole game.

To build it, use `tools/build_agbccpp.sh` from the Crash XS decomp
(https://github.com/Almamu/CrashBandicootXS-decomp, see its INSTALL.md). Then:

    AGBCP=/path/to/tools/agbcc/bin/agbcp make match

Requires `binutils-arm-none-eabi` and `cpp` (from GCC). Symbols are in `symbols.txt`.

## Next steps

1. Decompile the classes the game creates: target spawner (`C020026d8`), HUD, targets.
2. Split the program into functions and integrate the C++ into `make`.

## Legal

This is an unofficial fan project, not affiliated with or endorsed by Vicarious Visions,
Activision or Universal. It contains no game data: no ROM, graphics, audio or text.
You need your own legally obtained copy of the game. Crash Bandicoot is a trademark
of its owner.
