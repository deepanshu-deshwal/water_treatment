#include "hal.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// gpio map for our esp32-s2 micro controller board, see schematic
static const int pump_pin[PUMP_COUNT] = {1, 2, 3, 4, 5};
static const int level_pin[LEVEL_COUNT] = {6, 7, 8, 9};

#define STEP_PIN    10
#define DIR_PIN     11
#define EN_PIN      12   // driver enable, active low
#define MIXER_PIN   13
#define DOSING_PIN  14

#define STEPS_PER_REV 200

static esp_timer_handle_t step_timer;
static bool step_level = false;

static void out_pin(int pin)
{
    gpio_reset_pin(pin);
    gpio_set_direction(pin, GPIO_MODE_OUTPUT);
    gpio_set_level(pin, 0);
}

// toggles step pin, 2 toggles = 1 step
static void step_cb(void *arg)
{
    step_level = !step_level;
    gpio_set_level(STEP_PIN, step_level);
}

void hal_init(void)
{
    for (int i = 0; i < PUMP_COUNT; i++) out_pin(pump_pin[i]);

    for (int i = 0; i < LEVEL_COUNT; i++) {
        gpio_reset_pin(level_pin[i]);
        gpio_set_direction(level_pin[i], GPIO_MODE_INPUT);
        gpio_set_pull_mode(level_pin[i], GPIO_PULLDOWN_ONLY);
    }

    out_pin(STEP_PIN);
    out_pin(DIR_PIN);
    out_pin(EN_PIN);
    gpio_set_level(EN_PIN, 1);   // disabled
    out_pin(MIXER_PIN);
    out_pin(DOSING_PIN);

    esp_timer_create_args_t args = { .callback = step_cb, .name = "step" };
    esp_timer_create(&args, &step_timer);
}

void hal_pump(pump_t p, bool on)
{
    gpio_set_level(pump_pin[p], on);
}

bool hal_level_full(level_t s)
{
    return gpio_get_level(level_pin[s]);
}

void hal_stepper_start(int rpm)
{
    uint64_t steps_per_sec = (uint64_t)rpm * STEPS_PER_REV / 60;
    uint64_t half_period_us = 1000000 / (steps_per_sec * 2);

    gpio_set_level(DIR_PIN, 1);
    gpio_set_level(EN_PIN, 0);
    esp_timer_start_periodic(step_timer, half_period_us);
}

void hal_stepper_stop(void)
{
    esp_timer_stop(step_timer);
    gpio_set_level(STEP_PIN, 0);
    gpio_set_level(EN_PIN, 1);
}

void hal_mixer(bool on)
{
    gpio_set_level(MIXER_PIN, on);
}

void hal_dosing(bool on)
{
    gpio_set_level(DOSING_PIN, on);
}

uint32_t hal_millis(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000);
}

void hal_wait_ms(uint32_t ms)
{
    vTaskDelay(pdMS_TO_TICKS(ms));
}