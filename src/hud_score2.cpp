// 0x020041D8. 2-player score HUD (vtable 0x02018F70).
extern "C" {
void FUN_020001e0(char *dst, const char *src);
void FUN_020001e4(char *dst, const char *src);
struct Info { int a, b, c; const char *name; };
extern Info *DAT_02019738;
extern const char DAT_0200a484[];
extern const char DAT_0200a49c[];
extern const char DAT_0200a4a0[];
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

class C02004ce4 : public C02004ef8 {
public:
    int *score;
    C02004ce4(int *sc, int px, int py, unsigned char a)
        : C02004ef8(DAT_0200a484, px, py, a)
    {
        score = sc;
    }
    virtual ~C02004ce4();
    virtual void ProcessInput();
};

class Base : public Object {
public:
    void *children;
    Base();
    virtual ~Base();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
    void AddChild(Object *child);
};

class C020041d8 : public Base {
public:
    C020041d8(int *s1, int *s2);
    virtual ~C020041d8();
};

C020041d8::C020041d8(int *s1, int *s2)
{
    char name[32];
    FUN_020001e0(name, DAT_02019738->name);
    FUN_020001e4(name, DAT_0200a49c);
    AddChild(new C02004ef8(name, 0, 0, 0));
    FUN_020001e0(name, DAT_02019738->name);
    FUN_020001e4(name, DAT_0200a4a0);
    AddChild(new C02004ef8(name, 240, 0, 2));
    AddChild(new C02004ce4(s1, 0, 10, 0));
    AddChild(new C02004ce4(s2, 240, 10, 2));
}
