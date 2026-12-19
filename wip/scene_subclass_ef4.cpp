// 0x02005EF4. Scene object subclass.
extern "C" {
int FUN_02000164(int a, int b);
}

#define SIGN(v) (1 - (((unsigned)(v) >> 31) << 1))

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

class C02005abc : public C02008250 {
public:
    int kind;                   // 0x08
    int a[5];                   // 0x0C
    int speed;                  // 0x20
    int px;                     // 0x24
    int py;                     // 0x28
    int f44, f48, f52, f56;
    int vx;                     // 0x3C
    int vy;                     // 0x40
    int f68;
    int cnt;                    // 0x48
    int limit;                  // 0x4C
    int k;                      // 0x50
    int h84, h88, idx;
    int timer;                  // 0x60
    C02005abc();
    virtual ~C02005abc();
    virtual void ProcessInput();
    virtual void Update();
    virtual void M2006210();
};

class C02005ef4 : public C02005abc {
public:
    C02005ef4();
    virtual void ProcessInput();
};

C02005ef4::C02005ef4()
{
    int h = speed / 2;
    int y = py + h;
    py = y;
    vx = -213 * SIGN(px);
    int t = 60;
    int kk = k;
    int d = FUN_02000164((70 * kk + 1) * 16, 70);
    int top = -80 - d;
    if (kk == 2)
        top -= 16;
    int v = (top << 8) - y + h;
    int tt = t * 3;
    vy = FUN_02000164(v - tt * 2 * t, t);
    limit = tt;
}

void C02005ef4::ProcessInput()
{
    if (--timer <= 0) {
        vy += 12;
        py += vy;
        if (++cnt > limit)
            dead = 1;
    }
}
