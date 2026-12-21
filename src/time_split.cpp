// 0x02006364-0x020063AF. Splits a frame count into minutes, tens and units.
extern "C" void FUN_02006364(int t, int *a, int *b, int *c)
{
    int x = t / 60;
    int m = x / 60;
    x -= m * 60;
    int d = x / 10;
    x -= d * 10;
    *a = m;
    *b = d;
    *c = x;
}
