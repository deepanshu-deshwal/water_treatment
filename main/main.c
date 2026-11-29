#include <stdio.h>
#include "api.h"

#define CYCLES          3
#define CYCLE_GAP_SEC   60

void app_main(void)
{
    hal_init();

    for (int c = 1; c <= CYCLES; c++) {
        printf("cycle %d\n", c);
        api_run_cycle();
        hal_wait_ms(CYCLE_GAP_SEC * 1000);
    }

    api_stop_all();
    printf("all cycles done\n");
}