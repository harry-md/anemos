#include "motion_tracker.h"

#define PIR_WARMUP_US     (10000000LL)
#define MOTION_TIMEOUT_US (15000000LL)

void motion_tracker_init(motion_tracker_t *tracker, int64_t now)
{
    tracker->start_time = now;
    tracker->last_motion = -1;
}

motion_status_t motion_tracker_update(motion_tracker_t *tracker, int64_t now, bool pir_high)
{
    // Check PIR warm-up
    const bool ready = now - tracker->start_time >= PIR_WARMUP_US;
    // Update last motion time
    if (ready && pir_high) {
        tracker->last_motion = now;
    }

    // Check recent motion
    return (motion_status_t){
        .ready = ready,
        .recent = ready && tracker->last_motion >= 0 && now - tracker->last_motion <= MOTION_TIMEOUT_US,
    };
}
