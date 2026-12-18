// 0x020032D8-0x020033BB. Floating score popup (vtable 0x02018E08).
typedef unsigned short u16;

extern "C" {
unsigned int FUN_020001a4();
void FUN_020080b4(char *buf, const char *fmt, int value);
extern const char DAT_0200a480[];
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

struct TextData {
    char pad[72];
};

class Text : public TextData {
public:
    virtual ~Text();
    virtual void Print(const char *text, int x, int y);
};

class C02001b08 : public Text {
public:
    int tail;
    C02001b08(int a, int b, int c, int d);
};

class C02003358 : public Object {
public:
    C02001b08 *text;            // 0x08
    int life;                   // 0x0C
    int x, y;                   // 0x10
    int vx;                     // 0x18
    char buffer[52];            // 0x1C

    C02003358(int x, int y, int value, int arg);
    virtual ~C02003358();
    virtual void ProcessInput();
    virtual void Update();
};

void C02003358::Update()
{
    text->Print(buffer, x >> 8, y >> 8);
}

void C02003358::ProcessInput()
{
    x += vx;
    y -= 128;
    life--;
    if (life == 0)
        dead = 1;
}

C02003358::~C02003358()
{
    delete text;
}

C02003358::C02003358(int px, int py, int value, int arg)
{
    life = 60;
    x = px;
    y = py;
    vx = (u16)FUN_020001a4() % 256 - 128;
    text = new C02001b08(0, 4, 1, arg);
    FUN_020080b4(buffer, DAT_0200a480, value);
}
