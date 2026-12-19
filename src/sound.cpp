// 0x02003CBC-0x02003D37. Sound/pool handle state (global at 0x0201A078).
extern "C" {
void FUN_02007a10(int id);
void FUN_02000534(void *mem);
void *FUN_02000540(int size);
struct Handle {
    int id;             // 0x00
    int a;              // 0x04
    int b;              // 0x08
    int c;              // 0x0C
    void *mem;          // 0x10
    int size;           // 0x14
};
extern Handle DAT_0201a078;
}

void Shutdown()
{
    if (DAT_0201a078.id != -1) {
        FUN_02007a10(DAT_0201a078.id);
        DAT_0201a078.id = -1;
    }
    if (DAT_0201a078.mem) {
        FUN_02000534(DAT_0201a078.mem);
        DAT_0201a078.mem = 0;
    }
}

int Init()
{
    DAT_0201a078.id = -1;
    DAT_0201a078.a = 1;
    DAT_0201a078.b = 0;
    DAT_0201a078.c = 0x100000;
    DAT_0201a078.mem = FUN_02000540(1024);
    if (!DAT_0201a078.mem)
        return -1;
    DAT_0201a078.size = 32;
    return 0;
}

int IsOpen()
{
    return DAT_0201a078.id != -1;
}
