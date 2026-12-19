// 0x02003EAC-0x020040DF. Ammo icon row HUD (vtable 0x02018FC0).
extern "C" {
void *FUN_02007c00(int n);
void FUN_02007880(void *h, const void *p);
extern const char DAT_0200ec14[];
int FUN_02000164(int a, int b);
int FUN_02000178(int a, int b, int c, void *h, int d);
void FUN_020033c4(int id);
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

C02003eac::C02003eac(int *a, int *x, int *y)
{
    ammo = a;
    px = x;
    py = y;
    handle = FUN_02007c00(32);
    FUN_02007880(handle, DAT_0200ec14);
    for (int i = 0; i < 30; i++) {
        ids[i] = -1;
        pos[i].x = -1;
        pos[i].y = -1;
    }
    int n = *ammo;
    if (n < 0)
        n = 0;
    if (n > 30)
        n = 30;
    for (int i = 0; i < n; i++) {
        ids[i] = FUN_02000178(8, 8, 0, handle, -1);
        pos[i].x = i * 8;
        pos[i].y = 152;
    }
}

void C02003eac::ProcessInput()
{
    int n = *ammo;
    if (n < 0)
        n = 0;
    if (n > 30)
        n = 30;
    int i;
    for (i = 0; i < n; i++) {
        if (ids[i] == -1)
            break;
        int dx = i * 8 - pos[i].x;
        int dy = 152 - pos[i].y;
        if (ABS(dx) > 8 || dy > 8) {
            int a = ABS(MAX(dy, dx));
            dx = FUN_02000164(dx * 8, a);
            dy = FUN_02000164(dy * 8, a);
        }
        if (dx)
            pos[i].x += dx;
        if (dy)
            pos[i].y += dy;
        if (dx != 0 || dy != 0)
            break;
    }
    if (ids[i] == -1) {
        ids[i] = FUN_02000178(8, 8, 0, handle, -1);
        pos[i].x = *px;
        pos[i].y = *py;
    }
    for (i = n; i < 30; i++) {
        if (ids[i] != -1) {
            FUN_020033c4(ids[i]);
            ids[i] = -1;
        }
    }
}
