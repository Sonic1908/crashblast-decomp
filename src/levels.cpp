// 0x020070A0-0x020072E7. Six-option menu.
#include "menus.hpp"

class C020070a0 : public C02006558 {
public:
    unsigned char flag[6];              // 0x44
    unsigned char chosen;               // 0x4A
    int *result;                        // 0x4C
    C020070a0(int *result);
    virtual void ProcessInput();
};

C020070a0::C020070a0(int *r)
{
    result = r;
    flag[0] = flag[2] = flag[1] = flag[3] = flag[4] = flag[5] = 0;
    chosen = 0;
    selected = 0;
    AddItem(new C02006b20(DAT_0200a5ac, &flag[0], 120, 51));
    AddItem(new C02006b20(DAT_0200a5b4, &flag[1], 120, 61));
    AddItem(new C02006b20(DAT_0200a5c0, &flag[2], 120, 71));
    AddItem(new C02006b20(DAT_0200a5c8, &flag[3], 120, 81));
    AddItem(new C02006b20(DAT_0200a5d0, &flag[4], 120, 91));
    AddItem(new C02006b20(DAT_0200a5dc, &flag[5], 120, 101));
    for (int i = 0; i < 6; i++)
        items[i]->SetState(1);
}

void C020070a0::ProcessInput()
{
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
        if (flag[0]) *result = 1;
        if (flag[1]) *result = 2;
        if (flag[2]) *result = 3;
        if (flag[3]) *result = 4;
        if (flag[4]) *result = 5;
        if (flag[5]) *result = 6;
    }
    int any = 0;
    if (flag[0]) any = 1;
    else if (flag[1]) any = 1;
    else if (flag[2]) any = 1;
    else if (flag[3]) any = 1;
    else if (flag[4]) any = 1;
    else if (flag[5]) any = 1;
    chosen = any;
    Menu::ProcessInput();
}
