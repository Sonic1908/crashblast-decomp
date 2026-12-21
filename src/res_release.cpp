// 0x0200630C-0x02006363. Releases a reference-counted pair of resources.
extern int DAT_020195b8[];
extern char *DAT_0201a0c4[];
extern int DAT_020195dc;
extern char *DAT_0201a0c0;

extern "C" int FUN_0200630c(int i)
{
    char *base = (char *)DAT_020195b8;
    int off = i * 4;
    int *c = (int *)(base + off);
    int n = *c - 1;
    *c = n;
    if (n == 0) {
        char **p = (char **)((char *)DAT_0201a0c4 + off);
        delete *p;
        *p = (char *)n;
    }
    int *c2 = &DAT_020195dc;
    n = *c2 - 1;
    *c2 = n;
    if (n == 0) {
        char **q = &DAT_0201a0c0;
        delete *q;
        *q = (char *)n;
    }
    bool r = false;
    if (*c == 0)
        r = true;
    return r;
}
