#ifndef GAME_H
#define GAME_H

#include <stdint.h>

enum GameState {
    Menu,
    InGame
};

int game_init();
int game_tick(int64_t time);

#endif