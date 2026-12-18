typedef unsigned char u8;

struct Vec {
    int x, y, z;
    void operator+=(const Vec &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
    }
    Vec &operator=(const Vec &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

extern "C" {
void *FUN_02007c00(int size);
void FUN_02007b74(void *p);
void FUN_02007880(void *dst, const void *src);
int FUN_02000164(int a, int b);
int FUN_02000178(int a, int b, int c, int d, int e);
void FUN_020033c4(int sprite);
void FUN_020037a0(int sprite, int a, int b, int c);
void FUN_020037fc(int sprite, int x, int y);
int FUN_02003718(int x, int y, int w, int h, int z);
void FUN_02003500(int sprite, int v);
void FUN_020080f0(Vec *screen, Vec *world);
void FUN_020089e4(void *dst, const void *src, int n);
extern int DAT_0200eb10[];
extern int DAT_02019554, DAT_0201954c;
extern class C02001f44 *DAT_02019638[];
extern void *DAT_02019550;
}

class Object {
public:
    u8 dead;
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

class C02001f44 : public C02008250 {
public:
    Vec pos;                    // 0x08
    Vec screen;                 // 0x14
    Vec target;                 // 0x20
    Vec velocity;               // 0x2C
    Vec step;                   // 0x38
    int unk44;
    u8 hit;                     // 0x48
    int sprite;                 // 0x4C

    C02001f44(Vec *pos, Vec *target, Vec *step);
    virtual ~C02001f44();
    virtual void ProcessInput();
    virtual void Update();
    virtual void GetPos(Vec *out);
    virtual void Forward(int x);
    void M020020f8(Vec *out);
    void M02002194(Vec *p);
};

C02001f44::C02001f44(Vec *p, Vec *t, Vec *st)
{
    if (DAT_02019554 == 0) {
        DAT_02019550 = FUN_02007c00(1024);
        FUN_02007880(DAT_02019550, DAT_0200eb10);
    }
    DAT_02019554++;
    sprite = FUN_02000178(32, 32, 2, DAT_0200eb10[0], -1);
    pos = *p;
    target = *t;
    step = *st;
    Vec d;
    d.x = target.x - pos.x;
    d.y = target.y - pos.y;
    d.z = target.z - pos.z;
    Vec e = d;
    FUN_020089e4(&e, &e, 12);
    int q = FUN_02000164(target.z - pos.z, step.z);
    d.x = FUN_02000164(e.x, q);
    d.y = FUN_02000164(e.y, q);
    d.z = FUN_02000164(e.z, q);
    Vec f = d;
    FUN_020089e4(&f, &f, 12);
    velocity = f;
    unk44 = 0;
    hit = 0;
}

void C02001f44::Update()
{
    Vec *s = &screen;
    FUN_020080f0(s, &pos);
    FUN_020037fc(sprite, screen.x >> 8, screen.y >> 8);
    FUN_020037a0(sprite, screen.z, screen.z, 0);
    bool miss = FUN_02003718(screen.x >> 8, s->y >> 8, 32, 32, 2) == 0;
    if (miss)
        hit = 1;
    else if (hit)
        dead = 1;
    if (pos.z > 0x1CC00)
        dead = 1;
}

void C02001f44::M020020f8(Vec *out)
{
    *out = screen;
}

void C02001f44::Forward(int x)
{
    FUN_02003500(sprite, x << 4);
}

void C02001f44::GetPos(Vec *out)
{
    *out = pos;
}

void C02001f44::ProcessInput()
{
    if (pos.z < target.z) {
        pos += velocity;
        pos.z += step.z;
    } else {
        pos += step;
    }
}

void C02001f44::M02002194(Vec *p)
{
    bool miss = FUN_02003718(p->x >> 8, p->y >> 8, 32, 32, 2) == 0;
    if (miss)
        hit = 1;
    else if (hit)
        dead = 1;
}

C02001f44::~C02001f44()
{
    FUN_020033c4(sprite);
    int i = 0;
    while (i < DAT_0201954c && DAT_02019638[i] != this)
        i++;
    DAT_0201954c--;
    while (i < DAT_0201954c) {
        DAT_02019638[i] = DAT_02019638[i + 1];
        i++;
    }
    int n = --DAT_02019554;
    if (n == 0) {
        FUN_02007b74(DAT_02019550);
        DAT_02019550 = (void *)n;
    }
}
