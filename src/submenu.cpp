// 0x02006558-0x0200671B. Menu with a background; inlines Menu() and ~Menu().
#include "menu_types.hpp"

// Inline version of Menu: this unit has its constructor and destructor inlined.
inline Arrows::Arrows()
{
    for (int i = 0; i < 2; i++)
        sprite[i] = FUN_0200366c(8, 16, 0, -1);
    FUN_02007880(FUN_020035f8(sprite[0]), DAT_020104f4);
    FUN_02007880(FUN_020035f8(sprite[1]), DAT_02010538);
    M020063b0(0);
}

struct Timer {
    int keys;
    int timer;
    Timer() { keys = 0; timer = -1; }
};

class Menu : public Base {
public:
    Item *items[8];
    int count;
    int selected;
    Timer repeat;
    Arrows *arrows;

    Menu()
    {
        count = 0;
        selected = -1;
        arrows = new Arrows;
    }
    virtual ~Menu()
    {
        for (int i = 0; i < count; i++)
            delete items[i];
        delete arrows;
    }
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
    void Reset()
    {
        *(volatile unsigned short *)0x04000000 = 0x1040;
        unsigned short zero = 0;
        FUN_02003bfc(&zero, 0, 1);
    }
};

class C02005428 {
    char raw[100];
public:
    C02005428();
    ~C02005428();
    void M02005788();
    void M0200583c();
};

class C02006558 : public Menu {
public:
    C02005428 *back;            // 0x40
    C02006558();
    virtual ~C02006558();
    virtual void Update();
    virtual void Draw();
};

C02006558::C02006558()
{
    Reset();
    back = new C02005428;
}

void C02006558::Draw()
{
    back->M02005788();
    for (int i = 0; i < count; i++)
        items[i]->Draw();
    Base::Draw();
}

void C02006558::Update()
{
    back->M0200583c();
    for (int i = 0; i < count; i++)
        items[i]->Update();
    arrows->Show();
    Base::Update();
}

C02006558::~C02006558()
{
    delete back;
}
