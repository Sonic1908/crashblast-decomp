// 0x02003B74-0x02003CB9. Palette upload helpers (DMA with CpuSet fallback).
typedef unsigned short u16;
typedef unsigned int u32;

struct DmaRegs {
    const void *src;
    void *dst;
    u32 cnt;
};
#define REG_DMA3 (*(volatile DmaRegs *)0x040000D4)

struct PalState {
    int dmaOff;
    u32 flags;
    int step;
    int pos;
    char *buffer;
    int f20;
};
extern PalState DAT_0201a078;

extern "C" void FUN_02000198(void *dst, const void *src, int n);
extern "C" void FUN_02000194();
extern "C" void FUN_02007a10(int h);

extern "C" void FUN_02003b74(const void *src, int idx, u32 n)
{
    REG_DMA3.src = src;
    PalState *g = &DAT_0201a078;
    int off = idx * 2;
    REG_DMA3.dst = g->buffer + (off + 512);
    REG_DMA3.cnt = 0x80000000 | n;
    (void)REG_DMA3.cnt;
    int y = ~g->dmaOff;
    if (((-y | y) >= 0) && (g->flags & 1))
        FUN_02000198((void *)(off + 0x05000200), src, n);
}


extern "C" void FUN_02003bcc(void *dst, int idx, u32 n)
{
    REG_DMA3.src = DAT_0201a078.buffer + (idx * 2 + 512);
    REG_DMA3.dst = dst;
    REG_DMA3.cnt = 0x80000000 | n;
    (void)REG_DMA3.cnt;
}

extern "C" void FUN_02003bfc(const void *src, int idx, u32 n)
{
    REG_DMA3.src = src;
    PalState *g = &DAT_0201a078;
    int off = idx * 2;
    REG_DMA3.dst = g->buffer + off;
    REG_DMA3.cnt = 0x80000000 | n;
    (void)REG_DMA3.cnt;
    int y = ~g->dmaOff;
    if (((-y | y) >= 0) && (g->flags & 1))
        FUN_02000198((void *)(off + 0x05000000), src, n);
}

extern "C" void FUN_02003c4c(int v)
{
    PalState *g = &DAT_0201a078;
    g->f20 = v;
    FUN_02000198((void *)0x05000000, g->buffer, 256);
    FUN_02000198((void *)0x05000200, g->buffer + 512, 256);
}

extern "C" void FUN_02003c80()
{
    PalState *g = &DAT_0201a078;
    if (((short *)&g->pos)[1] > 15) {
        g->pos = 0x100000;
        FUN_02000194();
        FUN_02007a10(g->dmaOff);
        g->dmaOff = -1;
    } else {
        FUN_02000194();
        g->pos += g->step;
    }
}
