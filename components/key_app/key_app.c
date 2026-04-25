#include "key_app.h"
#include "driver/gpio.h"

void key_init(void)
{
    gpio_config_t gpio_cfg;
    gpio_cfg.hys_ctrl_mode = GPIO_HYS_SOFT_DISABLE;
    gpio_cfg.intr_type = GPIO_INTR_DISABLE;
    gpio_cfg.mode = GPIO_MODE_INPUT;
    gpio_cfg.pin_bit_mask = 1ULL << GPIO_NUM_21;
    gpio_cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
    gpio_cfg.pull_up_en = GPIO_PULLUP_ENABLE;
    gpio_config(&gpio_cfg);
}

uint8_t key_scan(void)
{
    if(gpio_get_level(GPIO_NUM_21) == 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}