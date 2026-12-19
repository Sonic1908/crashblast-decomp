// 0x02004A68-0x02004B8F. HUD message classes (vtables 0x02019010 and 0x02019038).
extern "C" {
void FUN_020001e0(char *dst, const char *src);
void FUN_020001e4(char *dst, const char *src);
struct Info { int a, b, c; const char *name; const char *fmt1; const char *fmt2; };
struct Item { int a; int type; int c; };
void FUN_020080b4(char *buf, const char *fmt, ...);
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

class C02004e5c : public C02004ef8 {
public:
    C02004e5c(const char *s, int px, int py, unsigned char a) : C02004ef8(s, px, py, a) {}
    virtual ~C02004e5c();
    virtual void Update();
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

class C02004a68 : public Base {
public:
    C02004a68(const char *s, int y);
    virtual ~C02004a68();
};

C02004a68::C02004a68(const char *s, int y)
{
    AddChild(new C02004ef8(s, 120, y + 80, 1));
}

class C02004ae0 : public Base {
public:
    C02004ae0(Item *it);
    virtual ~C02004ae0();
};

C02004ae0::C02004ae0(Item *it)
{
    char buf[32];
    if (it->type == 2)
        FUN_020080b4(buf, DAT_02019738->fmt1, it->c + 1, it->a);
    else
        FUN_020080b4(buf, DAT_02019738->fmt2, it->a);
    AddChild(new C02004e5c(buf, 120, 112, 1));
}
