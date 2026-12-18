// 0x020003FC. Writes the scroll registers of a background layer.
typedef unsigned short u16;

void SetBgOffset(int bg, u16 x, u16 y)
{
    volatile u16 *reg;
    switch (bg) {
    case 0:
        reg = (volatile u16 *)0x04000010;
        break;
    case 1:
        reg = (volatile u16 *)0x04000014;
        break;
    case 2:
        reg = (volatile u16 *)0x04000018;
        break;
    case 3:
        reg = (volatile u16 *)0x0400001C;
        break;
    default:
        return;
    }
    *reg = x;
    reg++;
    *reg = y;
}
