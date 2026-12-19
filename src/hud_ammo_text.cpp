// 0x02003D38. HUD with three labels (vtable 0x02018FE8).
extern "C" {
void FUN_020001e0(char *dst, const char *src);
void FUN_020001e4(char *dst, const char *src);
struct Info2 { int a; const char *s4; const char *s8; };
struct Info { int a, b, c; const char *name; const char *fmt1; const char *fmt2; };
struct Item { int a; int type; int c; };
void FUN_020080b4(char *buf, const char *fmt, ...);
extern Info2 *DAT_02019738;
extern const char DAT_0200a484[];
extern const char DAT_0200a494[];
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

class C02004c44 : public C02004ef8 {
public:
    char name[32];              // 0x94
    int *value;                // 0xB4
    C02004c44(const char *n, int *v, int px, int py, unsigned char a)
        : C02004ef8(DAT_0200a484, px, py, a)
    {
        FUN_020001e0(name, n);
        value = v;
    }
    virtual ~C02004c44();
    virtual void ProcessInput();
};

class C02004d90 : public C02004ef8 {
public:
    int *score;
    C02004d90(int *sc, int px, int py, unsigned char a)
        : C02004ef8(DAT_0200a484, px, py, a)
    {
        score = sc;
    }
    virtual ~C02004d90();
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


class C02003d38 : public Base {
public:
    C02003d38(int *p1, int *p2, int *p3);
    virtual ~C02003d38();
};

C02003d38::C02003d38(int *p1, int *p2, int *p3)
{
    AddChild(new C02004c44(DAT_02019738->s8, p1, 120, 0, 1));
    AddChild(new C02004c44(DAT_02019738->s4, p2, 120, 10, 1));
    AddChild(new C02004d90(p3, 120, 20, 1));
}
