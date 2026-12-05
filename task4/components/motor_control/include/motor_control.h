
#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include "esp_err.h"
#include <stdint.h>

typedef enum {
    MOTOR_STOP = 0,
    MOTOR_FORWARD,
    MOTOR_BACKWARD,
    MOTOR_LEFT,
    MOTOR_RIGHT
} motor_direction_t;

esp_err_t motor_control_init(void);

esp_err_t motor_set_speed(uint8_t speed);

esp_err_t motor_move(motor_direction_t direction);

esp_err_t motor_stop(void);

#endif
