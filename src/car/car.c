#include "car.h"
#include "zephyr/sleep.h"
#include "zephyr/sys/printk.h"
#include "zephyr/sys/util.h"

#include <math.h>
#include <stdlib.h>

/* 
    Cars
*/
static struct car cars[CAR_COUNT];

// Bobcar
#include "cars/bobcar/bobcar.h"

int cars_init(){
    // Bobcar
    cars[0] = (struct car) {
        .name = "Bobcar",
        .game_spritesheet = &bobcar_game_spritesheet,
        .menu_spritesheet = &bobcar_menu_spritesheet
    };

    return 0;
}

const struct sprite* car_get_game_frame(uint8_t id, int rotation) {
    // Sprite has to be calculated from 5 frames
    return cars[id].game_spritesheet->frames[(uint8_t) round(((double) (rotation % 360) * 5) / 360)];
}

const struct sprite* car_get_menu_frame(uint8_t id, int rotation) {
    return cars[id].menu_spritesheet->frames[(uint8_t) ((((double) CLAMP(rotation, 0, 360)) / 360) * cars[id].menu_spritesheet->frame_count)];
}