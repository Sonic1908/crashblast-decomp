// 0x02004CC8-0x02004EF7. HUD text labels (vtables 0x02018EA8/ED0/EF8/F20).
extern "C" {
void FUN_020001e0(char *dst, const char *src);
void FUN_020080b4(char *buf, const char *fmt, ...);
void FUN_02006364(int value, int *a, int *b, int *c);
extern const char DAT_0200a484[];
extern const char DAT_0200a488[];
extern const char DAT_0200a490[];
extern unsigned int DAT_02019548;
}

class Object {
public:
    unsigned char dead;
    Object();
    virtual ~Object();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
};

struct TextData { char pad[68]; };

class Text : public TextData {
public:
    virtual ~Text();
    virtual void Print(const char *text, int x, int y);
    virtual void Clear();
};

class C02001f10 : public Text {
public:
    C02001f10(int a, int b, int c);
};

class C02004ef8 : public Object {
public:
    char buffer[128];           // 0x08
    C02001f10 *text;            // 0x88
    int x, y;                   // 0x8C
    C02004ef8(const char *s, int px, int py, unsigned char a)
    {
        text = new C02001f10(0, 28, a);
        FUN_020001e0(buffer, s);
        x = px;
        y = py;
    }
    virtual ~C02004ef8();
    virtual void Update();
};

class C02004e5c : public C02004ef8 {
public:
    C02004e5c(const char *s, int px, int py, unsigned char a);
    virtual ~C02004e5c();
    virtual void Update();
};

class C02004ce4 : public C02004ef8 {
public:
    int *score;                // 0x94
    C02004ce4(int *sc, int px, int py, unsigned char a);
    virtual ~C02004ce4();
    virtual void ProcessInput();
};

class C02004d90 : public C02004ef8 {
public:
    int *score;
    C02004d90(int *sc, int px, int py, unsigned char a);
    virtual ~C02004d90();
    virtual void ProcessInput();
};

void C02004ce4::ProcessInput()
{
    FUN_020080b4(buffer, DAT_0200a490, *score);
}

C02004ce4::C02004ce4(int *sc, int px, int py, unsigned char a)
    : C02004ef8(DAT_0200a484, px, py, a)
{
    score = sc;
}

void C02004d90::ProcessInput()
{
    int a, b, c;
    FUN_02006364(*score, &a, &b, &c);
    FUN_020080b4(buffer, DAT_0200a488, a, b, c);
}

C02004d90::C02004d90(int *sc, int px, int py, unsigned char a)
    : C02004ef8(DAT_0200a484, px, py, a)
{
    score = sc;
}

void C02004e5c::Update()
{
    if ((DAT_02019548 & 15) <= 7)
        text->Print(buffer, x, y);
    else
        text->Clear();
}

C02004e5c::C02004e5c(const char *s, int px, int py, unsigned char a)
    : C02004ef8(s, px, py, a)
{
}

void C02004ef8::Update()
{
    if (buffer[0])
        text->Print(buffer, x, y);
}
