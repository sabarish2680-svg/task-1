
#include "ultrasonic_sim.h"
#include <stddef.h>

static float simulated_distances[SENSOR_COUNT] = {
    100.0f,
    80.0f,
    60.0f
};

esp_err_t ultrasonic_sim_init(void)
{
    return ESP_OK;
}

esp_err_t ultrasonic_sim_set_distances(
    float front,
    float left,
    float right)
{
    if (front <= 0 || left <= 0 || right <= 0) {
        return ESP_ERR_INVALID_ARG;
    }

    simulated_distances[SENSOR_FRONT] = front;
    simulated_distances[SENSOR_LEFT] = left;
    simulated_distances[SENSOR_RIGHT] = right;

    return ESP_OK;
}

esp_err_t ultrasonic_sim_read(
    sensor_position_t sensor,
    float *distance_cm)
{
    if (distance_cm == NULL || sensor >= SENSOR_COUNT) {
        return ESP_ERR_INVALID_ARG;
    }

    *distance_cm = simulated_distances[sensor];

    return ESP_OK;
}
