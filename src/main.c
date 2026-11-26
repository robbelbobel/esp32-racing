#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/logging/log.h>

#include "game/game.h"
#include "zephyr/kernel.h"
#include "zephyr/sleep.h"

int main() {
    game_init();

    while(!game_tick(k_uptime_ticks())) {
        k_msleep(10);
    }

    return 0;
}