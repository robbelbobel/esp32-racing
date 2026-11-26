#ifndef RENDER_H
#define RENDER_H

#include <stdbool.h>

#include <zephyr/drivers/display.h>
#include <zephyr/device.h>
#include <zephyr/logging/log.h>

#include "../car/car.h"

#define DISPLAY_WIDTH 128
#define DISPLAY_HEIGHT 64
#define FRAMEBUFFER_SIZE (DISPLAY_WIDTH * DISPLAY_HEIGHT / 8)

enum DisplayPosition {
    TopLeft = 0x00,     TopCenter = 0x01,       TopRight = 0x02,
    MiddleLeft = 0x10,  MiddleCenter = 0x11,    MiddleRight = 0x12,
    BottomLeft = 0x20,  BottomCenter = 0x21,    BottomRight = 0x22
};

/* 
    RENDER FUNCTIONALITY
*/
int render_init();

int render_clear_screen();
int render_update_screen();

int render_car_frame(const struct sprite* frame, enum DisplayPosition pos);
int render_car_frame_absolute(const struct sprite* frame, uint8_t pos_x, uint8_t pos_y);


#endif