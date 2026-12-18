// 0x02002268. Drops one reference to the shared resource; true when it was freed.
extern "C" {
void FUN_02007b74(void *p);
extern int DAT_02019554;
extern void *DAT_02019550;
}

bool Release()
{
    int n = --DAT_02019554;
    if (n == 0) {
        FUN_02007b74(DAT_02019550);
        DAT_02019550 = (void *)n;
    }
    return DAT_02019554 == 0;
}
