// 0x02002650-0x0200268F. Out-of-line Input accessors.
struct Input {
    unsigned short unk0;
    unsigned short held;
    unsigned short unk4;
    unsigned short pressed;

    bool DpadHeld();
    void Set(unsigned short v);
    void SetHeld(unsigned short v);
    unsigned short GetUnk4();
    unsigned short GetKeys();
    unsigned short GetHeld();
};

bool Input::DpadHeld() { return (held & 15) == 15; }
void Input::Set(unsigned short v) { unk4 = v; pressed = 0; }
void Input::SetHeld(unsigned short v) { held = v; }
unsigned short Input::GetUnk4() { return unk4; }
unsigned short Input::GetKeys() { return (held & 0x3F0) | (pressed & 15); }
unsigned short Input::GetHeld() { return held; }
