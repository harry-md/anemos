#include "auto.h"

#include <stdint.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_log.h"
#include "esp_err.h"
#include "dht.h"
#include "fan.h"
#include "handle_auto.h"

#define DHT_PIN GPIO_NUM_13
#define PIR_PIN GPIO_NUM_26

#define DHT_INTERVAL_US   (2500000LL)
#define PIR_WARMUP_US     (60LL * 1000000LL)
#define MOTION_TIMEOUT_US (30LL * 1000000LL)

static const char *TAG = "SMART_FAN_AUTO";

static void pir_init(void)
{
    const gpio_config_t pir_cfg = {
        .pin_bit_mask = (1ULL << PIR_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    ESP_ERROR_CHECK(gpio_config(&pir_cfg));
}

void smart_fan_auto_run(void)
{
    pir_init();
    const int64_t start_time = esp_timer_get_time();
    int64_t last_dht_read = start_time;
    int64_t last_motion = -1;
    fan_level_t current = FAN_OFF;

    ESP_LOGI(TAG, "Auto Mode Started");
    while (1) {
        const int64_t now = esp_timer_get_time();
        const bool pir_ready = now - start_time >= PIR_WARMUP_US;
        if (pir_ready && gpio_get_level(PIR_PIN) == 1) {
            last_motion = now;
        }

        if (now - last_dht_read >= DHT_INTERVAL_US) {
            last_dht_read = now;
            const bool motion_recent = last_motion >= 0 && now - last_motion <= MOTION_TIMEOUT_US;

            current = handle_auto(current, motion_recent);
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
