#include "base.hpp"
#include "input.hpp"

struct Data { char raw[0x54]; };

extern "C" {
void FUN_02002268();
void FUN_0200229c();
unsigned char FUN_020023c4(void *p);
unsigned char FUN_0200244c(void *p);
void FUN_020024a4(void *p, int n);
void FUN_02002ca0(unsigned char n);
void FUN_02003a6c(int a, int b);
void FUN_02003b74(const char *p, int a, int b);
unsigned char FUN_02003d24();
void FUN_02005130(int i);
void FUN_020050f8(int i);
void FUN_020052f8();
void FUN_020058ac(int i);
void FUN_0200630c(int i);
void FUN_02007a50();
void FUN_0200830c(const char *p, int a, int b);
void FUN_020083f0();
void FUN_02008424(int n);
extern unsigned int DAT_02019548;
extern int DAT_0201953c;
extern const char DAT_0200e470[], DAT_02008cd0[], DAT_02018a2c[];
extern const char DAT_02008d14[], DAT_02008d84[], DAT_02008dcc[], DAT_02008df4[];
}

// Classes not decompiled yet: the number is their constructor's address.
class Widget : public Object {
public:
    void M02006884(int keys);
};
class C02000a74 : public Object {
    char pad[0x24 - 8];
public:
    C02000a74(void *p);
};
class C02006e28 : public Widget {
    char pad[0x48 - 8];
public:
    C02006e28(unsigned char *done, void *p);
};
class C02006f64 : public Widget {
    char pad[0x54 - 8];
public:
    C02006f64(unsigned char *done, int a, int b, int c);
};
class C02006ffc : public Widget {
    char pad[0x4c - 8];
public:
    C02006ffc(int a, const char *p, unsigned char *done);
};
class C02007058 : public Widget {
    char pad[0x48 - 8];
public:
    C02007058(int a, const char *p, unsigned char *done);
};
class C020070a0 : public Widget {
    char pad[0x50 - 8];
public:
    C020070a0(int *result);
};
class C020072e8 : public Widget {
    char pad[0x58 - 8];
public:
    C020072e8(int *result);
};
class C0200750c : public Widget {
    char pad[0x48 - 8];
public:
    C0200750c(int *result);
};
class C02007800 : public Widget {
    char pad[0x60 - 8];
public:
    C02007800(unsigned char *done);
};

class Screen : public Base {
public:
    int unk0C;
    int unk10;
    unsigned char done;
    Data *data;
    Widget *widget;
    Object *game;
    int pause;
    unsigned char next;
    unsigned char state;

    Screen();
    virtual ~Screen();
    virtual void ProcessInput();
    void ChangeState();
};

Screen::Screen()                        // 0x02000E9C
{
    FUN_02003b74(DAT_0200e470, 0, 16);
    data = new Data;
    game = 0;
    next = 0;
    state = 1;
    unk10 = -1;
    done = 0;
    pause = 0;
    widget = new C02007058(-16, DAT_02008cd0, &done);
    AddChild(widget);
    for (int i = 0; i < 9; i++)
        FUN_020058ac(i);
    for (int i = 0; i < 3; i++)
        FUN_02005130(i);
    FUN_0200229c();
}

// 0x02000F28
void Screen::ProcessInput()
{
    if (widget)
        widget->M02006884((DAT_02019558->held & 0x3F0) | (DAT_02019558->pressed & 0xF));

    if (game) {
        if (DAT_02019558->Pressed(8)) {
            if (pause == 0) {
                DAT_02019548 |= 0xF;
                game->Update();
                RemoveChild(game);
                widget = new C0200750c(&pause);
                AddChild(widget);
                FUN_0200830c(DAT_02018a2c, 0xFF, -1);
            } else {
                pause = 2;
            }
        }
    }

    switch (pause) {
    case 0:
    case 1:
        break;
    case 2:
        RemoveChild(widget);
        delete widget;
        widget = 0;
        AddChild(game);
        FUN_0200830c(DAT_02018a2c, 0xFF, -1);
        break;
    case 3:
        pause = 1;
        FUN_020052f8();
        break;
    case 4:
        next = 10;
        FUN_0200830c(DAT_02018a2c, 0xFF, -1);
        break;
    }

    if (next == 0) {
        switch (state) {
        case 0: break;
        case 1: if (done) next = 2; break;
        case 2: if (done) next = 3; break;
        case 3: if (done) next = 4; break;
        case 4: if (done) next = 5; break;
        case 5: if (done) next = 6; break;
        case 6:
            if (unk10 != -1) {
                FUN_02002ca0(unk10);
                next = 10;
            }
            break;
        case 7: if (done) next = 8; break;
        case 8: if (done) next = 9; break;
        case 9: if (done) next = 11; break;
        case 10: if (unk0C != -1) next = 7; break;
        case 11: if (FUN_0200244c(data)) next = 11; break;
        case 12: if (done) next = 13; break;
        case 13: if (done) next = 10; break;
        }

        if (next)
            FUN_02003a6c(0, 15);
    }
    Base::ProcessInput();
    if (next && !FUN_02003d24()) {
        FUN_020083f0();
        FUN_02007a50();
        FUN_02008424(1);
        ChangeState();
    }
}

void Screen::ChangeState()             // 0x0200117C
{
    if (widget) {
        RemoveChild(widget);
        delete widget;
        widget = 0;
    }
    if (game) {
        RemoveChild(game);
        delete game;
        game = 0;
    }

    switch (next) {
    case 0:
    case 1:
        break;
    case 11:
        if (state == 9) {
            FUN_020024a4(data, unk0C);
        } else if (state == 11) {
            if (!FUN_020023c4(data)) {
                next = 12;
                goto entry;
            }
        }
        game = new C02000a74(data);
        AddChild(game);
        break;
    case 10:
        unk0C = -1;
        widget = new C020072e8(&unk0C);
        AddChild(widget);
        break;
    case 7:
        done = 0;
        widget = new C02006f64(&done, 20, 5, 8);
        AddChild(widget);
        break;
    case 8:
        done = 0;
        widget = new C02006f64(&done, 21, 0, 5);
        AddChild(widget);
        break;
    case 9:
        done = 0;
        widget = new C02006f64(&done, 22, 8, 9);
        AddChild(widget);
        break;
    case 12:
    entry:
        done = 0;
        widget = new C02006e28(&done, data);
        AddChild(widget);
        break;
    case 13:
        done = 0;
        widget = new C02007800(&done);
        AddChild(widget);
        break;
    case 6:
        widget = new C020070a0(&unk10);
        AddChild(widget);
        break;
    case 2:
        done = 0;
        widget = new C02007058(-40, DAT_02008d14, &done);
        AddChild(widget);
        break;
    case 3:
        done = 0;
        widget = new C02007058(-40, DAT_02008d84, &done);
        AddChild(widget);
        break;
    case 4:
        done = 0;
        widget = new C02006ffc(0, DAT_02008dcc, &done);
        AddChild(widget);
        break;
    case 5:
        done = 0;
        widget = new C02006ffc(0, DAT_02008df4, &done);
        AddChild(widget);
        break;
    }

    FUN_02003a6c(1, 15);
    FUN_02008424(0);
    FUN_020083f0();
    FUN_02007a50();
    state = next;
    next = 0;
}

Screen::~Screen()                       // 0x02001414
{
    for (int i = 0; i < 9; i++)
        FUN_0200630c(i);
    for (int i = 0; i < 3; i++)
        FUN_020050f8(i);
    FUN_02002268();
    if (game) {
        RemoveChild(game);
        delete game;
    }
    if (widget) {
        RemoveChild(widget);
        delete widget;
    }
    delete data;
    DAT_0201953c = 0;
}
