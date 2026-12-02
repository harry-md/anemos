#ifndef ANEMOS_HANDLE_AUTO_H
#define ANEMOS_HANDLE_AUTO_H
#include "fan.h"
#include <stdbool.h>

fan_level_t handle_auto(fan_level_t current, bool motion_recent);
#endif
