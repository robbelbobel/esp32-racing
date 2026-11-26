#include "game.h"

#include <stdint.h>

#include "../render/render.h"
#include "../race/race.h"
#include "../menu/menu.h"

// Car Assets
#define CAR_COUNT 1

static int64_t last_time;
static struct car* cars[CAR_COUNT];

static struct car* car_selected = NULL;
static enum GameState game_state = Menu;

int game_init() {
    render_init();
    menu_init();
    cars_init();
}

int game_tick(int64_t time) {
    int64_t deltatime = time - last_time;

    /* 
        Rendering
     */
    int err = render_clear_screen();

    switch(game_state) {
        case Menu:
            menu_tick(deltatime);
            break;
        case InGame:
            game_tick(deltatime);
            break;
    }

    last_time = time;

    return err;
}