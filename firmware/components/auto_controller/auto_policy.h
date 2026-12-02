#ifndef ANEMOS_AUTO_POLICY_H
#define ANEMOS_AUTO_POLICY_H

#include "fan.h"

fan_level_t fan_next_level(fan_level_t current, float temp_c);

#endif
