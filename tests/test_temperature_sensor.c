#include "unity.h"
#include "temperature_sensor.h"
#include "mock_dht.h"

void setUp(void)
{
}
void tearDown(void)
{
}

void test_temperature_read_returns_celsius_written_by_dht11(void)
{
    float mock_humidity = 63.0f;
    float mock_temperature = 29.0f;
    float temp_c = -99.0f;

    dht_read_float_data_ExpectAndReturn(
        DHT_TYPE_DHT11,
        GPIO_NUM_27,
        NULL,
        NULL,
        ESP_OK
    );
    dht_read_float_data_IgnoreArg_humidity();
    dht_read_float_data_IgnoreArg_temperature();
    dht_read_float_data_ReturnThruPtr_humidity(&mock_humidity);
    dht_read_float_data_ReturnThruPtr_temperature(&mock_temperature);

    TEST_ASSERT_TRUE(temperature_read(&temp_c));
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 29.0f, temp_c);
}

void test_temperature_read_returns_false_on_timeout(void)
{
    float temp_c = -99.0f;

    dht_read_float_data_ExpectAndReturn(
        DHT_TYPE_DHT11,
        GPIO_NUM_27,
        NULL,
        NULL,
        ESP_ERR_TIMEOUT
    );
    dht_read_float_data_IgnoreArg_humidity();
    dht_read_float_data_IgnoreArg_temperature();

    TEST_ASSERT_FALSE(temperature_read(&temp_c));
}
