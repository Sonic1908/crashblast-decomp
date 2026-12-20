// 0x0200343C-0x020034FF. Initializes sprite slot tables.
typedef unsigned char u8;
typedef unsigned short u16;

struct Oam {
    u8 y;
    u8 mode : 2;
    u8 a0b : 6;
    u8 rest[6];
};
struct OamM {
    u8 mode : 2;
    u8 r : 6;
    u8 pad[7];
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
    u8 head[4];
    u8 cur;
};

extern "C" {
void FUN_020088b4(void *src, void *dst, int ctl);
void FUN_020088b0(void *src, void *dst, int ctl);
void FUN_02000182();
}

extern SpLink DAT_02019d3c[];
extern Oam DAT_0201973c[];
extern FreeList DAT_0201a04c;

extern "C" void FUN_0200343c()
{
    int i;
    int z;
    u16 zero;
    u8 *sp = DAT_0201a04c.stack + 31;
    for (i = 31; i >= 0; i--) {
        *sp = i;
        sp--;
    }
    DAT_0201a04c.count = 0;
    zero = 0;
    FUN_020088b4(&zero, DAT_02019d3c, 0x1000188);
    int v = 191;
    SpLink *tb = DAT_02019d3c;
    int q = (int)tb + 190 * 4;
    do {
        ((SpLink *)q)->prev = v;
        v--;
        q -= 4;
    } while (q >= (int)tb);
    SpLink *last = DAT_02019d3c;
    last += 191;
    last->prev = 255;
    DAT_0201a04c.cur = 0;
    z = 0;
    FUN_020088b0(&z, DAT_0201973c, 0x1000180);
    OamM *o = (OamM *)((char *)DAT_0201973c + 1);
    for (i = 191; i >= 0; i--) {
        o->mode = 2;
        o++;
    }
    i = 0;
    u8 *h = (u8 *)&DAT_0201a04c;
    h += 36;
    do {
        *h = i - 64;
        DAT_02019d3c[*h].prev = *h;
        DAT_02019d3c[*h].next = *h;
        h++;
        i++;
    } while (i <= 3);
    FUN_02000182();
}
