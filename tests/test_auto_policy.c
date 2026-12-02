#include "auto_policy.h"
#include <stddef.h>
#include <stdbool.h>
#include "unity.h"

void setUp(void)
{
}
void tearDown(void)
{
}

TEST_CASE(FAN_HIGH, 34.0f, FAN_MAX)
TEST_CASE(FAN_MAX, 32.1f, FAN_MAX)
TEST_CASE(FAN_MAX, 32.0f, FAN_HIGH)
TEST_CASE(FAN_MAX, 32.0f, FAN_HIGH)
TEST_CASE(FAN_HIGH, 33.9f, FAN_HIGH)
TEST_CASE(FAN_MEDIUM, 32.0f, FAN_HIGH)
TEST_CASE(FAN_HIGH, 30.1f, FAN_HIGH)
TEST_CASE(FAN_HIGH, 30.0f, FAN_MEDIUM)
TEST_CASE(FAN_LOW, 28.0f, FAN_MEDIUM)
TEST_CASE(FAN_MEDIUM, 26.1f, FAN_MEDIUM)
TEST_CASE(FAN_MEDIUM, 26.0f, FAN_LOW)
void test_fan_next_level(const fan_level_t current, const float temp_c, const fan_level_t expected)
{
    const fan_level_t result = fan_next_level(current, temp_c);
    TEST_ASSERT_EQUAL(expected, result);
}
