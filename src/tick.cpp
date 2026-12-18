// 0x020062F4. Counts up and marks the object dead once past its limit.
struct C020062f4 {
    unsigned char dead;
    char pad[71];
    int timer;
    int limit;
    void M020062f4();
};

void C020062f4::M020062f4()
{
    timer++;
    if (timer > limit)
        dead = 1;
}
