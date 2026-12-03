#include "temperature_sensor.h"

#include "dht.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"

#define DHT_PIN GPIO_NUM_27

static const char *TAG = "SMART_FAN_AUTO";

bool temperature_read(float *temp_c)
{
    float humidity;
    const esp_err_t err = dht_read_float_data(
        DHT_TYPE_DHT11,
        DHT_PIN,
        &humidity,
        temp_c
    );
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "DHT11 error: %s", esp_err_to_name(err));
        return false;
    }

    ESP_LOGI(
        TAG,
        "Temp: %.1f C | Hum: %.1f %%",
        *temp_c,
        humidity
    );
    return true;
}
