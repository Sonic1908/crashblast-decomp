// 0x02004B90-0x02004C23. Ammo icon row Update and destructor.
extern "C" {
void *FUN_02007c00(int n);
void FUN_02007880(void *h, const void *p);
extern const char DAT_0200ec14[];
int FUN_02000164(int a, int b);
int FUN_02000178(int a, int b, int c, void *h, int d);
void FUN_020033c4(int id);
void FUN_02003500(int id, int v);
void FUN_02000174(int id, int x, int y);
void FUN_02007b74(void *h);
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

#define ABS(x) (((x) ^ ((x) >> 31)) - ((x) >> 31))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

struct IconPos {
    int x, y;
};

class C02003eac : public Object {
public:
    int *ammo;                  // 0x08
    void *handle;               // 0x0C
    int ids[30];                // 0x10
    IconPos pos[30];            // 0x88
    int *px;                    // 0x178
    int *py;                    // 0x17C

    C02003eac(int *a, int *x, int *y);
    virtual ~C02003eac();
    virtual void ProcessInput();
    virtual void Update();
};

void C02003eac::Update()
{
    for (int i = 0; i < 30; i++) {
        if (ids[i] != -1) {
            FUN_02003500(ids[i], 0);
            FUN_02000174(ids[i], pos[i].x, pos[i].y);
        }
    }
}

C02003eac::~C02003eac()
{
    FUN_02007b74(handle);
    handle = 0;
    int i = 0;
    int *p = ids;
    do {
        if (i > 29 || *p == -1)
            break;
        FUN_020033c4(*p);
        p++;
        i++;
    } while (1);
}
