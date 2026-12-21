// 0x020063B0-0x02006437. Computes a clip box from a scroll object.
struct Box {
    int w[8];
};
struct Obj {
    int w[16];
};

extern "C" void FUN_020063b0(Box *b0, Obj *o0)
{
    Box *b = b0;
    Obj *o = o0;
    int *p;
    int *q;
    int *r;
    int i;
    int m;
    int c1 = 480;
    int c2 = 320;
    if (o == 0)
        goto fill;
    switch (o->w[5]) {
    case 0:
    fill:
        p = &b->w[2];
        q = &b->w[3];
        i = 1;
        do {
            *p = c1;
            *q = c2;
            q += 2;
            p += 2;
            i--;
        } while (i >= 0);
        break;
    case 1:
        r = &o->w[6];
        b->w[2] = o->w[6] - 4;
        b->w[4] = r[2] + 4;
        goto mid;
    case 2:
        r = &o->w[6];
        b->w[4] = o->w[6] - 4;
        b->w[2] = r[2] + 4;
    mid:
        m = (r[3] + r[1]) / 2;
        b->w[5] = m;
        b->w[3] = m;
        break;
    }
    b->w[3] += 2;
    b->w[5] += 2;
}
