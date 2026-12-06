
#include <stdio.h>
#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/ledc.h"
#include "esp_err.h"
#include "esp_log.h"

#define SERVO_FREQUENCY       50
#define SERVO_RESOLUTION      LEDC_TIMER_16_BIT
#define SERVO_MIN_PULSE_US    500
#define SERVO_MAX_PULSE_US    2500
#define SERVO_STEP_DELAY_MS   20

static const char *TAG = "TASK5_ARM";

typedef struct {
    const char *name;
    int gpio;
    ledc_channel_t channel;
    int min_angle;
    int max_angle;
    int safe_angle;
    int current_angle;
} servo_t;

static servo_t servos[] = {
    {"Base",     18, LEDC_CHANNEL_0,  0, 180, 90, 90},
    {"Shoulder", 19, LEDC_CHANNEL_1, 20, 160, 90, 90},
    {"Elbow",    21, LEDC_CHANNEL_2, 20, 160, 90, 90},
    {"Gripper",  22, LEDC_CHANNEL_3,  0,  90, 20, 20}
};

#define SERVO_COUNT (sizeof(servos) / sizeof(servos[0]))

static uint32_t angle_to_duty(int angle)
{
    uint32_t pulse_us =
        SERVO_MIN_PULSE_US +
        ((uint32_t)angle * (SERVO_MAX_PULSE_US -
                            SERVO_MIN_PULSE_US)) / 180;

    return (pulse_us * 65536ULL * SERVO_FREQUENCY) / 1000000;
}

static void servo_init(void)
{
    ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER_0,
        .duty_resolution = SERVO_RESOLUTION,
        .freq_hz = SERVO_FREQUENCY,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ESP_ERROR_CHECK(ledc_timer_config(&timer));

    for (int i = 0; i < SERVO_COUNT; i++) {
        ledc_channel_config_t channel = {
            .gpio_num = servos[i].gpio,
            .speed_mode = LEDC_LOW_SPEED_MODE,
            .channel = servos[i].channel,
            .intr_type = LEDC_INTR_DISABLE,
            .timer_sel = LEDC_TIMER_0,
            .duty = angle_to_duty(servos[i].safe_angle),
            .hpoint = 0
        };

        ESP_ERROR_CHECK(ledc_channel_config(&channel));

        servos[i].current_angle = servos[i].safe_angle;
    }

    ESP_LOGI(TAG, "Four servo channels initialized at 50 Hz");
}

static void servo_move_to(int index, int target_angle)
{
    servo_t *servo = &servos[index];

    if (target_angle < servo->min_angle)
        target_angle = servo->min_angle;

    if (target_angle > servo->max_angle)
        target_angle = servo->max_angle;

    int step = (target_angle > servo->current_angle) ? 1 : -1;

    while (servo->current_angle != target_angle) {
        servo->current_angle += step;

        uint32_t duty = angle_to_duty(servo->current_angle);

        ESP_ERROR_CHECK(
            ledc_set_duty(LEDC_LOW_SPEED_MODE,
                          servo->channel, duty));

        ESP_ERROR_CHECK(
            ledc_update_duty(LEDC_LOW_SPEED_MODE,
                             servo->channel));

        vTaskDelay(pdMS_TO_TICKS(SERVO_STEP_DELAY_MS));
    }

    ESP_LOGI(TAG, "%s moved to %d degrees",
             servo->name, target_angle);
}

static void move_arm(int base, int shoulder,
                     int elbow, int gripper)
{
    servo_move_to(0, base);
    servo_move_to(1, shoulder);
    servo_move_to(2, elbow);
    servo_move_to(3, gripper);
}

static void pick_and_place(void)
{
    ESP_LOGI(TAG, "Starting pick and place sequence");

    ESP_LOGI(TAG, "1. HOME POSITION");
    move_arm(90, 90, 90, 20);

    ESP_LOGI(TAG, "2. REACH BLOCK");
    move_arm(90, 120, 60, 20);

    ESP_LOGI(TAG, "3. GRIP BLOCK");
    servo_move_to(3, 75);
    vTaskDelay(pdMS_TO_TICKS(500));

    ESP_LOGI(TAG, "4. LIFT BLOCK");
    move_arm(90, 85, 110, 75);

    ESP_LOGI(TAG, "5. MOVE TO TARGET");
    move_arm(150, 85, 110, 75);

    ESP_LOGI(TAG, "6. RELEASE BLOCK");
    servo_move_to(3, 20);
    vTaskDelay(pdMS_TO_TICKS(500));

    ESP_LOGI(TAG, "7. RETURN HOME");
    move_arm(90, 90, 90, 20);

    ESP_LOGI(TAG, "Pick and place sequence completed");
}

void app_main(void)
{
    ESP_LOGI(TAG, "Task 5: Robotic Arm Controller");

    servo_init();

    vTaskDelay(pdMS_TO_TICKS(1000));

    pick_and_place();

    ESP_LOGI(TAG, "Task 5 demonstration finished");
}
