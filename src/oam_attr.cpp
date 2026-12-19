// 0x020035A4-0x02003613. OAM attribute accessors.
typedef unsigned char u8;
typedef unsigned short u16;

struct Oam {
    u8 y;
    u8 a0b;
    u16 x : 9;
    u16 a1b : 7;
    u16 tile : 10;
    u16 a2b : 6;
    u16 pad;
};
struct OamA {
    u8 b[3];
    u8 xhi : 1;
    u8 rot : 3;
    u8 hflip : 1;
    u8 vflip : 1;
    u8 size : 2;
};
struct OamP {
    u8 b[5];
    u8 tilehi : 4;
    u8 pal : 4;
};

extern Oam DAT_0201973c[];

extern "C" void FUN_020035a4(int idx, unsigned flags)
{
    Oam *t = DAT_0201973c;
    OamA *o = (OamA *)&t[idx];
    o->hflip = flags & 1;
    o->vflip = (flags >> 1) & 1;
}

extern "C" void FUN_020035d8(int idx, unsigned pal)
{
    Oam *t = DAT_0201973c;
    u8 *o = (u8 *)&t[idx];
    u8 v = (pal & 0xF000) >> 8;
    u8 old = o[5] & 15;
    o[5] = old | v;
}

extern "C" void *FUN_020035f8(int idx)
{
    Oam *t = DAT_0201973c;
    return (char *)0x06010000 + t[idx].tile * 32;
}
