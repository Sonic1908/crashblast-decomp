// 0x02006E08-0x0200703F. Three concrete menus.
#include "menus.hpp"

class C02006e28 : public C02006558 {
public:
    unsigned char *done;        // 0x44
    C02006e28(unsigned char *done, void *data);
    virtual void ProcessInput();
};

class C02006f64 : public C02006558 {
public:
    int next;                   // 0x44
    int end;                    // 0x48
    unsigned char finished;     // 0x4C
    unsigned char *done;        // 0x50
    C02006f64(unsigned char *done, int text, int first, int end);
    virtual void ProcessInput();
    virtual void Update();
};

class C02006ffc : public C02006558 {
public:
    unsigned char *done;        // 0x44
    int timer;                  // 0x48
    C02006ffc(int y, const char *gfx, unsigned char *done);
    virtual void ProcessInput();
};

void C02006e28::ProcessInput()
{
    int keys = repeat.Get();
    if (keys == 1)
        *done = keys;
    Menu::ProcessInput();
}

C02006e28::C02006e28(unsigned char *d, void *data)
{
    done = d;
    AddChild(new C0200437c(data));
}

void C02006f64::ProcessInput()
{
    if (!finished) {
        int keys = repeat.Get();
        if (keys == 1)
            *done = finished = keys;
        MoveCursor(0);
    }

    int lowest = 100;
    for (int i = 0; i < DAT_020195b4; i++) {
        if (DAT_0201a0e8[i]->M020061d4() < lowest)
            lowest = DAT_0201a0e8[i]->M020061d4();
    }

    if (next < end) {
        if (lowest > 40 || DAT_020195b4 == 0) {
            Vec pos;
            pos.z = 0;
            pos.x = (next & 1) ? 120 : -120;
            if (next == 8)
                pos.y = 0;
            else
                pos.y = (next & 1) ? 32 : -32;
            AddChild(new C02005d54(next, &pos));
            next++;
        }
    }

    if (next == end && DAT_020195b4 == 0)
        *done = finished = 1;

    Menu::ProcessInput();
}

void C02006f64::Update()
{
    FUN_02008178();
    C02006558::Update();
}

C02006f64::C02006f64(unsigned char *d, int text, int first, int last)
{
    finished = 0;
    done = d;
    next = first;
    end = last;
    selected = 0;
    AddItem(new C02006b20(DAT_02019738[text], 0, 120, 144));
}

void C02006ffc::ProcessInput()
{
    timer--;
    *done = timer < 0;
    int keys = repeat.Get();
    if (keys == 1)
        *done = keys;
    Menu::ProcessInput();
}

C02006ffc::C02006ffc(int y, const char *gfx, unsigned char *d)
{
    timer = 120;
    done = d;
    AddChild(new C02004a68(gfx, y));
}
