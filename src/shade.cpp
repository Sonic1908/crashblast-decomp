// 0x02003B20-0x02003B73. Scales RGB555 colors by a factor (n/256).
typedef unsigned short u16;

extern "C" void FUN_02003b20(u16 *p, int n, int scale)
{
    while (--n != -1) {
        u16 c = *p;
        int r = c & 31;
        int g = (c >> 5) & 31;
        int b = (c >> 10) & 31;
        r = ((r * scale) >> 8) & 31;
        g = ((g * scale) >> 8) & 31;
        b = ((b * scale) >> 8) & 31;
        *p = r | (g << 5) | (b << 10);
        p++;
    }
}
