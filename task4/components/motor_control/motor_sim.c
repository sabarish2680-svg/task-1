
#include <stdio.h>
#include "motor_sim.h"

static uint8_t motor_speed = 0;
static sim_direction_t current_direction = SIM_STOP;

void motor_sim_init(void)
{
    motor_speed = 0;
    current_direction = SIM_STOP;
    printf("[MOTOR SIM] Initialized\n");
}

void motor_sim_set_speed(uint8_t speed)
{
    if (speed <= 100) {
        motor_speed = speed;
        printf("[MOTOR SIM] Speed: %u%%\n", motor_speed);
    }
}

void motor_sim_move(sim_direction_t direction)
{
    current_direction = direction;

    const char *names[] = {
        "STOP", "FORWARD", "BACKWARD", "LEFT", "RIGHT"
    };

    if (direction <= SIM_RIGHT) {
        printf("[MOTOR SIM] Direction: %s | Speed: %u%%\n",
               names[direction], motor_speed);
    }
}

void motor_sim_stop(void)
{
    current_direction = SIM_STOP;
    motor_speed = 0;
    printf("[MOTOR SIM] Motors stopped\n");
}
