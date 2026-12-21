// 0x02006038-0x0200608F. Scene subclass tick that calls a draw hook.
typedef unsigned char u8;
typedef void (*Hook)(void *, void *, int, int);

struct Vt {
    int pad0[4];
    short off;
    short pad1;
    Hook fn;
};
struct Owner {
    u8 pad[72];
    Vt *vt;
};
struct Scene {
    int w[40];
};
#define DEAD(s) (*(u8 *)(s))

extern "C" void FUN_02006038(Scene *s)
{
    s->w[9] += s->w[15];
    int v = s->w[15];
    int x = s->w[12];
    if (v < 0)
        v = s->w[5];
    else
        v = s->w[3];
    v += v / 2;
    x += v;
    Owner *o = (Owner *)s->w[33];
    Vt *t = o->vt;
    t->fn((char *)o + t->off, (char *)s + 100, x >> 8, s->w[13] >> 8);
    s->w[18]++;
    if (s->w[18] > s->w[19])
        DEAD(s) = 1;
}
