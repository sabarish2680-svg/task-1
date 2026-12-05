
#ifndef MOTOR_SIM_H
#define MOTOR_SIM_H

#include <stdint.h>

typedef enum {
    SIM_STOP = 0,
    SIM_FORWARD,
    SIM_BACKWARD,
    SIM_LEFT,
    SIM_RIGHT
} sim_direction_t;

void motor_sim_init(void);
void motor_sim_set_speed(uint8_t speed);
void motor_sim_move(sim_direction_t direction);
void motor_sim_stop(void);

#endif
