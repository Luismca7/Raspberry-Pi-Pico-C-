#include "SG90.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

#define PERIODO_US 20000  // 50 Hz

void sg90_init(sg90_t *servo, uint gpio) {
    servo->gpio = gpio;
    servo->slice = pwm_gpio_to_slice_num(gpio);
    servo->channel = pwm_gpio_to_channel(gpio);
    servo->min_us = SG90_MIN_US;
    servo->max_us = SG90_MAX_US;

    gpio_set_function(gpio, GPIO_FUNC_PWM);

    // 1 tick = 1 µs, así el nivel del canal equivale al ancho de pulso en µs
    pwm_set_clkdiv(servo->slice, clock_get_hz(clk_sys) / 1000000.0f);
    pwm_set_wrap(servo->slice, PERIODO_US - 1);
    pwm_set_chan_level(servo->slice, servo->channel, (servo->min_us + servo->max_us) / 2);
    pwm_set_enabled(servo->slice, true);
}

void sg90_set_pulse_us(sg90_t *servo, uint16_t us) {
    if (us < servo->min_us) us = servo->min_us;
    if (us > servo->max_us) us = servo->max_us;
    pwm_set_chan_level(servo->slice, servo->channel, us);
}

void sg90_set_angle(sg90_t *servo, float angle) {
    if (angle < 0.0f) angle = 0.0f;
    if (angle > 180.0f) angle = 180.0f;
    sg90_set_pulse_us(servo, servo->min_us + (servo->max_us - servo->min_us) * angle / 180.0f);
}

void sg90_off(sg90_t *servo) {
    pwm_set_chan_level(servo->slice, servo->channel, 0);
}
