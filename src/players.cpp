// 1 or 2 player select
#include "spring.hpp"

class C020072e8 : public C02006558 {
public:
    unsigned char a, b, chosen;     // 0x44
    int *result;                    // 0x48
    int vel, pos;                   // 0x4C
    int bounces;                    // 0x54
    C020072e8(int *result);
    virtual void ProcessInput();
};

C020072e8::C020072e8(int *r)
{
    unsigned short buffer[256];
    FUN_02007880(buffer, DAT_02014130);
    buffer[0] = 0;
    FUN_02003bfc(buffer, 0, 240);
    FUN_02000204(1, DAT_02014318, 2, 23, 2, 1);
    pos = 0x8000;
    vel = 0;
    result = r;
    a = b = chosen = 0;
    selected = 0;
    AddItem(new C02006b20(DAT_02019738[18], &a, 120, 116));
    AddItem(new C02006b20(DAT_02019738[19], &b, 120, 132));
    items[0]->SetState(1);
    items[1]->SetState(1);
    bounces = 2;
}

void C020072e8::ProcessInput()
{
    int before = Sign(vel);
    SPRING_STEP(vel, pos);
    SPRING_STEP(vel, pos);
    if (bounces > 0 && Sign(vel) != before)
        bounces--;
    if (bounces == 0) {
        FUN_0200830c(DAT_02016bac, 0xFF, -1);
        bounces = -1;
    }
    FUN_020003fc(1, 0x1C4, (unsigned short)((pos >> 8) - 16));

    if (!chosen) {
        int step = 0;
        switch (repeat.Get()) {
        case 64:
            step = -1;
            FUN_0200830c(DAT_02018a2c, 0xFF, step);
            break;
        case 128:
            step = 1;
            FUN_0200830c(DAT_02018a2c, 0xFF, -1);
            break;
        }
        MoveCursor(step);
        if (a) *result = 1;
        if (b) *result = 2;
    }
    int any = 0;
    if (a) any = 1;
    else if (b) any = 1;
    chosen = any;
    Menu::ProcessInput();
}
