#ifndef ANEMOS_MOTION_TRACKER_H
#define ANEMOS_MOTION_TRACKER_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int64_t start_time;
    int64_t last_motion;
} motion_tracker_t;

typedef struct {
    bool ready;
    bool recent;
} motion_status_t;

void motion_tracker_init(motion_tracker_t *tracker, int64_t now);
motion_status_t motion_tracker_update(motion_tracker_t *tracker, int64_t now, bool pir_high);

#endif
