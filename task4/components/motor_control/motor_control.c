
#include "motor_control.h"
#include "driver/gpio.h"
#include "driver/ledc.h"

#define LEFT_PWM_GPIO   GPIO_NUM_25
#define RIGHT_PWM_GPIO  GPIO_NUM_26

#define LEFT_IN1_GPIO   GPIO_NUM_18
#define LEFT_IN2_GPIO   GPIO_NUM_19

#define RIGHT_IN1_GPIO  GPIO_NUM_21
#define RIGHT_IN2_GPIO  GPIO_NUM_22

#define PWM_FREQUENCY   1000
#define PWM_RESOLUTION  LEDC_TIMER_10_BIT
#define PWM_MAX_DUTY    1023

#define LEFT_CHANNEL    LEDC_CHANNEL_0
#define RIGHT_CHANNEL   LEDC_CHANNEL_1

static uint8_t current_speed = 50;
static bool initialized = false;

static esp_err_t apply_speed(uint8_t speed)
{
    uint32_t duty = ((uint32_t)speed * PWM_MAX_DUTY) / 100;

    esp_err_t err = ledc_set_duty(
        LEDC_LOW_SPEED_MODE, LEFT_CHANNEL, duty);
    if (err != ESP_OK) return err;

    err = ledc_update_duty(LEDC_LOW_SPEED_MODE, LEFT_CHANNEL);
    if (err != ESP_OK) return err;

    err = ledc_set_duty(
        LEDC_LOW_SPEED_MODE, RIGHT_CHANNEL, duty);
    if (err != ESP_OK) return err;

    return ledc_update_duty(LEDC_LOW_SPEED_MODE, RIGHT_CHANNEL);
}

static esp_err_t set_direction(
    int left_in1, int left_in2,
    int right_in1, int right_in2)
{
    gpio_set_level(LEFT_IN1_GPIO, left_in1);
    gpio_set_level(LEFT_IN2_GPIO, left_in2);
    gpio_set_level(RIGHT_IN1_GPIO, right_in1);
    gpio_set_level(RIGHT_IN2_GPIO, right_in2);

    return ESP_OK;
}

esp_err_t motor_control_init(void)
{
    gpio_config_t gpio_config_data = {
        .pin_bit_mask =
            (1ULL << LEFT_IN1_GPIO) |
            (1ULL << LEFT_IN2_GPIO) |
            (1ULL << RIGHT_IN1_GPIO) |
            (1ULL << RIGHT_IN2_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    esp_err_t err = gpio_config(&gpio_config_data);
    if (err != ESP_OK) return err;

    ledc_timer_config_t timer_config = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = PWM_RESOLUTION,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = PWM_FREQUENCY,
        .clk_cfg = LEDC_AUTO_CLK
    };

    err = ledc_timer_config(&timer_config);
    if (err != ESP_OK) return err;

    ledc_channel_config_t left_channel = {
        .gpio_num = LEFT_PWM_GPIO,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEFT_CHANNEL,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0
    };

    err = ledc_channel_config(&left_channel);
    if (err != ESP_OK) return err;

    ledc_channel_config_t right_channel = {
        .gpio_num = RIGHT_PWM_GPIO,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = RIGHT_CHANNEL,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0
    };

    err = ledc_channel_config(&right_channel);
    if (err != ESP_OK) return err;

    initialized = true;
    return motor_stop();
}

esp_err_t motor_set_speed(uint8_t speed)
{
    if (!initialized) return ESP_ERR_INVALID_STATE;
    if (speed > 100) return ESP_ERR_INVALID_ARG;

    current_speed = speed;
    return apply_speed(speed);
}

esp_err_t motor_move(motor_direction_t direction)
{
    if (!initialized) return ESP_ERR_INVALID_STATE;

    esp_err_t err;

    switch (direction) {
        case MOTOR_FORWARD:
            err = set_direction(1, 0, 1, 0);
            break;

        case MOTOR_BACKWARD:
            err = set_direction(0, 1, 0, 1);
            break;

        case MOTOR_LEFT:
            err = set_direction(0, 1, 1, 0);
            break;

        case MOTOR_RIGHT:
            err = set_direction(1, 0, 0, 1);
            break;

        case MOTOR_STOP:
            return motor_stop();

        default:
            return ESP_ERR_INVALID_ARG;
    }

    if (err != ESP_OK) return err;

    return apply_speed(current_speed);
}

esp_err_t motor_stop(void)
{
    if (!initialized) return ESP_ERR_INVALID_STATE;

    esp_err_t err = set_direction(0, 0, 0, 0);
    if (err != ESP_OK) return err;

    return apply_speed(0);
}
