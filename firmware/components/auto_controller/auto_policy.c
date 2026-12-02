#include "auto_policy.h"

#define MEDIUM_ENTER_C 28.0f
#define MEDIUM_EXIT_C  26.0f
#define HIGH_ENTER_C   32.0f
#define HIGH_EXIT_C    30.0f
#define MAX_ENTER_C    34.0f
#define MAX_EXIT_C     32.0f

fan_level_t fan_next_level(const fan_level_t current, const float temp_c)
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
