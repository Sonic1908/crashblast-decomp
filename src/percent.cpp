// 0x020061D4. Hit percentage: 100 * hits / total.
struct C020061d4 {
    char pad[72];
    int hits;
    int total;
    int M020061d4();
};

int C020061d4::M020061d4()
{
    return 100 * hits / total;
}
