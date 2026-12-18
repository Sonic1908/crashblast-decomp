// 0x02000A74-0x02000E9B. The shooting gallery itself.
#include "game.hpp"

inline int Max(int a, int b)
{
    if (a < b)
        a = b;
    return a;
}

inline int Min(int a, int b)
{
    if (a > b)
        a = b;
    return a;
}

C02000a74::C02000a74(Data *d)
{
    data = d;
    spawner = new C020026d8(data->players == 1 ? data->round
                            : (data->round + 25 > 50 ? 50 : data->round + 25));
    spawner->M020027b4(data);
    FUN_020004a8(3, DAT_02010578, DAT_02011aa8, 3, 31, 3);
    FUN_02000204(2, DAT_02011c30, 2, 23, 2, 1);
    FUN_02000204(1, DAT_0201230c, 1, 15, 1, 1);
    FUN_02000204(0, DAT_02012934, 0, 7, 0, 1);
    AddChild(new C02003d38(data, &data->best, &data->timer));
    if (data->players == 1)
        AddChild(new C020040e0(&data->score[0]));
    else if (data->players == 2)
        AddChild(new C020041d8(&data->score[0], &data->score[1]));
    intro = new C02004ae0(data);
    AddChild(intro);
    Base::ProcessInput();
    best = data->best;
}

void C02000a74::ProcessInput()
{
    if (intro) {
        if (DAT_02019558->Pressed(1)) {
            RemoveChild(intro);
            delete intro;
            intro = 0;
            AddChild(new C0200056c(data));
            crateY = 0;
            crateX = 0;
            AddChild(new C02003eac(&data->ammo[data->current], &crateX, &crateY));
            FUN_0200830c(DAT_02016bac, 0xFF, -1);
        }
    } else {
        int points = CheckHits();
        data->score[data->current] = Max(data->score[data->current] + points, 0);
        if (data->players == 2)
            data->best = Max(best, data->score[data->current]);
        spawner->M02002898(this);
        if (data->timer)
            data->timer--;
    }
    Base::ProcessInput();
}

// Both accessors are needed to get the same register allocation as the original.
inline Target *&GetTarget(int j) { return DAT_0201a0e8[j]; }
inline Shot *&GetShot(int i) { return DAT_02019638[i]; }

// Tests every live shot against every live target; returns the points scored.
int C02000a74::CheckHits()
{
    int total = 0;
    for (int i = 0; i < DAT_0201954c; i++) {
        if (!DAT_02019638[i]->dead) {
            Vec pos, screen;
            GetShot(i)->GetPos(&pos);
            GetShot(i)->M020020f8(&screen);
            screen.z = pos.z;
            for (int j = 0; j < DAT_020195b4; j++) {
                if (GetTarget(j)->dead)
                    continue;
                if (GetShot(i)->dead)
                    break;
                if (GetTarget(j)->M02006224(&screen)) {
                    int value = GetTarget(j)->M02006280();
                    if (GetTarget(j)->M0200626c()) {        // ammo crate
                        crateX = screen.x >> 8;
                        crateY = screen.y >> 8;
                        data->ammo[data->current] = Min(data->ammo[data->current] + value, 30);
                        data->crates[data->current]++;
                    } else if (value > 0) {
                        data->enemies[data->current]++;
                    } else {
                        data->friends[data->current]++;
                    }
                    if (value > 0)
                        data->hits[data->current]++;
                    total += value;
                    AddChild(new C02004f90(FUN_02000164((pos.z >> 8) - 208, 70), &pos));
                    AddChild(new C02003358(screen.x, screen.y, value, 0));
                    GetShot(i)->dead = 1;
                    GetTarget(j)->dead = 1;
                    if (value < 0)
                        FUN_0200830c(DAT_02017ff0, 0xFF, -1);
                    else
                        FUN_0200830c(DAT_02018590, 0xFF, -1);
                }
            }
        }
    }
    return total;
}

void C02000a74::Update()
{
    FUN_02008178();
    Base::Update();
}

C02000a74::~C02000a74()
{
    delete spawner;
}
