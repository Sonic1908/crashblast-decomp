// 0x020024E4-0x02002617. Interrupt handler table, key polling.
typedef unsigned short u16;
typedef unsigned char u8;
typedef volatile u16 vu16;

#define REG_IME (*(vu16 *)0x04000208)
#define REG_KEYINPUT (*(vu16 *)0x04000130)
#define HANDLERS ((int *)0x03000988)

struct Input {
    u16 prev;
    u16 held;
    u16 pressed;
    u16 released;
};
extern u8 DAT_02008ed4[];

extern "C" void FUN_020024e4(int idx, void *fn)
{
    void *f = fn;
    int i = idx;
    u16 ime = REG_IME;
    REG_IME = 0;
    if (f == 0)
        HANDLERS[i] = 0x2002571;
    else
        HANDLERS[i] = (int)f;
    REG_IME = ime;
}

extern "C" void FUN_0200252c()
{
    REG_IME = 0;
}

extern "C" int FUN_02002538()
{
    int base = 0x3000988;
    int p = base + 52;
    int def = 0x2002571;
    int top = 0x3000000;
    do {
        *(int *)p = def;
        p -= 4;
    } while (p >= base);
    *(int *)0x03007FFC = top;
    REG_IME = 1;
    return 0;
}

extern "C" void FUN_02002570()
{
}

extern "C" int FUN_02002574(Input *in)
{
    unsigned cur = 0x3ff & ~REG_KEYINPUT;
    unsigned diff = cur ^ in->prev;
    in->pressed = cur & diff;
    in->released = diff & ~cur;
    in->prev = cur;
    in->held = cur;
    return 0;
}

extern "C" int FUN_020025a0(Input *in)
{
    unsigned v = in->held;
    int d = -(int)(u16)(v & 16) >> 31 & 8;
    if (v & 32)
        d |= 4;
    if (v & 128)
        d |= 2;
    if (v & 64)
        d |= 1;
    return DAT_02008ed4[d];
}

extern "C" void FUN_020025e8(Input *in, u16 cur)
{
    unsigned diff = cur ^ in->prev;
    in->pressed = cur & diff;
    in->released = diff & ~cur;
    in->prev = cur;
    in->held = cur;
}

extern "C" int FUN_02002604()
{
    return 0x3ff & ~REG_KEYINPUT;
}
