#include "fan.h"

#include "esp_err.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/ledc.h"

#include <stdint.h>

#define LED                GPIO_NUM_18
#define FAN_PWM_SPEED_MODE LEDC_LOW_SPEED_MODE
#define FAN_PWM_CHANNEL    LEDC_CHANNEL_0

enum {
    PWM_RESOLUTION_BITS = 8,
    PWM_PERIOD_TICKS = 1u << PWM_RESOLUTION_BITS,
};

static const uint32_t fan_values[FAN_LEVEL_COUNT] = {
    [FAN_OFF] = 0,
    [FAN_LOW] = 25u * PWM_PERIOD_TICKS / 100u,
    [FAN_MEDIUM] = 50u * PWM_PERIOD_TICKS / 100u,
    [FAN_HIGH] = 75u * PWM_PERIOD_TICKS / 100u,
    [FAN_MAX] = PWM_PERIOD_TICKS,
};

static uint32_t fan_level_to_duty(const fan_level_t level)
{
    if (level >= FAN_LEVEL_COUNT) {
        return 0;
    }
    return fan_values[level];  
}

void fan_pwm_apply(const fan_level_t level)
{
    const uint32_t duty = fan_level_to_duty(level);

    ESP_ERROR_CHECK(ledc_set_duty(FAN_PWM_SPEED_MODE, FAN_PWM_CHANNEL, duty));
    ESP_ERROR_CHECK(ledc_update_duty(FAN_PWM_SPEED_MODE, FAN_PWM_CHANNEL));
}

void fan_pwm_init(void)
{
    const ledc_timer_config_t timer = {
        .speed_mode = FAN_PWM_SPEED_MODE,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = 1000,
        .duty_resolution = LEDC_TIMER_8_BIT,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    const ledc_channel_config_t channel = {
        .speed_mode = timer.speed_mode,
        .channel = FAN_PWM_CHANNEL,
        .timer_sel = timer.timer_num,
        .gpio_num = LED,
        .hpoint = 0,
        .duty = fan_level_to_duty(FAN_OFF),
    };

    ESP_ERROR_CHECK(ledc_timer_config(&timer));
    ESP_ERROR_CHECK(ledc_channel_config(&channel));
}

