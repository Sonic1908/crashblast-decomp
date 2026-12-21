// 0x02006148-0x02006197. Scene subclass tick with gravity.
typedef unsigned char u8;
struct Scene {
    u8 dead;
    u8 pad0[39];
    int y;
    u8 pad1[16];
    int limit;
    int vy;
    int hover;
    int frame;
    int lastFrame;
    u8 pad3[16];
    int delay;
};

extern "C" void FUN_02006148(Scene *s)
{
    s->delay--;
    if (s->delay <= 0) {
        int v = s->vy;
        if (v < 0) {
            s->y += v;
            if (s->y < s->limit)
                s->vy = 0;
        } else if (s->hover <= 119) {
            s->hover++;
        } else {
            v += 12;
            s->vy = v;
            s->y += v;
        }
        s->frame++;
        if (s->frame > s->lastFrame)
            s->dead = 1;
    }
}
