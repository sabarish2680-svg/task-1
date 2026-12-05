
#ifndef ULTRASONIC_SIM_H
#define ULTRASONIC_SIM_H

#include "esp_err.h"

typedef enum {
    SENSOR_FRONT = 0,
    SENSOR_LEFT,
    SENSOR_RIGHT,
    SENSOR_COUNT
} sensor_position_t;

esp_err_t ultrasonic_sim_init(void);

esp_err_t ultrasonic_sim_set_distances(
    float front,
    float left,
    float right
);

esp_err_t ultrasonic_sim_read(
    sensor_position_t sensor,
    float *distance_cm
);

#endif
