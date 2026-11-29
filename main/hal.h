#ifndef HAL_H
#define HAL_H

#include <stdbool.h>
#include <stdint.h>

// pumps
typedef enum {
    PUMP_WASTE_5000,
    PUMP_NORMAL_COAG,
    PUMP_NORMAL_FLOC,
    PUMP_WASTE_MIX,
    PUMP_DC,
    PUMP_COUNT
} pump_t;

// level sensors
typedef enum {
    LEVEL_5000,
    LEVEL_COAG,
    LEVEL_FLOC,
    LEVEL_MIX,
    LEVEL_COUNT
} level_t;

void hal_init(void);

void hal_pump(pump_t p, bool on);
bool hal_level_full(level_t s);

void hal_stepper_start(int rpm);
void hal_stepper_stop(void);

void hal_mixer(bool on);
void hal_dosing(bool on);

// timer
uint32_t hal_millis(void);
void hal_wait_ms(uint32_t ms);

#endif