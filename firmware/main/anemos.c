#include "auto.h"
#include "fan.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// void app_main(void)
// {
//     fan_pwm_init();
//     while (1) {
//         fan_pwm_apply(FAN_MAX);
//         vTaskDelay(pdMS_TO_TICKS(5000));

//         fan_pwm_apply(FAN_OFF);
//         vTaskDelay(pdMS_TO_TICKS(5000));
//     }

// }


void app_main(void)
{
    fan_pwm_init();
    smart_fan_auto_run();
}