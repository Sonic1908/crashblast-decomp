// Pause menu: *result 2 resume, 3 sleep, 4 exit
#include "spring.hpp"

class C0200750c : public Menu {
public:
    unsigned char a, b, c, chosen;  // 0x40
    int *result;                    // 0x44
    C0200750c(int *result);
    virtual ~C0200750c();
    virtual void ProcessInput();
};

C0200750c::C0200750c(int *r)
{
    result = r;
    *r = 1;
    a = b = c = chosen = 0;
    selected = 0;
    AddItem(new C02006b20(DAT_02019738[27], &a, 120, 86));
    AddItem(new C02006b20(DAT_02019738[28], &b, 120, 96));
    AddItem(new C02006b20(DAT_02019738[29], &c, 120, 106));
    items[0]->SetState(1);
    items[1]->SetState(1);
    items[2]->SetState(1);
    AddItem(new C02006b20(DAT_02019738[17], 0, 120, 66));
}

void C0200750c::ProcessInput()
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
        if (a) *result = 2;
        if (b) *result = 3;
        if (c) *result = 4;
        int any = 0;
        if (a) any = 1;
        else if (b) any = 1;
        else if (c) any = 1;
        chosen = any;
    } else if (*result == 1) {
        chosen = a = b = c = 0;
    }
    Menu::ProcessInput();
}

C0200750c::~C0200750c()
{
    *result = 0;
}
