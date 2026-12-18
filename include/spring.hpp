#ifndef SPRING_HPP
#define SPRING_HPP
#include "menus.hpp"

extern "C" {
void FUN_02000204(int bg, const char *data, int a, int b, int c, int d);
void FUN_020003fc(int bg, int x, int y);
extern const char DAT_02014130[], DAT_02014318[], DAT_02015230[], DAT_02015294[], DAT_02016bac[];
}

// damped bounce: vel accumulates toward zero, pos is damped by 15/16
#define SPRING_STEP(vel, pos) do {      \
        vel += -pos / 128;              \
        pos += vel;                     \
        pos = pos * 15 / 16;            \
    } while (0)

inline int Sign(int x) { return 1 - 2 * ((unsigned int)x >> 31); }
#endif
