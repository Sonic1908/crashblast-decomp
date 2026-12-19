// WIP, not counted: 340/328 bytes, stack layout and loop registers still differ.
// 0x02005428-0x0200556F. Screen fade effect: video setup, grayscale palette and tile map.
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
void *FUN_02000540(int size);
void FUN_020088b0(const void *src, void *dst, unsigned int mode);
int FUN_02000164(int a, int b);
void FUN_02003bfc(const void *src, int index, int count);
int FUN_02003040(int a, unsigned int b);
}

struct DmaRegs {
    const void *src;
    void *dst;
    unsigned int cnt;
};
#define REG_DMA3 (*(volatile DmaRegs *)0x040000D4)

struct DispCnt {
    unsigned short mode : 3;
    unsigned short cgb : 1;
    unsigned short frame : 1;
    unsigned short hblank : 1;
    unsigned short obj1d : 1;
    unsigned short blank : 1;
    unsigned short bg0 : 1;
    unsigned short bg1 : 1;
    unsigned short bg2 : 1;
    unsigned short bg3 : 1;
    unsigned short obj : 1;
};
struct BgCnt {
    unsigned short priority : 2;
    unsigned short charBase : 2;
    unsigned short unused : 2;
    unsigned short mosaic : 1;
    unsigned short colors : 1;
    unsigned short screenBase : 5;
};
#define REG_DISPCNT (*(volatile DispCnt *)0x04000000)
#define REG_BG0CNT (*(volatile BgCnt *)0x04000008)

class C02005428 {
public:
    int handle;                 // 0x00
    u16 *vram;                  // 0x04
    u16 *map;                   // 0x08
    void *buffer;               // 0x0C
    int field10;                // 0x10
    int table[20];              // 0x14
    C02005428();
};

C02005428::C02005428()
{
    u16 pal[256];
    int zero;

    buffer = FUN_02000540(6144);
    REG_DISPCNT.obj1d = 1;
    REG_DISPCNT.mode = 0;
    *(volatile u16 *)0x04000010 = 0;
    *(volatile u16 *)0x04000012 = 0;
    *(volatile u16 *)0x04000008 = 0;
    REG_BG0CNT.priority = 3;
    REG_BG0CNT.charBase = 0;
    REG_BG0CNT.screenBase = 31;
    handle = FUN_02003040(150 << 7, 0x80000000);
    vram = (u16 *)0x06000000;
    map = (u16 *)0x0600F800;
    REG_DISPCNT.bg0 = 1;
    zero = 0;
    FUN_020088b0(&zero, pal, 0x01000080);
    u16 *p = &pal[240];
    int acc = 0;
    for (int i = 15; i >= 0; i--) {
        int c = FUN_02000164(acc, 15);
        *p = c | (c << 5) | (c << 10);
        p++;
        acc += 31;
    }
    FUN_02003bfc(pal, 0, 256);
    int n = 0;
    for (int y = 0; y < 20; y++) {
        u16 *row = map + y * 32;
        for (int x = 0; x < 30; x++)
            *row++ = n++ | 0xF000;
    }
    u16 fill = 0;
    REG_DMA3.src = &fill;
    REG_DMA3.dst = vram;
    REG_DMA3.cnt = 0x81002580;
    (void)REG_DMA3.cnt;
    field10 = 0;
    int v = 36480;
    for (int *t = &table[19]; t >= table; t--) {
        *t = v;
        v -= 1920;
    }
}
