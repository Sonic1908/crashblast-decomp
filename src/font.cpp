// 0x02001B78-0x02001C2B. Text width and character classification.
class C02001b78 {
public:
    char pad[24];
    unsigned int spaceWidth;        // 0x18
    char pad2[4];
    unsigned char *widths;          // 0x20
    char pad3[8];
    unsigned char *glyphs;          // 0x2C

    int Classify(int c);
    int Width(const char *text);
};

inline int Special(C02001b78 *f, int c)
{
    switch (c) {
    case ' ':
        return f->spaceWidth | 128;
    case '<':
    case '>':
    case '[':
    case ']':
    case '{' ... '~':
        return 128;
    }
    return 0;
}

int C02001b78::Width(const char *text)
{
    int total = 0;
    int c;
    while ((c = (unsigned char)*text++) != 0) {
        int v = Special(this, c);
        if (v)
            total += v & 127;
        else
            total += widths[glyphs[c]];
    }
    return total;
}

int C02001b78::Classify(int c)
{
    switch (c) {
    case ' ':
        return spaceWidth | 128;
    case '<':
    case '>':
    case '[':
    case ']':
    case '{' ... '~':
        return 128;
    }
    return 0;
}
