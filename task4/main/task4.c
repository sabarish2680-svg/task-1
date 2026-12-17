
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"
#include "esp_err.h"
#include "ultrasonic_sim.h"
#include "motor_sim.h"

#define OBSTACLE_THRESHOLD_CM 30.0f
#define MOTOR_SPEED 45

static const char *TAG = "TASK4";

static float front = 100.0f;
static float left = 80.0f;
static float right = 60.0f;

static SemaphoreHandle_t sensor_mutex;

static const float scenarios[][3] = {
    {100, 80, 60},
    {20, 85, 40},
    {18, 35, 90},
    {100, 70, 65},
    {22, 95, 30},
    {100, 75, 80}
};

#define SCENARIO_COUNT (sizeof(scenarios) / sizeof(scenarios[0]))

void sensor_task(void *arg)
{
    float f, l, r;
    int i = 0;

    while (1) {
        ultrasonic_sim_set_distances(
            scenarios[i][0], scenarios[i][1], scenarios[i][2]);

        if (ultrasonic_sim_read(SENSOR_FRONT, &f) == ESP_OK &&
            ultrasonic_sim_read(SENSOR_LEFT, &l) == ESP_OK &&
            ultrasonic_sim_read(SENSOR_RIGHT, &r) == ESP_OK) {

            xSemaphoreTake(sensor_mutex, portMAX_DELAY);
            front = f;
            left = l;
            right = r;
            xSemaphoreGive(sensor_mutex);

            ESP_LOGI(TAG,
                "Distances | Front: %.1f cm | Left: %.1f cm | Right: %.1f cm",
                f, l, r);
        }

        i = (i + 1) % SCENARIO_COUNT;
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void motor_task(void *arg)
{
    float f, l, r;

    motor_sim_init();
    motor_sim_set_speed(MOTOR_SPEED);

    ESP_LOGI(TAG, "Software motor simulator started");

    while (1) {
        xSemaphoreTake(sensor_mutex, portMAX_DELAY);
        f = front;
        l = left;
        r = right;
        xSemaphoreGive(sensor_mutex);

        if (f > OBSTACLE_THRESHOLD_CM) {
            ESP_LOGI(TAG, "Path clear - Moving Forward");
            motor_sim_move(SIM_FORWARD);
        } else {
            ESP_LOGW(TAG, "Obstacle detected!");
            motor_sim_stop();

            if (l > r) {
                ESP_LOGI(TAG, "Left side clearer - Turning Left");
                motor_sim_set_speed(MOTOR_SPEED);
                motor_sim_move(SIM_LEFT);
            } else {
                ESP_LOGI(TAG, "Right side clearer - Turning Right");
                motor_sim_set_speed(MOTOR_SPEED);
                motor_sim_move(SIM_RIGHT);
            }
        }

        vTaskDelay(pdMS_TO_TICKS(800));
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "Task 4: Obstacle Avoiding Robot");

    ESP_ERROR_CHECK(ultrasonic_sim_init());

    sensor_mutex = xSemaphoreCreateMutex();

    if (sensor_mutex == NULL) {
        ESP_LOGE(TAG, "Failed to create sensor mutex");
        return;
    }

    xTaskCreate(sensor_task, "sensor_task", 3072, NULL, 5, NULL);
    xTaskCreate(motor_task, "motor_task", 4096, NULL, 4, NULL);

    ESP_LOGI(TAG, "FreeRTOS tasks created successfully");
}
