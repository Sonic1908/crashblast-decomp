// 0x020036F4. Turns on the display flags and calls the setup routine.
typedef unsigned char u8;

extern "C" void FUN_0200343c();

int EnableDisplay()
{
    volatile u8 *reg = (volatile u8 *)0x04000000;
    reg[1] = (reg[1] | 0x10) & 0x7F;
    reg[0] = reg[0] | 0x40;
    FUN_0200343c();
    return 0;
}
