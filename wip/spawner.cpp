#include "spawner.hpp"

C020026d8::C020026d8(int r)
{
    round = r - 1;
    kinds = DAT_02008ee4[round].kinds;
    chance = DAT_02008ee4[round].chance * 10 + 30;
    for (int i = 0; i < 3; i++) {
        int n = i * 70 + 1;
        int h = FUN_02000164(n * 16, 70);
        int y = 48 - h;
        if (i == 2)
            y -= 16;
        lanes[i].y1 = y;
        y = -80 - h;
        if (i == 2)
            y -= 16;
        lanes[i].y0 = y;
        int w = FUN_02000164(n * 120, 210);
        lanes[i].x0 = -120 - w;
        lanes[i].x1 = w + 120;
    }
    bonusTimer = FUN_020001a4() & 0x1FF;
    timer = 0;
    delay = (DAT_02008ee4[round].interval + 50) * 3 / 2;
}

void C020026d8::M020027b4(Data *data)
{
    FUN_020080e4(*(const int *)&DAT_02008ee4[round]);
    spawned = 0;
    if (data->players == 1) {
        data->best = 0;
        for (int i = 0; i <= round; i++)
            data->best += DAT_02008ee4[i].count * 50;
        data->timer = (DAT_02008ee4[round].time * 5 + 30) * DAT_02008ee4[round].count * 40 - 1800;
    } else {
        data->score[0] = data->score[1] = 0;
        data->timer = ((round - 25) * 5 + 30) * 60;
    }
    if (data->ammo[data->current] < 10)
        data->ammo[data->current] = 10;
}

void C020026d8::M02002898(Base *scene)
{
    timer--;
    bonusTimer--;
    if (bonusTimer == 0) {
        int r = FUN_020001b8(30);
        int speed = r + 75 + Sign(r - 15) * 20;
        scene->AddChild(M020029c4(8, kinds & ~0xC0, speed));
        bonusTimer = (u16)(FUN_020001a4() % 240) + 300;
    }
    if (timer == 0 || DAT_020195b4 == 0) {
        timer = delay;
        int speed;
        if (DAT_020195b4)
            speed = FUN_020001b8(30) + 75;
        else
            speed = 0;
        scene->AddChild(M020029c4((u16)(FUN_020001a4() % 5), kinds, speed));
        if ((u16)(FUN_020001a4() % 100) < chance) {
            int r = FUN_020001b8(30);
            int s = r + 75 + Sign(r - 15) * 40;
            int n = (u16)(FUN_020001a4() % 100);
            int kind;
            if (n < 40)
                kind = 6;
            else if (n < 75)
                kind = 5;
            else
                kind = 7;
            scene->AddChild(M020029c4(kind, kinds, s));
        }
    }
}

Object *C020026d8::M020029c4(int kind, unsigned int mask, int speed)
{
    spawned++;
    int bit = 1 << (u16)(FUN_020001a4() % 6);
    while (!(bit & mask)) {
        bit <<= 1;
        if (bit == 64)
            bit = 1;
    }
    int count = 1;
    if (mask & 64)
        count = 2;
    if (mask & 128)
        count++;
    Vec pos;
    int lane = FUN_0200016c(FUN_020001a4(), count);
    pos.z = lane;

    int d = lanes[lane].x1 - lanes[lane].x0;
    u16 r = FUN_020001a4();
    int q = FUN_02000164(d, 5);
    int v = lanes[lane].x0 + q + FUN_0200016c(r, q);
    pos.x = v;
    if (spawned & 1)
        pos.x = v + FUN_02000164(d * 2, 5);
    d = lanes[lane].y1 - lanes[lane].y0;
    r = FUN_020001a4();
    q = FUN_02000164(d, 5);
    v = lanes[lane].y0 + q + FUN_0200016c(r, q);
    pos.y = v;
    if (spawned & 1)
        pos.y = v + FUN_02000164(d * 2, 5);

    switch (bit) {
    case 1:
        pos.y = lanes[lane].y1;
        return new C02006198(kind, &pos, speed);
    case 32:
        pos.y = lanes[lane].y1;
        return new C02005fa4(kind, &pos, speed);
    case 2:
        pos.y = lanes[lane].y1;
        return new C02005ef4(kind, &pos, speed);
    case 4:
        pos.y = lanes[lane].y1;
        return new C02005e28(kind, &pos, speed);
    case 8:
        pos.y = lanes[lane].y0;
        return new C02005e28(kind, &pos, speed);
    case 16:
        pos.x = lanes[lane].x0;
        return new C020060f4(kind, &pos, speed);
    case 64:
        break;
    }
    return 0;
}
