// 0x02006438-0x02006557. Option cursor adjusters (step 1 and step 2).
typedef unsigned char u8;
struct Menu {
    u8 pad0[16];
    u8 enabled;
    u8 pad1[23];
    char text[132];
    int value;
    int lo;
    int hi;
    int *cursor;
};
extern "C" void FUN_020080b4(char *buf, const char *fmt, int a, ...);
extern char DAT_0200a59c[];
extern char DAT_0200a5a4[];

#define BODY(STEP)                                       \
    if (m->enabled) {                                    \
        if (key != 16) {                                 \
            if (key == 32) {                             \
                *m->cursor -= STEP;                      \
                if (*m->cursor < m->lo)                  \
                    *m->cursor = m->hi;                  \
            }                                            \
        } else {                                         \
            *m->cursor += STEP;                          \
            if (*m->cursor > m->hi)                      \
                *m->cursor = m->lo;                      \
        }                                                \
    }                                                    \
    {                                                    \
        int v = *m->cursor;                              \
        if (v != 255)                                    \
            FUN_020080b4(m->text, DAT_0200a59c, m->value, v); \
        else                                             \
            FUN_020080b4(m->text, DAT_0200a5a4, m->value); \
    }

extern "C" void FUN_02006438(Menu *m, int key)
{
    BODY(1)
}

extern "C" void FUN_020064c8(Menu *m, int key)
{
    BODY(2)
}
