#ifndef ANEMOS_HANDLE_AUTO_H
#define ANEMOS_HANDLE_AUTO_H

#include "fan.h"
#include "motion_tracker.h"

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    motion_tracker_t motion;
    int64_t last_dht_read;
    float temperature_c;
    fan_level_t fan_level;
    bool temperature_valid;
    bool motion_recent;
} auto_state_t;

typedef struct {
    bool pir_ready;
    int pir_raw;
    bool motion_recent;
    fan_level_t fan_level;
} auto_status_t;

void handle_auto_init(auto_state_t *state, int64_t now);
auto_status_t handle_auto(auto_state_t *state, int64_t now);

#endif
