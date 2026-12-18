// 0x02003300. Moves a particle one step and kills it when its life runs out.
struct C02003300 {
    unsigned char dead;
    char pad[11];
    int life;
    int x;
    int y;
    int vx;
    void M02003300();
};

void C02003300::M02003300()
{
    x += vx;
    y -= 128;
    life--;
    if (life == 0)
        dead = 1;
}
