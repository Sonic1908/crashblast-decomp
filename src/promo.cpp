// Closing ad for "Crash Bandicoot: The Huge Adventure"
#include "spring.hpp"

class C02001f10 {
    char raw[0x44];
public:
    C02001f10(int a, int b, int c);
    virtual ~C02001f10();
    virtual void Print(const char *text, int x, int y);
};

class C02007800 : public C02006558 {
public:
    unsigned char *done;            // 0x44
    int backVel, backPos;           // 0x48
    C02001f10 *writer;              // 0x50
    int textVel, textPos;           // 0x54
    int line;                       // 0x5C
    C02007800(unsigned char *done);
    virtual ~C02007800();
    virtual void ProcessInput();
    virtual void Update();
};

void C02007800::ProcessInput()
{
    for (int i = 0; i < 2; i++)
        SPRING_STEP(backVel, backPos);
    for (int i = 0; i < 3; i++)
        SPRING_STEP(textVel, textPos);
    int keys = repeat.Get();
    if (keys == 1) {
        if (line == 25) {
            textPos = 0xF000;
            textVel = 0;
            line = 26;
        } else {
            *done = keys;
        }
    }
    Menu::ProcessInput();
}

void C02007800::Update()
{
    FUN_020003fc(1, 0x1C4, (unsigned short)(backPos >> 8));
    writer->Print(DAT_02019738[line], (textPos >> 8) + 120, 120);
    C02006558::Update();
}

C02007800::~C02007800()
{
    delete writer;
}

C02007800::C02007800(unsigned char *d)
{
    done = d;
    unsigned short buffer[256];
    FUN_02007880(buffer, DAT_02015230);
    buffer[0] = 0;
    FUN_02003bfc(buffer, 0, 16);
    FUN_02000204(1, DAT_02015294, 2, 23, 2, 1);
    backPos = 0x8000;
    backVel = 0;
    writer = new C02001f10(0, 28, 1);
    textPos = 0xF000;
    textVel = 0;
    line = 25;
}
