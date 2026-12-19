// 0x0200056C-0x02000677. Background scene object (vtable 0x02018CE0).
extern "C" {
int FUN_0200366c(int a, int b, int c, int d);
void *FUN_020035f8(int h);
void FUN_02007880(void *dst, const void *src);
void FUN_02003b74(const void *p, int a, int b);
void *FUN_02000540(int size);
void FUN_020088b0(void *dst, const void *src, int n);
extern const char DAT_0200a5e8[], DAT_0200a704[], DAT_0200a724[], DAT_0200a744[], DAT_0200a764[];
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
    void Shift() { x <<= 8; y <<= 8; z <<= 8; }
};

struct SceneData {
    int a, b, mode;
};

class C0200056c : public Base {
public:
    Vec3 a;                     // 0x0C
    Vec3 b;                     // 0x18
    Vec3 c;                     // 0x24
    Vec3 d;                     // 0x30
    SceneData *data;            // 0x3C
    void *buffer;               // 0x40
    int h68;                    // 0x44
    int h72;                    // 0x48
    int tail;                   // 0x4C

    C0200056c(SceneData *s);
    void SetupBoxes(int w, int h, int depth)
    {
        a.Set(-w, -h, depth);
        b.Set(w, h, depth);
        c.Set(0, 0, depth);
    }
    void M020008f8();
    virtual ~C0200056c();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
};

C0200056c::C0200056c(SceneData *s)
{
    h72 = FUN_0200366c(32, 32, 240 << 8, -1);
    FUN_02007880(FUN_020035f8(h72), DAT_0200a5e8);
    FUN_02003b74(s->mode == 0 ? DAT_0200a724 : DAT_0200a704, 240, 16);
    h68 = FUN_0200366c(64, 64, 224 << 8, -1);
    buffer = FUN_02000540(2048);
    FUN_02003b74(s->mode == 0 ? DAT_0200a764 : DAT_0200a744, 224, 16);
    SetupBoxes(104, 64, 208);
    a.Shift();
    b.Shift();
    c.Shift();
    tail = 0;
    data = s;
    M020008f8();
    FUN_020088b0(buffer, FUN_020035f8(h68), 512);
}
