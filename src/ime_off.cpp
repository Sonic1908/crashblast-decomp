// 0x0200252C-0x02002537. Disables interrupts (REG_IME = 0).
typedef volatile unsigned short vu16;
#define REG_IME (*(vu16 *)0x04000208)

extern "C" void FUN_0200252c()
{
    REG_IME = 0;
}
