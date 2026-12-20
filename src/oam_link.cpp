// 0x02003500-0x020035A3. Sprite priority / mode setters and list relink.
typedef unsigned char u8;

struct Oam {
    u8 y;
    u8 a0b;
    u8 rest[6];
};
struct Oam5 {
    u8 b[5];
    u8 d : 2;
    u8 prio : 2;
    u8 e : 4;
};
struct Oam1 {
    u8 b0;
    u8 f0 : 2;
    u8 f1 : 2;
    u8 g : 4;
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
    u8 head[4];
};

extern SpLink DAT_02019d3c[];
extern Oam DAT_0201973c[];
extern FreeList DAT_0201a04c;

extern "C" void FUN_02003500(int idx, unsigned v)
{
    v >>= 4;
    Oam *ot = DAT_0201973c;
    ((Oam5 *)&ot[idx])->prio = v;
    u8 *hb = (u8 *)&DAT_0201a04c;
    hb += 36;
    u8 h = hb[v];
    SpLink *t = DAT_02019d3c;
    SpLink *e = &t[idx];
    u8 p = e->prev;
    u8 n = e->next;
    t[n].prev = p;
    t[p].next = n;
    e->next = h;
    SpLink *s = &t[h];
    e->prev = s->prev;
    t[s->prev].next = idx;
    s->prev = idx;
}

extern "C" void FUN_02003564(int idx, unsigned v)
{
    Oam *ot = DAT_0201973c;
    ((Oam1 *)&ot[idx])->f1 = (v & 0xC0) >> 6;
}

extern "C" void FUN_02003584(int idx, unsigned v)
{
    Oam *ot = DAT_0201973c;
    ((Oam1 *)&ot[idx])->f0 = (v & 6) >> 1;
}
