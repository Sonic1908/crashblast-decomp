// 0x02003614-0x020036F3. Sprite (OAM) shadow table helpers.
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
void *FUN_02007c00(int size);
void FUN_02007b74(void *p);
int FUN_02000178(int w, int h, int mode, void *vram, int pri);
void FUN_020033c4(int idx);
}

struct Oam {
    u8 y;
    u8 a0b;
    u16 x : 9;
    u16 a1b : 7;
    u16 tile : 10;
    u16 a2b : 6;
    u16 pad;
};

extern Oam DAT_0201973c[];
struct SpFlags { u8 low : 7; u8 active : 1; u8 p[3]; };
extern SpFlags DAT_02019d3c[];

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
#define REG_DISPCNT (*(volatile DispCnt *)0x04000000)

inline int SpriteBytesInline(int w, int h, int mode)
{
    int size = w * h;
    if ((mode & 1) == 0)
        size /= 2;
    return size;
}

int SpriteBytes(int w, int h, int mode)
{
    int size = w * h;
    if ((mode & 1) == 0)
        size /= 2;
    return size;
}

void SetSpriteTile(int idx, int v)
{
    DAT_0201973c[idx].tile = v >> 5;
}

void HideSprite(int idx)
{
    DAT_0201973c[idx].x = 240;
    DAT_0201973c[idx].y = 160;
}

int AllocSprite(int w, int h, int mode, int pri)
{
    int idx = FUN_02000178(w, h, mode, FUN_02007c00(SpriteBytesInline(w, h, mode)), pri);
    DAT_02019d3c[idx].active = 1;
    return idx;
}

void FreeSprite(int idx)
{
    FUN_02007b74((char *)0x06010000 + DAT_0201973c[idx].tile * 32);
    FUN_020033c4(idx);
}

void DisableObj()
{
    REG_DISPCNT.obj = 0;
}
