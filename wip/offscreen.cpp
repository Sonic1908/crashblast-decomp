// 0x02003718-0x0200379F. Sprite on-screen visibility tests.
int IsOffScreen1(int x, int y, int w, int h, int flags)
{
    int f = flags & 6;
    int hw = w / 2;
    int hh = h / 2;
    int l = x - hw;
    y -= hh;
    if (f == 6) {
        l -= hw;
        y -= hh;
        w *= 2;
        h *= 2;
    }
    if (l + w > 0 && l <= 239 && y + h > 0 && y <= 159)
        return 0;
    return 1;
}

int IsOffScreen2(int x, int y, int w, int h, int flags)
{
    if ((flags & 6) == 6) {
        x -= w / 2;
        y -= h / 2;
        w *= 2;
        h *= 2;
    }
    if (x + w > 0 && x <= 239 && y + h > 0 && y <= 159)
        return 0;
    return 1;
}
