// 0x0200539C-0x02005417. Sine/cosine lookup by 12-bit angle.
class C02005418 {
public:
    int sinTab[256];
    int cosTab[256];
    void M0200539c(int *out1, int *out2, int angle);
};

void C02005418::M0200539c(int *out1, int *out2, int angle)
{
    int quad = (angle >> 10) & 3;
    int idx = (angle >> 2) & 255;
    switch (quad) {
    case 0:
        *out2 = sinTab[idx];
        *out1 = cosTab[idx];
        break;
    case 1:
        *out2 = -sinTab[idx];
        *out1 = cosTab[idx];
        break;
    case 2:
        *out2 = -sinTab[idx];
        *out1 = -cosTab[idx];
        break;
    case 3:
        *out2 = sinTab[idx];
        *out1 = -cosTab[idx];
        break;
    }
}
