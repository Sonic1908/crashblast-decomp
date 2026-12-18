// 0x02002690-0x020026D7. Out-of-line copies of the Input button tests.
struct Input {
    unsigned short unk0;
    unsigned short held;
    unsigned short unk4;
    unsigned short pressed;

    bool Pressed(unsigned short mask);
    bool Unk4(unsigned short mask);
    bool Held(unsigned short mask);
};

bool Input::Pressed(unsigned short mask) { return (pressed & mask) == mask; }
bool Input::Unk4(unsigned short mask) { return (unk4 & mask) == mask; }
bool Input::Held(unsigned short mask) { return (held & mask) == mask; }
