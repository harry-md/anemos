#include "handle_auto.h"

#include "auto_policy.h"
#include "temperature_sensor.h"

fan_level_t handle_auto(fan_level_t current, bool motion_recent)
{
    float temp_c;
    const bool sensor_ok = temperature_read(&temp_c);

    fan_level_t next = FAN_OFF;
    if (sensor_ok && motion_recent) {
        next = fan_next_level(current, temp_c);
    }

    if (next != current) {
        fan_pwm_apply(next);
    }

    return next;
}
