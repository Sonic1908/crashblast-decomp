// 0x020060C8-0x020060F3. Scene subclass tick: advance when the delay expires.
typedef unsigned char u8;
struct Scene {
    u8 dead;
    u8 pad0[35];
    int pos;
    u8 pad1[20];
    int vel;
    u8 pad2[8];
    int frame;
    int lastFrame;
    u8 pad3[16];
    int delay;
};

extern "C" void FUN_020060c8(Scene *s)
{
    s->delay--;
    if (s->delay <= 0) {
        s->pos += s->vel;
        s->frame++;
        if (s->frame > s->lastFrame)
            s->dead = 1;
    }
}
