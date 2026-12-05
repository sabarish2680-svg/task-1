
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

typedef struct {
    float front;
    float left;
    float right;
} sensor_data_t;

static sensor_data_t sensor_data = {
    .front = 100.0f,
    .left = 80.0f,
    .right = 60.0f
};

static SemaphoreHandle_t sensor_mutex;

static const float room_scenarios[][3] = {
    {100.0f, 80.0f, 60.0f},
    {20.0f, 85.0f, 40.0f},
    {18.0f, 35.0f, 90.0f},
    {100.0f, 70.0f, 65.0f},
    {22.0f, 95.0f, 30.0f},
    {100.0f, 75.0f, 80.0f}
};

#define SCENARIO_COUNT \
    (sizeof(room_scenarios) / sizeof(room_scenarios[0]))

static void sensor_task(void *arg)
{
    float front, left, right;
    size_t scenario = 0;

    while (1) {
        ultrasonic_sim_set_distances(
            room_scenarios[scenario][0],
            room_scenarios[scenario][1],
            room_scenarios[scenario][2]
        );

        if (ultrasonic_sim_read(SENSOR_FRONT, &front) == ESP_OK &&
            ultrasonic_sim_read(SENSOR_LEFT, &left) == ESP_OK &&
            ultrasonic_sim_read(SENSOR_RIGHT, &right) == ESP_OK) {

            if (xSemaphoreTake(sensor_mutex, portMAX_DELAY) == pdTRUE) {
                sensor_data.front = front;
                sensor_data.left = left;
                sensor_data.right = right;
                xSemaphoreGive(sensor_mutex);
            }

            ESP_LOGI(TAG,
                "Distances | Front: %.1f cm | Left: %.1f cm | Right: %.1f cm",
                front, left, right);
        }

        scenario = (scenario + 1) % SCENARIO_COUNT;
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

static void motor_task(void *arg)
{
    sensor_data_t current;

    motor_sim_init();
    motor_sim_set_speed(MOTOR_SPEED);

    ESP_LOGI(TAG, "Software motor simulator started");

    while (1) {
        if (xSemaphoreTake(sensor_mutex, portMAX_DELAY) == pdTRUE) {
            current = sensor_data;
            xSemaphoreGive(sensor_mutex);
        }

        if (current.front > OBSTACLE_THRESHOLD_CM) {
            ESP_LOGI(TAG, "Path clear - Moving Forward");
            motor_sim_move(SIM_FORWARD);
        } else {
            ESP_LOGW(TAG, "Obstacle detected!");
            motor_sim_stop();

            if (current.left > current.right) {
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
