// 0x02005310-0x0200539B. Builds the sine/cosine lookup tables with an integer circle algorithm.
extern "C" {
int FUN_02000164(int a, int b);
}

class C02005418 {
public:
    int sinTab[256];
    int cosTab[256];
    void M02005310();
};

void C02005418::M02005310()
{
    int y = 0;
    int x = 256;
    int c = -511;
    int d = 1;
    int e = 0;
    int n = 0;
    do {
        y++;
        e += d;
        d += 2;
        if (e * 2 + c > 0) {
            x--;
            e += c;
            c += 2;
        }
        int a = FUN_02000164(n << 7, 180);
        if (a > 127)
            a = 127;
        sinTab[a] = x;
        cosTab[a] = -y;
        sinTab[255 - a] = y;
        cosTab[255 - a] = -x;
        n++;
    } while (x >= y);
}
