#ifndef MENUS_HPP
#define MENUS_HPP
// Classes named Cxxxxxxxx carry their constructor's address.
#include "menu_types.hpp"

class Menu : public Base {
public:
    Item *items[8];
    int count;
    int selected;
    Repeat repeat;
    Arrows *arrows;

    Menu();
    virtual ~Menu();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
    void MoveCursor(int step);
    void AddItem(Item *item);
    void Reset();
};

class C02006558 : public Menu {
public:
    void *back;
    C02006558();
    virtual ~C02006558();
    virtual void Update();
    virtual void Draw();
};

class C02004a68 : public Object {
    char pad[4];
public:
    C02004a68(const char *gfx, int y);
};
class C0200437c : public Object {
    char pad[4];
public:
    C0200437c(void *data);
};
class C02006b20 : public Item {
    char pad[176 - 0x14];
public:
    C02006b20(const char *text, unsigned char *flag, int x, int y);
};
struct Vec {
    int x, y, z;
};
class C02005d54 : public Object {
    char pad[0x88 - 8];
public:
    C02005d54(int kind, Vec *pos);
};
class C020061d4 {
public:
    int M020061d4();
};
extern "C" C020061d4 *DAT_0201a0e8[];
#endif
