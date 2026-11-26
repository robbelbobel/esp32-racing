#include "menu.h"

#include <stdlib.h>

#include "../render/render.h"
#include "../car/car.h"

static uint16_t car_rotation = 0;

static struct menu_selection* selection;

int _menu_rotate_car(uint64_t deltatime) {
    car_rotation += deltatime * ANIMATION_SPEED;
    car_rotation %= 360;

    return 0;
}

int _menu_render(uint64_t deltatime) {
    render_clear_screen();
    const struct sprite * frame = car_get_menu_frame(0, car_rotation);

    render_car_frame(frame, MiddleCenter);
    render_update_screen();

    return 0;
}

int menu_init() {
    selection = malloc(sizeof(struct menu_selection));

    return 0;
}

int menu_tick(uint64_t deltatime) {
    _menu_rotate_car(deltatime);
    _menu_render(deltatime);
    return 0;
}
