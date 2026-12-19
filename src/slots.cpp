// 0x020050F8-0x020051F7. Sprite slot reference counting and Rect helpers.
extern "C" {
void FUN_020014a4(void *dst, const void *src, int n);
void FUN_02003b74(void *p, int a, int b);
void FUN_02001630(void *entry);
struct SheetInfo { void *a; int b; void *data; int c; int d; };
extern SheetInfo DAT_0200a4a4;
extern int DAT_02019568[];
extern char DAT_0201a090[];
}

bool ReleaseSlot(int slot)
{
    if (--DAT_02019568[slot] == 0)
        FUN_02001630(DAT_0201a090 + slot * 16);
    return DAT_02019568[slot] == 0;
}

bool AcquireSlot(int slot)
{
    if (DAT_02019568[slot] == 0) {
        FUN_020014a4(DAT_0201a090 + slot * 16, &DAT_0200a4a4, 256 - slot * 64);
        FUN_02003b74(DAT_0200a4a4.data, 208, 16);
    }
    int n = ++DAT_02019568[slot];
    bool r = false;
    if (n == 1)
        r = true;
    return r;
}

struct Rect {
    int left, top, right, bottom;
    bool Contains(int x, int y);
    void Expand(int x, int y);
    void Reset();
};

bool Rect::Contains(int x, int y)
{
    bool r = false;
    if (x >= left && y >= top && x < right && y < bottom)
        r = true;
    return r;
}

void Rect::Expand(int x, int y)
{
    left = x > left ? left : x;
    right = x < right ? right : x;
    top = y > top ? top : y;
    bottom = y < bottom ? bottom : y;
}

void Rect::Reset()
{
    left = top = 0x7FFFFFFF;
    right = bottom = 0x80000000;
}
