// 0x02005E28. Subclass constructor of the scene object.
extern "C" {
int FUN_02000164(int a, int b);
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

class C02008250 : public Object {
public:
    C02008250();
    virtual ~C02008250();
};

#define SIGN(v) (1 - (((unsigned)(v) >> 31) << 1))
#define ABS(v) (((v) ^ ((v) >> 31)) - ((v) >> 31))

class C02005abc : public C02008250 {
public:
    int kind;                   // 0x08
    int w0[5];                  // 0x0C
    int speed;                  // 0x20
    int w1;
    int x;                      // 0x28
    int w2[5];
    int v64;                    // 0x40
    int w3[2];
    int v76;                    // 0x4C
    int k;                      // 0x50
    int h84;                    // 0x54
    int h88;                    // 0x58
    int index;                  // 0x5C
    C02005abc();
    void Step(int amount) { x += SIGN(x) * amount; }
    virtual ~C02005abc();
    virtual void ProcessInput();
    virtual void Update();
    virtual void M2006210();
};

class C02005e28 : public C02005abc {
public:
    C02005e28();
};

C02005e28::C02005e28()
{
    int xx = x;
    int sg = SIGN(xx);
    int sp = speed;
    x = xx + sg * sp;
    int s = SIGN(x);
    int vv = -227 * s;
    v64 = vv;
    int kk = k;
    int d = FUN_02000164((70 * kk + 1) * 16, 70);
    int top = -80 - d;
    int bot = 48 - d;
    if (kk == 2)
        bot -= 16;
    int a = kk == 2 ? bot + 16 - top : bot - top;
    int av = ABS(vv);
    v76 = FUN_02000164((a << 8) + sp * 2, av);
}
