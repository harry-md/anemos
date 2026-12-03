#include "handle_auto.h"

#include "auto_policy.h"
#include "pir_sensor.h"
#include "temperature_sensor.h"

#include "esp_log.h"

#define DHT_INTERVAL_US (2500000LL)

static const char *TAG = "SMART_FAN_AUTO";

void handle_auto_init(auto_state_t *state, int64_t now)
{
    pir_init();
    fan_pwm_apply(FAN_OFF);

    *state = (auto_state_t){
        .last_dht_read = now,
        .fan_level = FAN_OFF,
    };
    motion_tracker_init(&state->motion, now);
}

auto_status_t handle_auto(auto_state_t *state, int64_t now)
{
    // Read PIR
    const int pir_raw = pir_read();
    const motion_status_t motion = motion_tracker_update(&state->motion, now, pir_raw == 1);

    // Read DHT11 every 2.5 seconds
    const bool dht_due = now - state->last_dht_read >= DHT_INTERVAL_US;
    if (dht_due) {
        state->last_dht_read = now;
        state->temperature_valid = temperature_read(&state->temperature_c);
    }

    if (dht_due || motion.recent != state->motion_recent) {
        // Determine fan level
        const fan_level_t next = motion.recent && state->temperature_valid
                                     ? fan_next_level(state->fan_level, state->temperature_c)
                                     : FAN_OFF;

        // Update fan when state changes
        if (next != state->fan_level) {
            fan_pwm_apply(next);
            state->fan_level = next;
            ESP_LOGI(TAG, "Fan level changed to %d", next);
        }
    }

    state->motion_recent = motion.recent;
    return (auto_status_t){
        .pir_ready = motion.ready,
        .pir_raw = pir_raw,
        .motion_recent = motion.recent,
        .fan_level = state->fan_level,
    };
}
