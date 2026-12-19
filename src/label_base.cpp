// 0x02004EF8-0x02004F8F. HUD label base class destructor and out-of-line constructor.
extern "C" {
void FUN_020001e0(char *dst, const char *src);
void FUN_020080b4(char *buf, const char *fmt, ...);
void FUN_02006364(int value, int *a, int *b, int *c);
extern const char DAT_0200a484[];
extern const char DAT_0200a488[];
extern const char DAT_0200a490[];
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
    char buffer[128];
    C02001f10 *text;
    int x, y;
    C02004ef8(const char *s, int px, int py, unsigned char a);
    virtual ~C02004ef8();
    virtual void Update();
};

C02004ef8::~C02004ef8()
{
    delete text;
}

C02004ef8::C02004ef8(const char *s, int px, int py, unsigned char a)
{
    text = new C02001f10(0, 28, a);
    FUN_020001e0(buffer, s);
    x = px;
    y = py;
}
