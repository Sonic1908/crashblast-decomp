// 0x02006198-0x020061CF. Scene subclass constructor.
struct Scene {
    int w[32];
};
extern "C" Scene *FUN_02005abc(Scene *s);

extern "C" Scene *FUN_02006198(Scene *s)
{
    FUN_02005abc(s);
    s->w[1] = 0x020191B0;
    int h = s->w[8] / 2;
    int y = s->w[10];
    int a = y - h;
    s->w[15] = a;
    y += h;
    s->w[10] = y;
    s->w[16] = (a - y) / 60;
    s->w[19] = 240;
    return s;
}
