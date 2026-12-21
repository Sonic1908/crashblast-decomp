#!/usr/bin/env python3
"""Compiles the C++ with agbcp, compares it with the original program and shows progress.

Usage: AGBCP=/path/to/agbcp make match
"""
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "match"
LOAD = 0x020000E0
CODE_END = 0x02008CD0       # end of the main program's code
CODE_SIZE = CODE_END - LOAD
AS = ["arm-none-eabi-as", "-mcpu=arm7tdmi", "-mthumb-interwork"]
FLAGS = ["-quiet", "-mthumb-interwork", "-fno-rtti", "-fno-exceptions",
         "-fno-implement-inlines", "-fno-thread-jumps", "-O2"]

# Symbols not decompiled yet. Names that carry their address
# (FUN_, DAT_, Mxxxxxxxx, Cxxxxxxxx) resolve automatically.
KNOWN = {
    "__builtin_new": 0x0200055C, "__builtin_delete": 0x02000550,
    "_call_via_r1": 0x020088E8, "_call_via_r2": 0x020088EC, "_call_via_r4": 0x020088F4, "_call_via_r5": 0x020088F8, "_._9C02008250": 0x020081E8, "_._6Object": 0x02003A30, "__6Object": 0x02003A50, "__divsi3": 0x02000164, "ProcessInput__9C02004ce4": 0x02004CC8, "ProcessInput__9C02004d90": 0x02004D5C, "Update__9C02004e5c": 0x02004E08,
    "ProcessInput__9C02005abc": 0x020062F4, "Update__9C02005abc": 0x02006298, "M2006210__9C02005abc": 0x02006210, "M02005310__11C02005418": 0x02005310, "ProcessInput__9C02003eac": 0x02003F78, "ProcessInput__9C0200056c": 0x02000678, "Update__9C02004ef8": 0x02004EC4, "__9C02008250": 0x02008250, "__7AnimObjPv": 0x020015EC,
    "__4Base": 0x020039FC, "_._4Base": 0x0200399C,
    "AddChild__4BaseP6Object": 0x02003978, "RemoveChild__4BaseP6Object": 0x02003920,
    "ProcessInput__4Base": 0x020038B8, "Update__4Base": 0x0200388C,
    "Draw__4Base": 0x02003860, "ProcessInput__6Object": 0x02003A2C,
    "Update__6Object": 0x02003A28, "Draw__6Object": 0x02003A24,
}
KNOWN_DATA = {"_vt.6Object": 0x02018E58, "_vt.4Menu": 0x02019248,
              "_vt.9C02004ce4": 0x02018EA8, "_vt.9C02004d90": 0x02018ED0,
              "_vt.9C02004e5c": 0x02018EF8, "_vt.9C02004ef8": 0x02018F20,
              "_vt.9C020040e0": 0x02018F98, "_vt.9C020041d8": 0x02018F70,
              "_vt.9C02004a68": 0x02019010, "_vt.9C02004ae0": 0x02019038,
              "_vt.9C02004c44": 0x02018E80, "_vt.9C02003d38": 0x02018FE8,
              "_vt.9C02003eac": 0x02018FC0, "_vt.9C0200056c": 0x02018CE0}
KNOWN.update({
    "ProcessInput__4Menu": 0x02006818, "Update__4Menu": 0x020067C0, "Draw__4Menu": 0x0200678C,
    "MoveCursor__4Menui": 0x0200671C, "AddItem__4MenuP4Item": 0x02006774,
    "__4Menu": 0x02006954, "_._4Menu": 0x020068C0, "Reset__4Menu": 0x02006930,
    "__9C02006558": 0x02006558, "Update__9C02006558": 0x02006638,
    "Draw__9C02006558": 0x020065FC, "_._9C02006558": 0x02006698,
    "Get__6Repeat": 0x02006DB8, "_._9C02005428": 0x0200587C,
    "_._9C02006e28": 0x02008C88, "_._9C02006f64": 0x02008C94, "_._9C02006ffc": 0x02008CA0,
    "_._9C02007058": 0x02008CAC, "_._9C020070a0": 0x02008CB8,
    "_._9C020072e8": 0x02008CC4,
})

# unit: (code address, functions (name, address, size), vtables (class, address))
UNITS = {
    "game": (0x02000A74, [("C02000a74", 0x02000A74, 1064)], [("9C02000a74", 0x02018D08)]),
    "anim": (0x020015A0, [("C020015a0::Advance", 0x020015A0, 40)], []),
    "refcount": (0x02002268, [("Release", 0x02002268, 52)], []),
    "input2": (0x02002650, [("Input accessors", 0x02002650, 64)], []),
    "shot": (0x0200207C, [("C02001f44 methods", 0x0200207C, 492)], [("9C02001f44", 0x02018DB8)]),
    "font": (0x02001B78, [("C02001b78::Width, Classify", 0x02001B78, 180)], []),
    "fontacc": (0x02001C98, [("C02001c98 accessors", 0x02001C98, 44)], []),
    "bgoffset": (0x020003FC, [("SetBgOffset", 0x020003FC, 76)], []),
    "display": (0x020036F4, [("EnableDisplay", 0x020036F4, 36)], []),
    "hud_score1": (0x020040E0, [("C020040e0", 0x020040E0, 248)], []),
    "hud_score2": (0x020041D8, [("C020041d8", 0x020041D8, 420)], []),
    "hud_info": (0x02004A68, [("C02004a68, C02004ae0", 0x02004A68, 296)], []),
    "hud_name": (0x02004C24, [("C02004c44", 0x02004C24, 164)], []),
    "label_base": (0x02004EF8, [("C02004ef8 base", 0x02004EF8, 152)], [("9C02004ef8", 0x02018F20)]),
    "sprite": (0x02004F90, [("C02004f90", 0x02004F90, 360)], [("9C02004f90", 0x02019060)]),
    "slots": (0x020050F8, [("Slots and Rect", 0x020050F8, 256)], []),
    "sound": (0x02003CBC, [("Sound state", 0x02003CBC, 124)], []),
    "hud_ammo_text": (0x02003D38, [("C02003d38", 0x02003D38, 372)], []),
    "ammo_ctor": (0x02003EAC, [("C02003eac ctor", 0x02003EAC, 204)], []),
    "ammo_update": (0x02004B90, [("C02003eac Update/dtor", 0x02004B90, 148)], [("9C02003eac", 0x02018FC0)]),
    "bg_scene": (0x020009E0, [("C0200056c Draw/Update/dtor", 0x020009E0, 148)], [("9C0200056c", 0x02018CE0)]),
    "label_dtors": (0x02008AD0, [("HUD label destructors", 0x02008AD0, 168)], [("9C02004ce4", 0x02018EA8), ("9C02004d90", 0x02018ED0), ("9C02004e5c", 0x02018EF8)]),
    "scene_dtor": (0x02005C84, [("C02005abc destructor", 0x02005C84, 208)], [("9C02005abc", 0x020191E8)]),
    "rect2": (0x020051F8, [("Rect and keypad wake helpers", 0x020051F8, 280)], []),
    "table_ctor": (0x02005418, [("C02005418", 0x02005418, 16)], []),
    "oam": (0x02003614, [("OAM helpers", 0x02003614, 224)], []),
    "option_cursor": (0x02006438, [("CursorStep1", 0x02006438, 144), ("CursorStep2", 0x020064C8, 144)], []),
    "scene_step": (0x020062F4, [("SceneStep", 0x020062F4, 24)], []),
    "res_release": (0x0200630C, [("ResRelease", 0x0200630C, 88)], []),
    "time_split": (0x02006364, [("SplitTime", 0x02006364, 76)], []),
    "scene_hook": (0x02006038, [("SceneHookTick", 0x02006038, 88)], []),
    "scene_dtor2": (0x02006090, [("SceneDtor2", 0x02006090, 56)], []),
    "scene_ctor_a": (0x020060F4, [("SceneCtorA", 0x020060F4, 84)], []),
    "scene_fall": (0x02006148, [("SceneFall", 0x02006148, 80)], []),
    "scene_ctor_b": (0x02006198, [("SceneCtorB", 0x02006198, 56)], []),
    "scene_tick": (0x020060C8, [("SceneTick", 0x020060C8, 44)], []),
    "scene_access": (0x020061D0, [("Scene accessors", 0x020061D0, 200)], []),
    "ime_off": (0x0200252C, [("DisableIme", 0x0200252C, 12)], []),
    "animobj": (0x020015EC, [("AnimObj::AnimObj", 0x020015EC, 68), ("FreeIfSet", 0x02001630, 16)], []),
    "shade": (0x02003B20, [("ShadeColors", 0x02003B20, 84)], []),
    "palette": (0x02003B74, [("PalDma1", 0x02003B74, 88), ("PalDma2", 0x02003BCC, 48), ("PalDma3", 0x02003BFC, 80), ("PalReload", 0x02003C4C, 52), ("PalFadeStep", 0x02003C80, 60)], []),
    "dma_spr": (0x020037A0, [("SpriteTileCopy", 0x020037A0, 92)], []),
    "sprpos": (0x020037FC, [("SpritePos", 0x020037FC, 40)], []),
    "sprcount": (0x02003824, [("SpriteCount", 0x02003824, 60)], []),
    "oam_link": (0x02003500, [("SetPriority", 0x02003500, 100), ("SetObjMode", 0x02003564, 32), ("SetGfxMode", 0x02003584, 32)], []),
    "oam_attr": (0x020035A4, [("SetFlip", 0x020035A4, 48), ("SetPalette", 0x020035D8, 32), ("GetTileAddr", 0x020035F8, 24)], []),
    "freeslot": (0x020033C4, [("FreeSlot", 0x020033C4, 120)], []),
    "trig": (0x0200539C, [("Sine/cosine lookup", 0x0200539C, 124)], []),
    "circle": (0x02005310, [("Table builder", 0x02005310, 140)], []),
    "label": (0x02004CC8, [("HUD labels", 0x02004CC8, 560)], []),
    "popup": (0x020032D8, [("C02003358", 0x020032D8, 236)], [("9C02003358", 0x02018E08)]),
    "release": (0x020015C8, [("C020015c8::~C020015c8", 0x020015C8, 36)], []),
    "input": (0x02002690, [("Input::Pressed, Unk4, Held", 0x02002690, 72)], []),
    "percent": (0x020061D4, [("C020061d4::M020061d4", 0x020061D4, 20)], []),
    "tick": (0x020062F4, [("C020062f4::M020062f4", 0x020062F4, 24)], []),
    "decode": (0x02007960, [("Decode", 0x02007960, 32)], []),
    "base": (0x02003860, [("Base", 0x02003860, 452)], [("4Base", 0x02018E30)]),
    "object": (0x02003A24, [("Object", 0x02003A24, 72)], [("6Object", 0x02018E58)]),
    "screen": (0x02000E9C, [("Screen::Screen", 0x02000E9C, 140),
                            ("Screen::ProcessInput", 0x02000F28, 596),
                            ("Screen::ChangeState", 0x0200117C, 664),
                            ("Screen::~Screen", 0x02001414, 144)],
               [("6Screen", 0x02018D30)]),
    "menu": (0x0200671C, [("Menu", 0x0200671C, 684)], [("4Menu", 0x02019248)]),
    "submenu": (0x02006558, [("C02006558", 0x02006558, 452)], [("9C02006558", 0x02019220)]),
    "repeat": (0x02006DB8, [("Repeat", 0x02006DB8, 68)], []),
    "menus": (0x02006E08, [("C02006e28, C02006f64, C02006ffc", 0x02006E08, 568)],
              [("9C02006e28", 0x02019388), ("9C02006f64", 0x020193B0),
               ("9C02006ffc", 0x020193D8)]),
    "title": (0x02007040, [("C02007058", 0x02007040, 96)], [("9C02007058", 0x02019400)]),
    "levels": (0x020070A0, [("C020070a0", 0x020070A0, 584)], [("9C020070a0", 0x02019428)]),
    "players": (0x020072E8, [("C020072e8", 0x020072E8, 548)], [("9C020072e8", 0x02019450)]),
    "pause": (0x0200750C, [("C0200750c", 0x0200750C, 484)], [("9C0200750c", 0x02019478)]),
    "promo": (0x020076F0, [("C02007800", 0x020076F0, 400)], [("9C02007800", 0x020194A0)]),
}
PENDING = set()               # written but not matching yet


def symbols_for(obj):
    out = subprocess.run(["arm-none-eabi-nm", "-u", obj], check=True,
                         capture_output=True, text=True).stdout.split()
    lines = []
    for name in (x for x in out if x != "U"):
        hit = (re.match(r"(FUN_|DAT_|M)([0-9a-f]{8})", name)
               or re.match(r".*?(C)([0-9a-f]{8})", name))
        if name in KNOWN:
            addr, kind = KNOWN[name], "thumb_set"
        elif name in KNOWN_DATA:
            addr, kind = KNOWN_DATA[name], "set"
        elif hit:
            addr = int(hit.group(2), 16)
            kind = "set" if hit.group(1) == "DAT_" else "thumb_set"
        else:
            sys.exit(f"symbol with no address: {name}")
        lines.append(f"\t.global {name}\n\t.{kind} {name}, {addr:#x}\n")
    return "".join(lines)


def run(*args):
    subprocess.run([str(a) for a in args], check=True)


def update_readme(matched):
    """Rewrites the progress block of README.md (between the progress markers)."""
    readme = Path(__file__).resolve().parent.parent / "README.md"
    text = readme.read_text()
    start, end = "<!-- progress -->", "<!-- /progress -->"
    if start not in text or end not in text:
        return
    pct = 100 * matched / CODE_SIZE
    filled = round(pct / 100 * 40)
    bar = "#" * filled + "-" * (40 - filled)
    block = (f"{start}\n```\n[{bar}] {pct:.2f} %\n```\n"
             f"{matched} of {CODE_SIZE:,} code bytes matched (IWRAM not counted).\n{end}")
    head, rest = text.split(start, 1)
    tail = rest.split(end, 1)[1]
    readme.write_text(head + block + tail)


def main():
    agbcp = os.environ.get("AGBCP") or sys.exit("set AGBCP to the path of agbcp")
    program = (ROOT / "build/program.bin").read_bytes()
    OUT.mkdir(parents=True, exist_ok=True)
    matched = 0
    failed = False
    for name, (text, functions, tables) in UNITS.items():
        base = OUT / name
        ii, s, o = f"{base}.ii", f"{base}.s", f"{base}.o"
        run(os.environ.get("CPP", "cpp"), "-nostdinc", "-undef", "-I", ROOT / "include",
            "-x", "c++", ROOT / "src" / f"{name}.cpp", "-o", ii)
        run(agbcp, *FLAGS, ii, "-o", s)
        with open(s, "a") as f:
            f.write("\t.text\n\t.align 2, 0\n")
        run(*AS, s, "-o", o)
        Path(f"{base}_syms.s").write_text(symbols_for(o))
        run(*AS, f"{base}_syms.s", "-o", f"{base}_syms.o")
        sections = "".join(f".vt{i} {addr:#x} : {{ *(.gnu.linkonce.d._vt.{cls}) }} "
                           for i, (cls, addr) in enumerate(tables))
        Path(f"{base}.ld").write_text(
            f"SECTIONS {{ .text {text:#x} : {{ {o}(.text) }} {sections}"
            "/DISCARD/ : { *(.gnu.linkonce.d.*) } }")
        run("arm-none-eabi-ld", "-T", f"{base}.ld", o, f"{base}_syms.o", "-o", f"{base}.elf")
        run("arm-none-eabi-objcopy", "-O", "binary", "-j", ".text",
            f"{base}.elf", f"{base}.text.bin")
        code = Path(f"{base}.text.bin").read_bytes()
        for label, addr, size in functions:
            ok = code[addr - text:addr - text + size] == program[addr - LOAD:addr - LOAD + size]
            if ok:
                matched += size
                print(f"{label}: MATCH ({size} bytes)")
            elif label in PENDING:
                print(f"{label}: pending ({size} bytes)")
            else:
                failed = True
                print(f"{label}: MISMATCH")
        for i, (cls, addr) in enumerate(tables):
            run("arm-none-eabi-objcopy", "-O", "binary", "-j", f".vt{i}",
                f"{base}.elf", f"{base}.vt.bin")
            vt = Path(f"{base}.vt.bin").read_bytes()
            if not vt or vt != program[addr - LOAD:addr - LOAD + len(vt)]:
                failed = True
                print(f"{name}: vtable of {cls} MISMATCH")
    print(f"progress: {matched} of {CODE_SIZE} code bytes "
          f"({100 * matched / CODE_SIZE:.2f} %), not counting IWRAM")
    update_readme(matched)
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
