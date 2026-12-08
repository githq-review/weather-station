#pragma once

#include <stdint.h>

typedef struct {
    float temperature_c;
    float humidity_pct;
    float pressure_hpa;
    float wind_speed_ms;
    float rain_mm;
} reading_t;

void sensors_init(void);
reading_t sensors_read(void);
