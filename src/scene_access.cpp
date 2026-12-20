// 0x020061D0-0x02006297. Scene subclass accessors.
typedef unsigned char u8;
struct Scene {
    u8 dead;
    u8 pad0[11];
    u8 rect[24];
    int x;
    int y;
    int z;
    int f48;
    int f52;
    u8 pad1[16];
    int frame;
    int lastFrame;
    int pad2;
    int f84;
    int f88;
    int pad3;
    int delay;
};
struct Pt {
    int x, y, z;
};
struct Entry {
    u8 pad[20];
    signed char v;
    u8 pad2[3];
};
struct State {
    int a, b;
    int kind;
};
extern "C" {
void FUN_02003500(int h, int v);
bool FUN_02005184(void *r, int x, int y);
}
extern Entry DAT_0200a4c4[];

extern "C" int FUN_020061d0(Scene *s)
{
    return s->lastFrame;
}

extern "C" int FUN_020061d4(Scene *s)
{
    return 100 * s->frame / s->lastFrame;
}

extern "C" void FUN_020061e8(Scene *s, int p)
{
    if (s->f88 != -1)
        FUN_02003500(s->f88, p << 4);
    FUN_02003500(s->f84, p << 4);
}

extern "C" void FUN_02006210(Scene *s, Pt *out)
{
    int *p = &s->x;
    out->x = s->x;
    out->y = p[1];
    out->z = p[2];
}

extern "C" int FUN_02006224(Scene *s, Pt *pt)
{
    if (s->delay <= 0) {
        int d = pt->z - s->z;
        int a = (d ^ (d >> 31)) - (d >> 31);
        if (a <= 0xfff) {
            if (FUN_02005184(s->rect, pt->x - s->f48, pt->y - s->f52))
                return 1;
        }
    }
    return 0;
}

extern "C" int FUN_0200626c(State *st)
{
    int r = 0;
    if (st->kind == 8)
        r = 1;
    return r;
}

extern "C" int FUN_02006280(State *st)
{
    return DAT_0200a4c4[st->kind].v;
}
