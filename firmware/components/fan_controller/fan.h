#ifndef ANEMOS_FAN_H
#define ANEMOS_FAN_H
#include <stdint.h>

typedef enum {
    FAN_OFF = 0,
    FAN_LOW,
    FAN_MEDIUM,
    FAN_HIGH,
    FAN_MAX,
    FAN_LEVEL_COUNT,
} fan_level_t;

void fan_pwm_apply(fan_level_t level);
void fan_pwm_init(void);
#endif
