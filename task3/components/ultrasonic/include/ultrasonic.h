#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include "esp_err.h"
#include "driver/gpio.h"

esp_err_t ultrasonic_init(gpio_num_t trig_pin, gpio_num_t echo_pin);
esp_err_t ultrasonic_read_cm(float *distance_cm);

#endif
