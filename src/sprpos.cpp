// 0x020037FC-0x02003823. Positions a sprite with its per-slot offset removed.
typedef unsigned char u8;
struct F {
    u8 a : 1;
    u8 v : 6;
    u8 b : 1;
    u8 pad[3];
};
struct SpLink {
    u8 x;
    u8 y;
    u8 prev;
    u8 next;
};
extern SpLink DAT_02019d3c[];
extern "C" int FUN_02000174(int idx, int x, int y);

extern "C" int FUN_020037fc(int idx, int x, int y)
{
    SpLink *t = DAT_02019d3c;
    SpLink *e = &t[idx];
    return FUN_02000174(idx, x - ((F *)&e->x)->v, y - ((F *)&e->y)->v);
}
