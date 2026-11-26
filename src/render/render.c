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

int render_car_frame(const struct sprite* sprite, enum DisplayPosition pos) {
    if (sprite == NULL) {
        printk("Frame is NULL! Aborting frame render...\n");
        return 1;
    }

    uint8_t pos_x;
    uint8_t pos_y;

    printk("Halt1\n");
    printk("sprite=%p pos=0x%x\n", (const void *)sprite, (unsigned)pos);
    k_msleep(1000);

    switch(pos & 0x0F) {
        case 0x00:
            // Left
            pos_x = 0;
            break;

        case 0x01:
            // Center
            pos_x = (DISPLAY_WIDTH - sprite->width) / 2;
            break;

        case 0x02:
            // Right
            pos_x = DISPLAY_WIDTH - sprite->width;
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
            pos_y = (DISPLAY_HEIGHT - sprite->height) / 2;
            break;

        case 0x20:
            // Bottom
            pos_y = DISPLAY_HEIGHT - sprite->height;
            break;

        default:
            return 1;
    }

    printk("Halt2\n");
    k_msleep(1000);

    return render_car_frame_absolute(sprite, pos_x, pos_y);
}

int render_car_frame_absolute(const struct sprite* sprite, uint8_t pos_x, uint8_t pos_y) {
    if (sprite == NULL) {
        printk("Frame is NULL! Aborting frame render...\n");
        k_msleep(1000);
        return 1;
    }

    printk("sprite: %p\n", sprite);
    k_msleep(1000);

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