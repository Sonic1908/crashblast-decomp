// 0x02003BCC. Starts a DMA3 copy from the palette buffer.
struct Dma {
    volatile unsigned int src, dst, cnt;
};

struct Gfx {
    char pad[16];
    unsigned int buffer;
};

extern Gfx DAT_0201a078;

unsigned int StartDma(unsigned int dst, int index, unsigned int cnt)
{
    Dma *dma = (Dma *)0x040000D4;
    Gfx *g = &DAT_0201a078;
    dma->src = g->buffer + (index * 2 + 512);
    dma->dst = dst;
    dma->cnt = 0x80000000 | cnt;
    return dma->cnt;
}
