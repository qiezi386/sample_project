#include "led_app.h"
#include "driver/gpio.h"

void led_init(void)  //把GPIO22设置为输出模式
{
    gpio_config_t gpio_cfg;
    gpio_cfg.hys_ctrl_mode = GPIO_HYS_SOFT_DISABLE;
    gpio_cfg.intr_type = GPIO_INTR_DISABLE;
    gpio_cfg.mode = GPIO_MODE_OUTPUT;
    gpio_cfg.pin_bit_mask = 1ULL << GPIO_NUM_22;
    gpio_cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
    gpio_cfg.pull_up_en = GPIO_PULLUP_DISABLE;
    gpio_config(&gpio_cfg);
}