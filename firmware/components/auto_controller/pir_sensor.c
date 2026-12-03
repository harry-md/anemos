#include "pir_sensor.h"

#include "driver/gpio.h"
#include "esp_err.h"

#define PIR_PIN GPIO_NUM_13

void pir_init(void)
{
    const gpio_config_t config = {
        .pin_bit_mask = (1ULL << PIR_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    ESP_ERROR_CHECK(gpio_config(&config));
}

int pir_read(void)
{
    return gpio_get_level(PIR_PIN);
}
