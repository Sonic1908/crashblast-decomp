#include "base.hpp"

extern "C" {
void FUN_020036b8(void *sprite);
void *FUN_020035f8(void *sprite);
void *FUN_0200366c(int w, int h, int a, int b);
void FUN_020037fc(void *sprite, int x, int y);
void FUN_02003bfc(const void *src, int dst, int n);
void FUN_02007880(void *dst, const char *gfx);
extern const char DAT_020104f4[], DAT_02010538[];
}

class Item : public Object {
public:
    int unk08;
    int unk0C;
    unsigned char selectable;
    virtual void SetKeys(int keys);
};

struct Arrows {                 // 0x18 bytes: the menu's two cursors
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

inline Arrows::Arrows()
{
    for (int i = 0; i < 2; i++)
        sprite[i] = FUN_0200366c(8, 16, 0, -1);
    FUN_02007880(FUN_020035f8(sprite[0]), DAT_020104f4);
    FUN_02007880(FUN_020035f8(sprite[1]), DAT_02010538);
    M020063b0(0);
}

struct Repeat {
    int keys;
    int timer;
    Repeat() { keys = 0; timer = -1; }
    void Set(int k)
    {
        if (k == 0) {
            timer = -1;
            keys = k;
        } else if (timer == -1) {
            timer = 30;
            keys = k;
        } else if (timer == 0) {
            timer = 5;
            keys = k;
        } else {
            timer--;
            keys = 0;
        }
    }
};

// Menu base class (0x0200671C-0x020069C7). Tentative names.
class Menu : public Base {
public:
    Item *items[8];             // 0x0C
    int count;                  // 0x2C
    int selected;               // 0x30
    Repeat repeat;              // 0x34
    Arrows *arrows;             // 0x3C

    Menu();
    virtual ~Menu();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
    void MoveCursor(int step);
    void AddItem(Item *item);
    void HandleKeys(int keys);
    void Reset();
};

// 0x0200671C
void Menu::MoveCursor(int step)
{
    int tries = -1;
    int n = count;
    do {
        selected += step;
        if (selected >= count)
            selected = 0;
        if (selected < 0)
            selected = count - 1;
        tries++;
        if (step == 0)
            step = 1;
    } while (!items[selected]->selectable && tries < n);
    if (tries == n)
        selected = -1;
}

// 0x02006774
void Menu::AddItem(Item *item)
{
    items[count++] = item;
}

// 0x0200678C
void Menu::Draw()
{
    for (int i = 0; i < count; i++)
        items[i]->Draw();
    Base::Draw();
}

// 0x020067C0
void Menu::Update()
{
    for (int i = 0; i < count; i++)
        items[i]->Update();
    arrows->Show();
    Base::Update();
}

// 0x02006818
void Menu::ProcessInput()
{
    for (int i = 0; i < count; i++)
        items[i]->SetKeys(i == selected ? repeat.keys : 0);
    if (selected >= 0 && selected < count)
        arrows->M020063b0(items[selected]);
    else
        arrows->M020063b0(0);
    Base::ProcessInput();
}

// 0x02006884
void Menu::HandleKeys(int keys)
{
    repeat.Set(keys);
}

// 0x020068C0
Menu::~Menu()
{
    for (int i = 0; i < count; i++)
        delete items[i];
    delete arrows;
}

// 0x02006930
void Menu::Reset()
{
    *(volatile unsigned short *)0x04000000 = 0x1040;
    unsigned short zero = 0;
    FUN_02003bfc(&zero, 0, 1);
}

// 0x02006954
Menu::Menu()
{
    count = 0;
    selected = -1;
    arrows = new Arrows;
}
