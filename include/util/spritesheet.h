#ifndef SPRITESHEET_H
#define SPRITESHEET_H

#include "sprite.h"

struct spritesheet {
    const uint8_t frame_count;

    const struct sprite* frames[];
};

#endif