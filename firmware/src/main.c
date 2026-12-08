#include <stdio.h>

#include "esp_sleep.h"
#include "sensors.h"
#include "uplink.h"

#define READING_INTERVAL_US (5ULL * 60 * 1000 * 1000)

// Wakes up, sends one reading and goes back to sleep: the radio is off between readings.
void app_main(void) {
    sensors_init();
    uplink_connect();

    reading_t reading = sensors_read();
    uplink_send(&reading);
    uplink_disconnect();

    // TODO: keep counting rain tips while asleep (ULP coprocessor).
    esp_sleep_enable_timer_wakeup(READING_INTERVAL_US);
    esp_deep_sleep_start();
}
