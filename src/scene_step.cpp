// 0x020062F4-0x0200630B. Frame counter.
typedef unsigned char u8;
struct Scene {
    int w[40];
};

extern "C" void FUN_020062f4(Scene *s)
{
    s->w[18]++;
    if (s->w[18] > s->w[19])
        *(u8 *)s = 1;
}

