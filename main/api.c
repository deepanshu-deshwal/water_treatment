#include "api.h"
#include <stdio.h>

typedef enum { ST_PUMP, ST_DOSING, ST_STEPPER } type_t;

typedef struct {
    const char *name;
    type_t type;
    int id;          // pump id, or rpm for stepper
    int level;       // level sensor to stop on, -1 if none
    int run_sec;     // from the sheet
    int delay_sec;   // delay after the step
} step_t;

// 1 cycle 5KLD
static const step_t steps[] = {
    {"waste water to 5000 tank",   ST_PUMP,    PUMP_WASTE_5000,  LEVEL_5000, 720, 1},
    {"normal water to coag tank",  ST_PUMP,    PUMP_NORMAL_COAG, LEVEL_COAG, 264, 1},
    {"normal water to floc tank",  ST_PUMP,    PUMP_NORMAL_FLOC, LEVEL_FLOC, 58,  1},
    {"waste water to mixing tank", ST_PUMP,    PUMP_WASTE_MIX,   LEVEL_MIX,  264, 1},
    {"powder dosing",              ST_DOSING,  0,                -1,         60,  1},
    {"coagulant mixing",           ST_STEPPER, 80,               -1,         600, 3},
    {"dc pump",                    ST_PUMP,    PUMP_DC,          -1,         60,  1},
};

#define STEP_COUNT (sizeof(steps) / sizeof(steps[0]))

// wait for run_sec, quit early if the tank is full
static void run_for(const step_t *s)
{
    uint32_t start = hal_millis();

    while (hal_millis() - start < (uint32_t)s->run_sec * 1000) {
        if (s->level >= 0 && hal_level_full(s->level)) {
            printf("tank full, stopping early\n");
            break;
        }
        hal_wait_ms(100);
    }
}

static void run_step(const step_t *s)
{
    printf("start: %s\n", s->name);

    switch (s->type) {
    case ST_PUMP:
        hal_pump(s->id, true);
        run_for(s);
        hal_pump(s->id, false);
        break;
    case ST_DOSING:
        hal_dosing(true);
        run_for(s);
        hal_dosing(false);
        break;
    case ST_STEPPER:
        hal_mixer(true);
        hal_stepper_start(s->id);
        run_for(s);
        hal_stepper_stop();
        hal_mixer(false);
        break;
    }

    printf("done: %s\n", s->name);
    hal_wait_ms(s->delay_sec * 1000);
}

void api_run_cycle(void)
{
    for (int i = 0; i < STEP_COUNT; i++) {
        run_step(&steps[i]);
    }
}

void api_stop_all(void)
{
    for (int i = 0; i < PUMP_COUNT; i++) hal_pump(i, false);
    hal_stepper_stop();
    hal_mixer(false);
    hal_dosing(false);
}