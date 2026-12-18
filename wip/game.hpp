#ifndef GAME_HPP
#define GAME_HPP
#include "base.hpp"
#include "input.hpp"

struct Data {                   // 0x54 bytes, per-player arrays have 2 entries
    int round;                  // 0x00
    int players;                // 0x04, 1 or 2
    int current;                // 0x08
    int score[2];               // 0x0C
    int unk14[2];               // 0x14
    int timer;                  // 0x1C
    int best;                   // 0x20
    int unk24[2];               // 0x24
    int hits[2];                // 0x2C
    int enemies[2];             // 0x34
    int friends[2];             // 0x3C
    int crates[2];              // 0x44
    int ammo[2];                // 0x4C
};

struct Vec {
    int x, y, z;
};

// Classes named Cxxxxxxxx carry their constructor's address.
typedef unsigned short u16;

struct Round {                      // 3 bytes per round
    unsigned char kinds;            // bit mask of the target kinds that may appear
    unsigned int interval : 6;
    unsigned int count : 4;
    unsigned int time : 3;
    unsigned int chance : 3;        // of an extra target
} __attribute__((packed));

struct Lane {
    int x0, y0, x1, y1;
};

class C020026d8 {               // spawns the targets of a round
public:
    int round;                      // 0x00, zero based
    unsigned int kinds;             // 0x04, bit mask
    unsigned int chance;            // 0x08, percent chance of an extra target
    int spawned;                    // 0x0C
    int timer;                      // 0x10
    int delay;                      // 0x14
    Lane lanes[3];                  // 0x18
    int bonusTimer;                 // 0x48

    C020026d8(int round);
    void M020027b4(Data *data);
    void M02002898(Base *scene);
    Object *M020029c4(int kind, unsigned int mask, int speed);
};
class C02003d38 : public Object {
    char pad[4];
public:
    C02003d38(Data *data, int *best, int *timer);
};
class C020040e0 : public Object {
    char pad[4];
public:
    C020040e0(int *score);
};
class C020041d8 : public Object {
    char pad[4];
public:
    C020041d8(int *score1, int *score2);
};
class C02004ae0 : public Object {
    char pad[4];
public:
    C02004ae0(Data *data);
};
class C0200056c : public Object {
    char pad[80 - 8];
public:
    C0200056c(Data *data);
};
class C02003eac : public Object {
    char pad[384 - 8];
public:
    C02003eac(int *ammo, int *x, int *y);
};
class C02004f90 : public Object {
    char pad[32 - 8];
public:
    C02004f90(int a, Vec *pos);
};
class C02003358 : public Object {
    char pad[36 - 8];
public:
    C02003358(int x, int y, int value, int b);
};
class Shot : public Object {
public:
    virtual void GetPos(Vec *out);
    void M020020f8(Vec *screen);
};
class Target : public Object {
public:
    bool M02006224(Vec *screen);
    int M02006280();
    bool M0200626c();
};

extern "C" {
int FUN_02000164(int a, int b);
void FUN_02000204(int bg, const char *data, int a, int b, int c, int d);
void FUN_020004a8(int bg, const char *a, const char *b, int c, int d, int e);
void FUN_02008178();
void FUN_0200830c(const char *p, int a, int b);
extern const char DAT_02010578[], DAT_02011aa8[], DAT_02011c30[], DAT_0201230c[];
extern const char DAT_02012934[], DAT_02016bac[], DAT_02017ff0[], DAT_02018590[];
extern int DAT_0201954c, DAT_020195b4;
extern Shot *DAT_02019638[];
extern Target *DAT_0201a0e8[];
}

class C02000a74 : public Base {
public:
    int best;                   // 0x0C
    Data *data;                 // 0x10
    C020026d8 *spawner;         // 0x14
    C02004ae0 *intro;           // 0x18
    int crateX, crateY;         // 0x1C, screen position of the last crate hit

    C02000a74(Data *data);
    virtual ~C02000a74();
    virtual void ProcessInput();
    virtual void Update();
    int CheckHits();
};
#endif
