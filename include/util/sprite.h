#ifndef BITMAP_H
#define BITMAP_H

#include <stdint.h>

struct sprite {
    const uint8_t width;
    const uint8_t height;

    const uint8_t data[];
};

#endif