// 0x02006090-0x020060C7. Scene subclass destructor.
typedef unsigned char u8;
typedef void (*Fn)(void *, int);

struct Vt {
    int pad0[2];
    short off;
    short pad1;
    Fn fn;
};
struct Owner {
    u8 pad[72];
    Vt *vt;
};
struct Scene {
    int w[40];
};
extern "C" {
void FUN_02005c84(Scene *s, int flags);
}

extern "C" void FUN_02006090(Scene *s, int flags)
{
    s->w[1] = 0x02019140;
    Owner *o = (Owner *)s->w[33];
    if (o) {
        Vt *t = o->vt;
        t->fn((char *)o + t->off, 3);
    }
    FUN_02005c84(s, flags);
}
