// 0x020015EC-0x0200163F. Animation object constructor and a small release helper.
typedef unsigned int u32;
typedef unsigned short u16;
struct Sheet {
    char *data;
    int count;
    int frameBytes;
};
struct AnimObj {
    Sheet *sheet;
    void *dst;
    int pos;
    int cur;
    AnimObj(void *sp);
};
extern "C" {
void *FUN_02007c00(int n);
void FUN_020088b0(void *src, void *dst, int ctl);
void FUN_02000534(void *p);
}

AnimObj::AnimObj(void *sp)
{
    Sheet *s = (Sheet *)sp;
    sheet = s;
    pos = 0;
    cur = -1;
    dst = FUN_02007c00(s->frameBytes);
    int zero = 0;
    FUN_020088b0(&zero, dst, ((s->frameBytes / 4) & 0x1FFFFF) | 0x1000000);
}

extern "C" void FUN_02001630(int *p)
{
    if (*p)
        FUN_02000534((void *)*p);
}
