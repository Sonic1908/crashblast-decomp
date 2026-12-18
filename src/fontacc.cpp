// 0x02001C98-0x02001CC3. Font accessors.
class C02001c98 {
public:
    char pad0[20];
    int first;                      // 0x14
    char pad1[8];
    unsigned char *widths;          // 0x20
    char pad2[4];
    int *shapes;                    // 0x28
    unsigned char *glyphs;          // 0x2C
    char pad3[16];
    unsigned char mode;             // 0x40

    int GetFirst();
    void SetMode(unsigned char m);
    int GetShape(int c);
    int GetWidth(int c);
};

int C02001c98::GetFirst() { return first; }
void C02001c98::SetMode(unsigned char m) { mode = m; }
int C02001c98::GetShape(int c) { return shapes[glyphs[c]]; }
int C02001c98::GetWidth(int c) { return widths[glyphs[c]]; }
