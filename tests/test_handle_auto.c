#include "unity.h"
#include "handle_auto.h"
#include "motion_tracker.h"
#include "auto_policy.h"
#include "mock_fan.h"
#include "mock_pir_sensor.h"
#include "mock_temperature_sensor.h"

static auto_state_t state;

void setUp(void)
{
    pir_init_Expect();
    fan_pwm_apply_Expect(FAN_OFF);
    handle_auto_init(&state, 0);
}

void tearDown(void)
{
}

static void expect_temperature(float *temperature)
{
    temperature_read_ExpectAndReturn(NULL, true);
    temperature_read_IgnoreArg_temp_c();
    temperature_read_ReturnThruPtr_temp_c(temperature);
}

void test_fan_uses_cached_temperature_on_motion_and_stops_on_timeout_between_reads(void)
{
    float temperature = 29.0f;

    pir_read_ExpectAndReturn(0);
    expect_temperature(&temperature);
    TEST_ASSERT_EQUAL(FAN_OFF, handle_auto(&state, 10000000).fan_level);

    pir_read_ExpectAndReturn(1);
    fan_pwm_apply_Expect(FAN_MEDIUM);
    TEST_ASSERT_EQUAL(FAN_MEDIUM, handle_auto(&state, 10100000).fan_level);

    pir_read_ExpectAndReturn(0);
    expect_temperature(&temperature);
    TEST_ASSERT_EQUAL(FAN_MEDIUM, handle_auto(&state, 25000000).fan_level);

    pir_read_ExpectAndReturn(0);
    TEST_ASSERT_EQUAL(FAN_MEDIUM, handle_auto(&state, 25100000).fan_level);

    pir_read_ExpectAndReturn(0);
    fan_pwm_apply_Expect(FAN_OFF);
    TEST_ASSERT_EQUAL(FAN_OFF, handle_auto(&state, 25200000).fan_level);
}

void test_fan_steps_once_per_read_and_turns_off_on_failed_read(void)
{
    float cool = 25.0f;
    float hot = 35.0f;

    pir_read_ExpectAndReturn(1);
    expect_temperature(&cool);
    fan_pwm_apply_Expect(FAN_LOW);
    TEST_ASSERT_EQUAL(FAN_LOW, handle_auto(&state, 10000000).fan_level);

    pir_read_ExpectAndReturn(1);
    expect_temperature(&hot);
    fan_pwm_apply_Expect(FAN_MEDIUM);
    TEST_ASSERT_EQUAL(FAN_MEDIUM, handle_auto(&state, 12500000).fan_level);

    pir_read_ExpectAndReturn(1);
    TEST_ASSERT_EQUAL(FAN_MEDIUM, handle_auto(&state, 12600000).fan_level);

    pir_read_ExpectAndReturn(1);
    temperature_read_ExpectAndReturn(NULL, false);
    temperature_read_IgnoreArg_temp_c();
    fan_pwm_apply_Expect(FAN_OFF);
    TEST_ASSERT_EQUAL(FAN_OFF, handle_auto(&state, 15000000).fan_level);

    pir_read_ExpectAndReturn(1);
    expect_temperature(&hot);
    fan_pwm_apply_Expect(FAN_MAX);
    TEST_ASSERT_EQUAL(FAN_MAX, handle_auto(&state, 17500000).fan_level);
}
