
#include "auto.h"

#include <stdbool.h>
#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_log.h"
#include "esp_err.h"
#include "dht.h"

#define DHT_PIN GPIO_NUM_13
#define PIR_PIN GPIO_NUM_26
#define LED_PIN GPIO_NUM_23

#define DHT_INTERVAL_US (2500000LL)
#define PIR_WARMUP_US (60LL * 1000000LL)
#define MOTION_TIMEOUT_US (30LL * 1000000LL)

static const char *TAG = "SMART_FAN_AUTO";

void smart_fan_auto_run(void)
{
    // 1. Configure PIR as input
    gpio_config_t pir_cfg = {
        .pin_bit_mask = (1ULL << PIR_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    ESP_ERROR_CHECK(gpio_config(&pir_cfg));

    // 2. Configure LED as output
    ESP_ERROR_CHECK(gpio_reset_pin(LED_PIN));

    ESP_ERROR_CHECK(
        gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT)
    );

    ESP_ERROR_CHECK(gpio_set_level(LED_PIN, 0));

    // 3. System state
    float temperature = 0.0f;
    float humidity = 0.0f;

    bool sensor_valid = false;
    bool motion_recent = false;
    bool led_state = false;

    int64_t start_time = esp_timer_get_time();
    int64_t last_dht_read = start_time;
    int64_t last_motion = -1;

    ESP_LOGI(TAG, "Auto Mode Started");

    while (1)
    {
        int64_t now = esp_timer_get_time();

        // 4. Wait for PIR warm-up
        bool pir_ready =
            (now - start_time >= PIR_WARMUP_US);

        // 5. Read PIR
        if (pir_ready)
        {
            if (gpio_get_level(PIR_PIN) == 1)
            {
                last_motion = now;
            }
        }

        // 6. Read DHT11 every 2.5 seconds
        if (now - last_dht_read >= DHT_INTERVAL_US)
        {
            last_dht_read = now;

            float new_temp = 0.0f;
            float new_hum = 0.0f;

            esp_err_t err = dht_read_float_data(
                DHT_TYPE_DHT11,
                DHT_PIN,
                &new_hum,
                &new_temp
            );

            if (err == ESP_OK)
            {
                temperature = new_temp;
                humidity = new_hum;
                sensor_valid = true;
            }
            else
            {
                sensor_valid = false;

                ESP_LOGW(
                    TAG,
                    "DHT11 error: %s",
                    esp_err_to_name(err)
                );
            }

            // 7. Check recent movement
            motion_recent =
                pir_ready &&
                last_motion >= 0 &&
                (now - last_motion <= MOTION_TIMEOUT_US);

            // 8. Calculate LED command
            led_state = sensor_valid && motion_recent;

            ESP_ERROR_CHECK(
                gpio_set_level(LED_PIN, led_state)
            );

            // 9. Log
            ESP_LOGI(
                TAG,
                "Temp: %.1f C | Hum: %.1f %% | "
                "PIR Ready: %d | Sensor Valid: %d | "
                "Motion: %d | LED: %d",
                temperature,
                humidity,
                pir_ready,
                sensor_valid,
                motion_recent,
                led_state
            );
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
