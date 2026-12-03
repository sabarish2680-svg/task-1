#include <stdlib.h>
#include "ultrasonic.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define TIMEOUT_US 30000
#define SOUND_SPEED 0.0343f
#define SAMPLE_COUNT 5

static gpio_num_t trig_gpio;
static gpio_num_t echo_gpio;

static int compare_float(const void *a, const void *b)
{
    float x = *(const float *)a;
    float y = *(const float *)b;
    return (x > y) - (x < y);
}

esp_err_t ultrasonic_init(gpio_num_t trig_pin, gpio_num_t echo_pin)
{
    if (trig_pin < 0 || trig_pin >= GPIO_NUM_MAX ||
        echo_pin < 0 || echo_pin >= GPIO_NUM_MAX ||
        trig_pin == echo_pin) {
        return ESP_ERR_INVALID_ARG;
    }

    trig_gpio = trig_pin;
    echo_gpio = echo_pin;

    gpio_config_t trig_config = {
        .pin_bit_mask = (1ULL << trig_gpio),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config_t echo_config = {
        .pin_bit_mask = (1ULL << echo_gpio),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    esp_err_t err = gpio_config(&trig_config);
    if (err != ESP_OK) return err;

    err = gpio_config(&echo_config);
    if (err != ESP_OK) return err;

    return gpio_set_level(trig_gpio, 0);
}

static esp_err_t measure_once(float *distance_cm)
{
    gpio_set_level(trig_gpio, 0);
    esp_rom_delay_us(2);

    gpio_set_level(trig_gpio, 1);
    esp_rom_delay_us(10);
    gpio_set_level(trig_gpio, 0);

    int64_t wait_start = esp_timer_get_time();

    while (gpio_get_level(echo_gpio) == 0) {
        if (esp_timer_get_time() - wait_start > TIMEOUT_US)
            return ESP_ERR_TIMEOUT;
    }

    int64_t echo_start = esp_timer_get_time();

    while (gpio_get_level(echo_gpio) == 1) {
        if (esp_timer_get_time() - echo_start > TIMEOUT_US)
            return ESP_ERR_TIMEOUT;
    }

    int64_t echo_end = esp_timer_get_time();
    float pulse_width = (float)(echo_end - echo_start);

    *distance_cm = (pulse_width * SOUND_SPEED) / 2.0f;
    return ESP_OK;
}

esp_err_t ultrasonic_read_cm(float *distance_cm)
{
    if (distance_cm == NULL) return ESP_ERR_INVALID_ARG;

    float readings[SAMPLE_COUNT];
    int valid_count = 0;

    for (int i = 0; i < SAMPLE_COUNT; i++) {
        float value;

        if (measure_once(&value) == ESP_OK) {
            readings[valid_count++] = value;
        }

        if (i < SAMPLE_COUNT - 1)
            vTaskDelay(pdMS_TO_TICKS(60));
    }

    if (valid_count == 0) return ESP_ERR_TIMEOUT;

    qsort(readings, valid_count, sizeof(float), compare_float);
    *distance_cm = readings[valid_count / 2];

    return ESP_OK;
}
