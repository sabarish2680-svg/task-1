#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_GPIO GPIO_NUM_18
#define BUTTON_GPIO GPIO_NUM_4

void app_main(void)
{
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);

    gpio_reset_pin(BUTTON_GPIO);
    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BUTTON_GPIO, GPIO_PULLUP_ONLY);

    while (1)
    {
        int button_state = gpio_get_level(BUTTON_GPIO);

        if (button_state == 0)
        {
            gpio_set_level(LED_GPIO, 1);
            printf("Button Pressed - LED ON\n");
        }
        else
        {
            gpio_set_level(LED_GPIO, 0);
            printf("Button Released - LED OFF\n");
        }

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}