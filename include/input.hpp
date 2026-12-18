#ifndef INPUT_HPP
#define INPUT_HPP

struct Input {
    unsigned short unk0;
    unsigned short held;
    unsigned short unk4;
    unsigned short pressed;     // buttons that went down this frame

    // bool, the u16 parameter and the "== mask" form are all needed to match.
    bool Pressed(unsigned short mask) { return (pressed & mask) == mask; }
};

extern "C" Input *DAT_02019558;

#endif
