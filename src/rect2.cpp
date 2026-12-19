// 0x020051F8-0x0200530F. Rect intersection/overlap and keypad wake-up helpers.
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
void FUN_020024e4(int irq, void *handler);
extern u8 DAT_0201959c;
extern u16 DAT_0201959e;
}

#define REG_KEYCNT (*(volatile u16 *)0x04000132)
#define REG_IE (*(volatile u16 *)0x04000200)
#define REG_IME (*(volatile u16 *)0x04000208)

struct Rect {
    int left, top, right, bottom;
    void Intersect(const Rect *a, const Rect *b);
    bool Overlaps(const Rect *other);
};

void Rect::Intersect(const Rect *a, const Rect *b)
{
    int v = b->top;
    if (v < a->top)
        v = a->top;
    top = v;
    v = b->bottom;
    if (v > a->bottom)
        v = a->bottom;
    bottom = v;
    v = b->left;
    if (v < a->left)
        v = a->left;
    left = v;
    int w = b->right;
    if (w > a->right)
        w = a->right;
    right = w;
}

bool Rect::Overlaps(const Rect *o)
{
    if (!(top < o->bottom && bottom > o->top && left < o->right && right > o->left))
        return 0;
    return 1;
}

void KeyIrq();

void WaitForKey()
{
    REG_KEYCNT = DAT_0201959e | 0xC000;
    FUN_020024e4(12, (void *)KeyIrq);
    REG_IE |= 0x1000;
    DAT_0201959c = 1;
    asm("swi 3");
}

void KeyIrq()
{
}

void CancelKeyWait()
{
    if (DAT_0201959c) {
        u16 ime = REG_IME;
        REG_IME = 0;
        REG_IE &= 0xEFFF;
        REG_IME = ime;
        FUN_020024e4(12, 0);
        REG_KEYCNT = 0;
        DAT_0201959c = 0;
    }
}

void WaitForKey2()
{
    WaitForKey();
}

void SetKeyMask(u16 mask)
{
    DAT_0201959e = mask;
}
