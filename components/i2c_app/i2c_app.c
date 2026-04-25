#include "i2c_app.h"
#include "driver/i2c.h"
#include "esp_log.h"

static const char *TAG = "i2c_app";

void i2c_app_init(void)
{
    // I2C initialization code goes here
    ESP_LOGI(TAG, "I2C app initialized");
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = GPIO_NUM_21,
        .scl_io_num = GPIO_NUM_22,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = 100000
    };
    i2c_param_config(I2C_NUM_0, &conf);
    i2c_driver_install(I2C_NUM_0, conf.mode, 0, 0, 0);
}