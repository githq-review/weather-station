#include "sensors.h"

#include "bme280.h"
#include "driver/gpio.h"
#include "esp_timer.h"

#define RAIN_GAUGE_PIN GPIO_NUM_27
#define ANEMOMETER_PIN GPIO_NUM_26
#define MM_PER_TIP 0.2794f
#define MS_PER_PULSE_HZ 0.667f
// The reed switch bounces for a few milliseconds on every tip.
#define RAIN_DEBOUNCE_US 50000

static volatile uint32_t rain_tips;
static volatile uint32_t wind_pulses;
static volatile int64_t last_tip_us;

static void IRAM_ATTR on_rain_tip(void *arg) {
    int64_t now = esp_timer_get_time();
    if (now - last_tip_us < RAIN_DEBOUNCE_US) {
        return;
    }
    last_tip_us = now;
    rain_tips++;
}

static void IRAM_ATTR on_wind_pulse(void *arg) {
    wind_pulses++;
}

void sensors_init(void) {
    bme280_init();
    gpio_set_intr_type(RAIN_GAUGE_PIN, GPIO_INTR_NEGEDGE);
    gpio_set_intr_type(ANEMOMETER_PIN, GPIO_INTR_NEGEDGE);
    gpio_install_isr_service(0);
    gpio_isr_handler_add(RAIN_GAUGE_PIN, on_rain_tip, NULL);
    gpio_isr_handler_add(ANEMOMETER_PIN, on_wind_pulse, NULL);
}

reading_t sensors_read(void) {
    bme280_sample_t sample = bme280_sample();
    reading_t reading = {
        .temperature_c = sample.temperature,
        .humidity_pct = sample.humidity,
        .pressure_hpa = sample.pressure / 100.0f,
        .wind_speed_ms = wind_pulses * MS_PER_PULSE_HZ / 60.0f,
        .rain_mm = rain_tips * MM_PER_TIP,
    };
    wind_pulses = 0;
    rain_tips = 0;
    return reading;
}
