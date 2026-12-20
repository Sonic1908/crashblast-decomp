// 0x02003824-0x0200385F. Counts sprites in all priority lists.
typedef unsigned char u8;
struct SpLink {
    u8 b0;
    u8 flags;
    u8 prev;
    u8 next;
};
extern u8 DAT_0201a070[];
extern SpLink DAT_02019d3c[];

extern "C" int FUN_02003824()
{
    int count = 0;
    for (int i = 0; i <= 3; i++) {
        int h = DAT_0201a070[i];
        int n = DAT_02019d3c[h].prev;
        while (n != h) {
            count++;
            n = DAT_02019d3c[n].prev;
        }
    }
    return count;
}
