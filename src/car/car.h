#ifndef CAR_H
#define CAR_H

#include <stdint.h>
#include <math.h>

#include <util/spritesheet.h>

#define CAR_GAME_FRAMES 5
#define CAR_GAME_WIDTH 64
#define CAR_GAME_HEIGHT 64

#define CAR_MENU_FRAMES 16
#define CAR_MENU_WIDTH 64
#define CAR_MENU_HEIGHT 64

#define CAR_COUNT 1

struct car {
    char* name;

    const struct spritesheet* game_spritesheet; // 0, 22.5, 45, 67.5, 90
    const struct spritesheet* menu_spritesheet;
};

int cars_init();

const struct sprite* car_get_game_frame(uint8_t id, int rotation);
const struct sprite* car_get_menu_frame(uint8_t id, int rotation);

#endif