#include "render.h"

#include <stdint.h>
#include <zephyr/drivers/display.h>
#include <zephyr/logging/log.h>

#define DISPLAY_NODE DT_NODELABEL(display)
const static struct device* display = DEVICE_DT_GET(DISPLAY_NODE);

static uint8_t framebuffer[FRAMEBUFFER_SIZE];
static struct display_buffer_descriptor buffer_desc = {
    .buf_size = FRAMEBUFFER_SIZE,
    .width = DISPLAY_WIDTH,
    .height = DISPLAY_HEIGHT,
    .pitch = DISPLAY_WIDTH,
    .frame_incomplete = false
};

int render_clear_screen() {
    memset(framebuffer, 0x00, FRAMEBUFFER_SIZE);

    return 0;
}

int render_init() {
    if (!device_is_ready(display)) {
        return -1;
    }

    return render_clear_screen();
}

int render_car_frame(const struct sprite* frame, enum DisplayPosition pos) {
    uint8_t pos_x;
    uint8_t pos_y;

    switch(pos & 0x0F) {
        case 0x00:
            // Left
            pos_x = 0;
            break;

        case 0x01:
            // Center
            pos_x = (DISPLAY_WIDTH - frame->width) / 2;
            break;

        case 0x02:
            pos_x = DISPLAY_WIDTH - frame->width;
            break;
        
        default:
            return 1;
    }

    switch (pos & 0xF0) {
        case 0x00:
            // Top
            pos_y = 0;
            break;

        case 0x10:
            // Middle
            pos_y = (DISPLAY_HEIGHT - frame->height) / 2;
            break;

        case 0x20:
            // Bottom
            pos_y = DISPLAY_HEIGHT - frame->height;
            break;

        default:
            return 1;
    }

    return render_car_frame_absolute(frame, pos_x, pos_y);
}

int render_car_frame_absolute(const struct sprite* sprite, uint8_t pos_x, uint8_t pos_y) {
    if (sprite == NULL) {
        printk("Frame is NULL! Aborting frame render...\n");
        return 1;
    }

    for(uint8_t y = 0; y < sprite->height / 8; y++){
        for(uint8_t x = 0; x < sprite->width; x++) {
            printk("x: %i y: %i\n", x, y);
            k_msleep(10);
            framebuffer[((pos_y + y) * DISPLAY_WIDTH) + pos_x + x] ^= sprite->data[(y * sprite->width) + x];
        }
    }

    return 0;
}

int render_update_screen(){
    return display_write(display, 0, 0, &buffer_desc, framebuffer);
}