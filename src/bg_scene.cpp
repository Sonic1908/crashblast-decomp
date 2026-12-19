// 0x020009E0-0x02000A73. Background scene object: Draw, Update and destructor.
extern "C" {
void FUN_020037fc(int h, int x, int y);
void FUN_02003500(int h, int v);
void FUN_020036b8(int h);
void FUN_02000534(void *p);
void *FUN_020035f8(int h);
void FUN_02007880(void *dst, const void *src);
void FUN_02003bcc(void *dst, int index, int cnt);
void FUN_02003b74(const void *p, int a, int b);
extern const void *DAT_02019500[];
extern unsigned int DAT_02019548;
}

struct DmaRegs {
    void *src;
    void *dst;
    unsigned int cnt;
};
#define REG_DMA3 (*(volatile DmaRegs *)0x040000D4)

class Object {
public:
    unsigned char dead;
    Object();
    virtual ~Object();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
};

class Base : public Object {
public:
    void *children;
    Base();
    virtual ~Base();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
};

struct Vec3 {
    int x, y, z;
    void Set(int a, int b, int c) { x = a; y = b; z = c; }
};

class C0200056c : public Base {
public:
    Vec3 a;                     // 0x0C
    Vec3 b;                     // 0x18
    Vec3 c;                     // 0x24
    Vec3 d;                     // 0x30
    void *data;                 // 0x3C
    void *buffer;               // 0x40
    int h68;                    // 0x44
    int h72;                    // 0x48
    int tail;                   // 0x4C

    virtual ~C0200056c();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
};

void C0200056c::Draw()
{
    REG_DMA3.src = buffer;
    REG_DMA3.dst = FUN_020035f8(h68);
    REG_DMA3.cnt = 0x84000200;
    (void)REG_DMA3.cnt;
}

void C0200056c::Update()
{
    FUN_020037fc(h72, (c.x >> 8) + 120, (c.y >> 8) + 80);
    FUN_02003500(h72, 0);
    FUN_020037fc(h68, 120, 128);
    FUN_02003500(h68, 0);
    Base::Update();
}

C0200056c::~C0200056c()
{
    FUN_020036b8(h72);
    FUN_020036b8(h68);
    if (buffer)
        FUN_02000534(buffer);
}
