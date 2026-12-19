// 0x02004F90-0x020050F7. Sprite-backed game object (vtable 0x02019060).
extern "C" {
void FUN_020014a4(void *dst, const void *src, int n);
void FUN_02003b74(void *p, int a, int b);
void *FUN_0200159c();
void *FUN_02000178(int a, int b, int c, void *d, int e);
void FUN_02003500(void *handle, int v);
void FUN_020033c4(void *handle);
void FUN_02001558(void *anim);
unsigned char FUN_020015a0(void *anim);
void FUN_020015c8(void *anim, int flags);
void FUN_02001630(void *entry);
void FUN_020080f0(int *out, const void *src);
void FUN_020037fc(void *handle, int x, int y);
struct SheetInfo { void *a; int b; void *data; int c; int d; };
extern SheetInfo DAT_0200a4a4;
extern int DAT_02019568[];
extern char DAT_0201a090[];
}

struct AnimObj { char pad[16]; AnimObj(void *entry); };

struct Vec {
    int x, y, z;
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class Object {
public:
    unsigned char dead;
    Object();
    virtual ~Object();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
};

class C02008250 : public Object {
public:
    C02008250();
    virtual ~C02008250();
};

class C02004f90 : public C02008250 {
public:
    Vec pos;                    // 0x08
    void *anim;                 // 0x14
    void *handle;               // 0x18
    int slot;                   // 0x1C

    C02004f90(int a, Vec *p);
    void M02005030(int v);
    virtual ~C02004f90();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
    virtual void GetPos(Vec *out);
};

C02004f90::C02004f90(int a, Vec *p)
{
    pos = *p;
    slot = a;
    if (DAT_02019568[a] == 0) {
        FUN_020014a4(DAT_0201a090 + a * 16, &DAT_0200a4a4, 256 - a * 64);
        FUN_02003b74(DAT_0200a4a4.data, 208, 16);
    }
    DAT_02019568[a]++;
    anim = new AnimObj(DAT_0201a090 + slot * 16);
    handle = FUN_02000178(DAT_0200a4a4.c, DAT_0200a4a4.d, 208 << 8, FUN_0200159c(), -1);
}

void C02004f90::M02005030(int v)
{
    FUN_02003500(handle, v << 4);
}

void C02004f90::GetPos(Vec *out)
{
    *out = pos;
}

void C02004f90::Draw()
{
    FUN_02001558(anim);
}

void C02004f90::Update()
{
    int v[3];
    FUN_020080f0(v, &pos);
    FUN_020037fc(handle, v[0] >> 8, v[1] >> 8);
}

void C02004f90::ProcessInput()
{
    if (FUN_020015a0(anim))
        dead = 1;
}

C02004f90::~C02004f90()
{
    FUN_020033c4(handle);
    if (anim)
        FUN_020015c8(anim, 3);
    int s = slot;
    if (--DAT_02019568[s] == 0)
        FUN_02001630(DAT_0201a090 + s * 16);
}
