#include "temperature_sensor.h"
#include "auto.h"
#include "fan.h"

#include <stdint.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_log.h"
#include "esp_err.h"

#define PIR_PIN GPIO_NUM_13

#define DHT_INTERVAL_US   (2500000LL)
#define PIR_WARMUP_US     (10LL * 1000000LL)
#define MOTION_TIMEOUT_US (15LL * 1000000LL)
#define LOG_INTERVAL_US   (2000000LL)

static const char *TAG = "SMART_FAN_AUTO";

static void pir_init(void)
{
    const gpio_config_t pir_cfg = {
        .pin_bit_mask = (1ULL << PIR_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    ESP_ERROR_CHECK(gpio_config(&pir_cfg));
}

void smart_fan_auto_run(void)
{
    pir_init();

    fan_pwm_apply(FAN_OFF);

    fan_level_t current = FAN_OFF;

    const int64_t start_time = esp_timer_get_time();

    int64_t last_dht = start_time;
    float temp_c = 0.0f;

    int64_t last_motion = -1;
    int64_t last_log = start_time;

    ESP_LOGI(TAG, "Auto Mode Started");

    while (1) {
        // Read DHT11 every 2.5 seconds

        const int64_t now = esp_timer_get_time();

        // 1. Check PIR warm-up
        const bool pir_ready = now - start_time >= PIR_WARMUP_US;

        // 2. Read PIR
        const int pir_raw = gpio_get_level(PIR_PIN);

        // 3. Update last motion time
        if (pir_ready && pir_raw == 1) {
            last_motion = now;
        }

        // 4. Check recent motion
        const bool motion_recent = pir_ready && last_motion >= 0 && (now - last_motion <= MOTION_TIMEOUT_US);

        // 5. Determine fan level
        const fan_level_t next = motion_recent ? FAN_MAX : FAN_OFF;

        // 6. Update fan when state changes
        if (next != current) {
            fan_pwm_apply(next);
            current = next;

            ESP_LOGI(TAG, "Fan: %s", current == FAN_OFF ? "OFF" : "ON");
        }

        if (now - last_dht >= DHT_INTERVAL_US) {
            last_dht = now;
            temperature_read(&temp_c);
        }

        // 7. Log every 2 seconds
        if (now - last_log >= LOG_INTERVAL_US) {
            last_log = now;

            ESP_LOGI(
                TAG,
                "PIR Ready: %d | PIR Raw: %d | "
                "Motion: %d | Fan: %s",
                pir_ready,
                pir_raw,
                motion_recent,
                current == FAN_OFF ? "OFF" : "ON"
            );
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
