#include "auto.h"

#include "handle_auto.h"

#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LOG_INTERVAL_US (2000000LL)

static const char *TAG = "SMART_FAN_AUTO";

static void log_auto_if_due(int64_t now, int64_t *last_log, auto_status_t status)
{
    // Log every 2 seconds
    if (now - *last_log < LOG_INTERVAL_US) {
        return;
    }

    *last_log = now;
    ESP_LOGI(
        TAG,
        "PIR Ready: %d | PIR Raw: %d | Motion: %d | Fan level: %d",
        status.pir_ready,
        status.pir_raw,
        status.motion_recent,
        status.fan_level
    );
}

void smart_fan_auto_run(void)
{
    const int64_t start_time = esp_timer_get_time();
    int64_t last_log = start_time;
    auto_state_t state;
    handle_auto_init(&state, start_time);

    ESP_LOGI(TAG, "Auto Mode Started");

    while (1) {
        const int64_t now = esp_timer_get_time();
        const auto_status_t status = handle_auto(&state, now);
        log_auto_if_due(now, &last_log, status);
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
