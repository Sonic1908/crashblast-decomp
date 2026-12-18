// 0x02006DB8-0x02006DFB. Key repeat for held buttons.
#include "menu_types.hpp"

int Repeat::Get() { return keys; }

void Repeat::Set(int k)
{
    if (k == 0) {
        timer = -1;
        keys = k;
    } else if (timer == -1) {
        timer = 30;
        keys = k;
    } else if (timer == 0) {
        timer = 5;
        keys = k;
    } else {
        timer--;
        keys = 0;
    }
}

Repeat::Repeat()
{
    keys = 0;
    timer = -1;
}
