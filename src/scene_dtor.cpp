// 0x02005C84-0x02005D53. Destructor of the scene object that tracks itself in a global list.
extern "C" {
void FUN_020036b8(int handle);
extern char DAT_020195e0[];
extern int DAT_020195b4;
extern int DAT_020195b8[];
extern int DAT_020195dc;
extern void *DAT_0201a0c4[];
extern void *DAT_0201a0c0;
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

class C02005abc : public C02008250 {
public:
    int kind;                   // 0x08
    char pad[72];               // 0x0C
    int h84;                    // 0x54
    int h88;                    // 0x58
    int index;                  // 0x5C
    virtual ~C02005abc();
    virtual void ProcessInput();
    virtual void Update();
    virtual void M2006210();
};

extern C02005abc *DAT_0201a0e8[];

C02005abc::~C02005abc()
{
    if (h88 != -1)
        FUN_020036b8(h88);
    FUN_020036b8(h84);
    DAT_020195e0[index] = 0;
    int i;
    for (i = 0; i < DAT_020195b4 && DAT_0201a0e8[i] != this; i++)
        ;
    DAT_020195b4--;
    int k = kind;
    for (; i < DAT_020195b4; i++)
        DAT_0201a0e8[i] = DAT_0201a0e8[i + 1];
    if (--DAT_020195b8[k] == 0) {
        delete (char *)DAT_0201a0c4[k];
        DAT_0201a0c4[k] = 0;
    }
    if (--DAT_020195dc == 0) {
        delete (char *)DAT_0201a0c0;
        DAT_0201a0c0 = 0;
    }
}
