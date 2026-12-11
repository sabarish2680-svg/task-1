#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void)
{
    while (1)
    {
        printf("Hello! ESP32 is working successfully!\n");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}