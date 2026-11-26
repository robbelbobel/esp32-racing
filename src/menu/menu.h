#ifndef MENU_H
#define MENU_H

#include <stdint.h>

#define ANIMATION_SPEED 1

struct menu_selection {
    uint8_t car;
    uint8_t track;
};

int menu_init();
int menu_tick(uint64_t deltatime);

#endif