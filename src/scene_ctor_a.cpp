// 0x020060F4-0x02006147 and 0x02006198-0x020061CF. Scene subclass constructors.
#define ABS(x) (((x) ^ ((x) >> 31)) - ((x) >> 31))
#define SIGN(v) (1 - (((unsigned)(v) >> 31) << 1))

struct Scene {
    int w[32];
};
extern "C" Scene *FUN_02005abc(Scene *s);

extern "C" Scene *FUN_020060f4(Scene *s)
{
    FUN_02005abc(s);
    s->w[1] = 0x02019178;
    int h = s->w[7] / 2;
    int x = s->w[9];
    x += SIGN(x) * h;
    s->w[9] = x;
    int d = SIGN(x) * -341;
    s->w[15] = d;
    s->w[19] = (ABS(x) * 2) / d;
    return s;
}
