// 0x02008AD0-0x02008B77. Destructors of the HUD label classes (they inline the base destructor).
extern "C" {
void FUN_020001e0(char *dst, const char *src);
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
    virtual ~C02004ef8() { delete text; }
    virtual void Update();
};

class C02004ce4 : public C02004ef8 {
public:
    int *score;
    virtual ~C02004ce4();
    virtual void ProcessInput();
};

class C02004d90 : public C02004ef8 {
public:
    int *score;
    virtual ~C02004d90();
    virtual void ProcessInput();
};

class C02004e5c : public C02004ef8 {
public:
    virtual ~C02004e5c();
    virtual void Update();
};

C02004ce4::~C02004ce4() {}
C02004d90::~C02004d90() {}
C02004e5c::~C02004e5c() {}
