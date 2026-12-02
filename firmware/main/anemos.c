#include "auto.h"
#include "fan.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void)
{
    fan_pwm_init();
    smart_fan_auto_run();
}

