// 0x020033C4-0x0200343B. Returns a sprite slot to the free list.
typedef unsigned char u8;

struct OamB {
    u8 y;
    u8 mode : 2;
    u8 a0b : 6;
    u8 xlo;
    u8 xhi : 1;
    u8 rot : 3;
    u8 hflip : 1;
    u8 vflip : 1;
    u8 size : 2;
    u8 rest[4];
};

struct SpLink {
    u8 b0;
    u8 flags;
    u8 prev;
    u8 next;
};

struct FreeList {
    u8 stack[32];
    int count;
    int pad;
    u8 head;
};

extern SpLink DAT_02019d3c[];
extern OamB DAT_0201973c[];
extern FreeList DAT_0201a04c;

extern "C" void FUN_020033c4(int idx)
{
    SpLink *t = DAT_02019d3c;
    SpLink *e = t + idx;
    if ((e->flags >> 7) != 0) {
        OamB *o = &DAT_0201973c[idx];
        u8 v = o->rot;
        v |= o->hflip << 3;
        v |= o->vflip << 4;
        DAT_0201a04c.stack[--DAT_0201a04c.count] = v;
    }
    DAT_0201973c[idx].mode = 2;
    u8 p = e->prev;
    u8 n = e->next;
    t[n].prev = p;
    t[p].next = n;
    e->prev = DAT_0201a04c.head;
    DAT_0201a04c.head = idx;
}
