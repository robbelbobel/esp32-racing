#ifndef RACE_H
#define RACE_H

#include <stdint.h>

int race_init();
int race_tick(uint64_t deltatime);

#endif