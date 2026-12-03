#include "unity.h"
#include "motion_tracker.h"

void setUp(void)
{
}

void tearDown(void)
{
}

void test_motion_during_warmup_is_ignored(void)
{
    motion_tracker_t tracker;
    motion_tracker_init(&tracker, 0);

    const motion_status_t before_ready = motion_tracker_update(&tracker, 9999999, true);
    TEST_ASSERT_FALSE(before_ready.ready);
    TEST_ASSERT_FALSE(before_ready.recent);

    const motion_status_t ready = motion_tracker_update(&tracker, 10000000, false);
    TEST_ASSERT_TRUE(ready.ready);
    TEST_ASSERT_FALSE(ready.recent);
}

void test_motion_timeout_is_measured_from_latest_high_sample(void)
{
    motion_tracker_t tracker;
    motion_tracker_init(&tracker, 0);

    TEST_ASSERT_TRUE(motion_tracker_update(&tracker, 10000000, true).recent);
    TEST_ASSERT_TRUE(motion_tracker_update(&tracker, 12000000, true).recent);
    TEST_ASSERT_TRUE(motion_tracker_update(&tracker, 27000000, false).recent);
    TEST_ASSERT_FALSE(motion_tracker_update(&tracker, 27000001, false).recent);
}
