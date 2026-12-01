// #include "auto.h"
// #include "fan.h"

// #include <stdint.h>
// #include <stdbool.h>

// #include "freertos/FreeRTOS.h"
// #include "freertos/task.h"

// #include "driver/gpio.h"
// #include "esp_timer.h"
// #include "esp_log.h"
// #include "esp_err.h"
// #include "dht.h"

// #define DHT_PIN GPIO_NUM_13
// #define PIR_PIN GPIO_NUM_26

// #define DHT_INTERVAL_US    (2500000LL)
// #define PIR_WARMUP_US      (60LL * 1000000LL)
// #define MOTION_TIMEOUT_US  (30LL * 1000000LL)

// // 0: Test ON/OFF only
// // 1: Enable PWM speed control after hardware verification
// #define FAN_SPEED_CONTROL_ENABLED 0

// #define MEDIUM_ENTER_C 28.0f
// #define MEDIUM_EXIT_C  26.0f

// #define HIGH_ENTER_C   32.0f
// #define HIGH_EXIT_C    30.0f

// #define MAX_ENTER_C    34.0f
// #define MAX_EXIT_C     32.0f

// static const char *TAG = "SMART_FAN_AUTO";

// // Convert temperature to fan level with hysteresis
// static fan_level_t fan_next_level(
//     fan_level_t current,
//     float temp_c)
// {
//     // Increase fan speed
//     if (temp_c >= MAX_ENTER_C) {
//         return FAN_MAX;
//     }

//     if (current != FAN_MAX && temp_c >= HIGH_ENTER_C) {
//         return FAN_HIGH;
//     }

//     // Keep MAX until reaching exit threshold
//     if (current == FAN_MAX && temp_c > MAX_EXIT_C) {
//         return FAN_MAX;
//     }

//     // Keep HIGH until reaching exit threshold
//     if (current >= FAN_HIGH && temp_c > HIGH_EXIT_C) {
//         return FAN_HIGH;
//     }

//     if (temp_c >= MEDIUM_ENTER_C) {
//         return FAN_MEDIUM;
//     }

//     // Keep MEDIUM until reaching exit threshold
//     if (current >= FAN_MEDIUM && temp_c > MEDIUM_EXIT_C) {
//         return FAN_MEDIUM;
//     }

//     return FAN_LOW;
// }

// // Initialize PIR GPIO
// static void pir_init(void)
// {
//     const gpio_config_t pir_cfg = {
//         .pin_bit_mask = (1ULL << PIR_PIN),
//         .mode = GPIO_MODE_INPUT,
//         .pull_up_en = GPIO_PULLUP_DISABLE,
//         .pull_down_en = GPIO_PULLDOWN_DISABLE,
//         .intr_type = GPIO_INTR_DISABLE,
//     };

//     ESP_ERROR_CHECK(gpio_config(&pir_cfg));
// }

// void smart_fan_auto_run(void)
// {
//     pir_init();

//     // Ensure fan is initially OFF
//     fan_pwm_apply(FAN_OFF);

//     float temperature = 0.0f;
//     float humidity = 0.0f;

//     bool sensor_valid = false;

//     fan_level_t current = FAN_OFF;
//     fan_level_t applied = FAN_OFF;

//     const int64_t start_time = esp_timer_get_time();

//     int64_t last_dht_read = start_time;
//     int64_t last_motion = -1;

//     ESP_LOGI(TAG, "Auto Mode Started");

//     while (1)
//     {
//         int64_t now = esp_timer_get_time();

//         // 1. Check PIR warm-up
//         bool pir_ready =
//             (now - start_time >= PIR_WARMUP_US);

//         // 2. Read PIR
//         int pir_raw = gpio_get_level(PIR_PIN);

//         if (pir_ready && pir_raw == 1)
//         {
//             last_motion = now;
//         }

//         // 3. Read DHT11 periodically
//         bool log_due = false;

//         if (now - last_dht_read >= DHT_INTERVAL_US)
//         {
//             last_dht_read = now;
//             log_due = true;

//             esp_err_t err = dht_read_float_data(
//                 DHT_TYPE_DHT11,
//                 DHT_PIN,
//                 &humidity,
//                 &temperature
//             );

//             sensor_valid = (err == ESP_OK);

//             if (!sensor_valid)
//             {
//                 ESP_LOGW(
//                     TAG,
//                     "DHT11 error: %s",
//                     esp_err_to_name(err)
//                 );
//             }
//         }

//         // Refresh time after sensor operation
//         now = esp_timer_get_time();

//         // 4. Check recent motion
//         bool motion_recent =
//             pir_ready &&
//             last_motion >= 0 &&
//             (now - last_motion <= MOTION_TIMEOUT_US);

//         // 5. Calculate requested fan level
//         fan_level_t next = FAN_OFF;

//         if (sensor_valid && motion_recent)
//         {
//             next = fan_next_level(current, temperature);
//         }

//         current = next;

//         // 6. Select actual output
//         fan_level_t output;

// #if FAN_SPEED_CONTROL_ENABLED
//         output = current;
// #else
//         output = (current == FAN_OFF)
//                      ? FAN_OFF
//                      : FAN_MAX;
// #endif

//         // 7. Update PWM only when output changes
//         if (output != applied)
//         {
//             fan_pwm_apply(output);
//             applied = output;

//             ESP_LOGI(
//                 TAG,
//                 "Fan output changed: %d",
//                 (int)applied
//             );
//         }

//         // 8. Log system status
//         if (log_due)
//         {
//             ESP_LOGI(
//                 TAG,
//                 "Temp: %.1f C | Hum: %.1f %% | "
//                 "Valid: %d | PIR Ready: %d | "
//                 "PIR Raw: %d | Motion: %d | "
//                 "Requested: %d | Applied: %d",
//                 temperature,
//                 humidity,
//                 sensor_valid,
//                 pir_ready,
//                 pir_raw,
//                 motion_recent,
//                 (int)current,
//                 (int)applied
//             );
//         }

//         vTaskDelay(pdMS_TO_TICKS(100));
//     }
// }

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

    int64_t last_motion = -1;
    int64_t last_log = start_time;

    ESP_LOGI(TAG, "Auto Mode Started");

    while (1) {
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
