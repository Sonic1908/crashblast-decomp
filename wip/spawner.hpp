#include "game.hpp"

#define TARGET_CLASS(name) \
    class name : public Object { \
        char pad[100 - 8]; \
    public: \
        name(int kind, Vec *pos, int speed); \
    }
TARGET_CLASS(C02005e28);
TARGET_CLASS(C02005ef4);
TARGET_CLASS(C02005fa4);
TARGET_CLASS(C020060f4);
TARGET_CLASS(C02006198);

extern "C" {
int FUN_0200016c(int a, int b);
u16 FUN_020001a4();
u16 FUN_020001b8(int n);
void FUN_020080e4(int seed);
extern const Round DAT_02008ee4[];
}

inline int Sign(int x) { return 1 - 2 * ((unsigned int)x >> 31); }
