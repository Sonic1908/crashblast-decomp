// 0x02001558-0x0200159F. Uploads the current animation frame via DMA.
typedef unsigned int u32;
struct DmaRegs {
    const void *src;
    void *dst;
    u32 cnt;
};
#define REG_DMA3 (*(volatile DmaRegs *)0x040000D4)

struct Sheet {
    char *data;
    int count;
    int frameBytes;
};
struct AnimState {
    Sheet *sheet;
    void *dst;
    int pos;
    int cur;
};

extern "C" void FUN_02001558(AnimState *a)
{
    int fr = a->pos >> 8;
    if (fr != a->cur) {
        REG_DMA3.src = a->sheet->data + fr * a->sheet->frameBytes;
        REG_DMA3.dst = a->dst;
        REG_DMA3.cnt = (a->sheet->frameBytes / 4) | 0x84000000;
        (void)REG_DMA3.cnt;
        a->cur = a->pos >> 8;
    }
}
