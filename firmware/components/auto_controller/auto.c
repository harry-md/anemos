#include "auto.h"

#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_log.h"
#include "esp_err.h"
#include "dht.h"
#include "fan.h"

#define DHT_PIN GPIO_NUM_13
#define PIR_PIN GPIO_NUM_26

#define DHT_INTERVAL_US   (2500000LL)
#define PIR_WARMUP_US     (60LL * 1000000LL)
#define MOTION_TIMEOUT_US (30LL * 1000000LL)

#define MEDIUM_ENTER_C 28.0f
#define MEDIUM_EXIT_C  26.0f
#define HIGH_ENTER_C   32.0f
#define HIGH_EXIT_C    30.0f
#define MAX_ENTER_C    34.0f
#define MAX_EXIT_C     32.0f

static const char *TAG = "SMART_FAN_AUTO";

static fan_level_t fan_next_level(const fan_level_t current, const float temp_c)
{
    switch (current) {
        case FAN_OFF:
            if (temp_c >= MAX_ENTER_C) {
                return FAN_MAX;
            }
            if (temp_c >= HIGH_ENTER_C) {
                return FAN_HIGH;
            }
            if (temp_c >= MEDIUM_ENTER_C) {
                return FAN_MEDIUM;
            }
            return FAN_LOW;

        case FAN_LOW:
            return temp_c >= MEDIUM_ENTER_C ? FAN_MEDIUM : FAN_LOW;

        case FAN_MEDIUM:
            if (temp_c >= HIGH_ENTER_C) {
                return FAN_HIGH;
            }
            return temp_c <= MEDIUM_EXIT_C ? FAN_LOW : FAN_MEDIUM;

        case FAN_HIGH:
            if (temp_c >= MAX_ENTER_C) {
                return FAN_MAX;
            }
            return temp_c <= HIGH_EXIT_C ? FAN_MEDIUM : FAN_HIGH;

        case FAN_MAX:
            return temp_c <= MAX_EXIT_C ? FAN_HIGH : FAN_MAX;

        default:
            return FAN_OFF;
    }
}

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

static fan_level_t read_auto_level(fan_level_t current, bool motion_recent)
{
    float temp_c;
    float humidity;
    const esp_err_t err = dht_read_float_data(
        DHT_TYPE_DHT11,
        DHT_PIN,
        &humidity,
        &temp_c
    );

    if (err != ESP_OK) {
        ESP_LOGW(TAG, "DHT11 error: %s", esp_err_to_name(err));
        return FAN_OFF;
    }

    const fan_level_t next = motion_recent ? fan_next_level(current, temp_c) : FAN_OFF;
    ESP_LOGI(
        TAG,
        "Temp: %.1f C | Hum: %.1f %% | Motion: %d | Fan level: %d",
        temp_c,
        humidity,
        motion_recent,
        next
    );
    return next;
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
            const fan_level_t next = read_auto_level(current, motion_recent);
            if (next != current) {
                fan_pwm_apply(next);
                current = next;
            }
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
