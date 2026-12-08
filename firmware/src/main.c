#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sensors.h"
#include "uplink.h"

#define READING_INTERVAL_MS (5 * 60 * 1000)

void app_main(void) {
    sensors_init();
    uplink_connect();

    while (true) {
        reading_t reading = sensors_read();
        uplink_send(&reading);
        vTaskDelay(pdMS_TO_TICKS(READING_INTERVAL_MS));
    }
}
