#include <stdio.h>
#include "driver/gpio.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ultrasonic.h"

#define TRIG_PIN GPIO_NUM_18
#define ECHO_PIN GPIO_NUM_19

void app_main(void)
{
    ESP_ERROR_CHECK(ultrasonic_init(TRIG_PIN, ECHO_PIN));

    printf("Ultrasonic Distance Measurement Started\n");

    while (1) {
        float distance = 0;
        esp_err_t result = ultrasonic_read_cm(&distance);

        if (result == ESP_OK) {
            printf("Distance: %.2f cm\n", distance);
        } else if (result == ESP_ERR_TIMEOUT) {
            printf("No object detected / Echo timeout\n");
        } else {
            printf("Error: %s\n", esp_err_to_name(result));
        }

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
