#ifndef MENU_TYPES_HPP
#define MENU_TYPES_HPP
#include "base.hpp"

extern "C" {
void *FUN_020035f8(void *sprite);
void FUN_020036b8(void *sprite);
void *FUN_0200366c(int w, int h, int a, int b);
void FUN_020037fc(void *sprite, int x, int y);
void FUN_02003bfc(const void *src, int dst, int n);
void FUN_02007880(void *dst, const char *gfx);
void FUN_02008178();
void FUN_0200830c(const char *p, int a, int b);
extern const char DAT_020104f4[], DAT_02010538[], DAT_02018a2c[];
extern const char DAT_0200a5ac[], DAT_0200a5b4[], DAT_0200a5c0[];
extern const char DAT_0200a5c8[], DAT_0200a5d0[], DAT_0200a5dc[];
extern const char **DAT_02019738;
extern int DAT_020195b4;
}

class Item : public Object {
public:
    int unk08;
    int unk0C;
    unsigned char selectable;
    virtual void SetKeys(int keys);
    virtual void SetState(int state);
};

struct Arrows {
    void *sprite[2];
    struct { int x, y; } pos[2];

    Arrows();
    ~Arrows()
    {
        for (int i = 0; i < 2; i++)
            FUN_020036b8(sprite[i]);
    }
    void M020063b0(Item *target);
    void Show()
    {
        for (int i = 0; i < 2; i++)
            FUN_020037fc(sprite[i], pos[i].x, pos[i].y);
    }
};

struct Repeat {
    int keys;
    int timer;
    Repeat();
    int Get();
    void Set(int k);
};
#endif
