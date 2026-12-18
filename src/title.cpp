// 0x02007040-0x0200709F
#include "menus.hpp"

class C02007058 : public Menu {
public:
    unsigned char *done;        // 0x40
    int timer;                  // 0x44
    C02007058(int y, const char *gfx, unsigned char *done);
    virtual void ProcessInput();
};

void C02007058::ProcessInput()
{
    timer--;
    *done = timer < 0;
    Menu::ProcessInput();
}

C02007058::C02007058(int y, const char *gfx, unsigned char *d)
{
    done = d;
    timer = 120;
    Reset();
    AddChild(new C02004a68(gfx, y));
}
