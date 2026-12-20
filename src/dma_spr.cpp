// 0x020037A0-0x020037FB. Queues a sprite tile copy.
typedef unsigned char u8;
typedef unsigned short u16;
struct Oam {
    u8 y;
    u8 a0b;
    u8 b2;
    u8 xhi : 1;
    u8 rot : 3;
    u8 hflip : 1;
    u8 vflip : 1;
    u8 size : 2;
    u8 rest[4];
};
struct Req {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
};
extern Oam DAT_0201973c[];
extern "C" void FUN_020088d0(void *req, void *dst, int n, int m);

extern "C" void FUN_020037a0(int idx, int a, int b, int c)
{
    Oam *t = DAT_0201973c;
    Oam *o = &t[idx];
    int v = o->rot | (o->hflip << 3) | (o->vflip << 4);
    int off = v * 32;
    t = (Oam *)((char *)t + 6);
    char *dst = (char *)t + off;
    Req r;
    r.a = a;
    r.b = b;
    r.c = -c;
    FUN_020088d0(&r, dst, 1, 8);
}
