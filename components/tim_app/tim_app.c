#include "tim_app.h"
#include "driver/gptimer.h"
#include "esp_attr.h"

gptimer_handle_t timer_handle;

volatile uint8_t timer_flag = 0;

bool IRAM_ATTR TimerCallBack(gptimer_handle_t timer, const gptimer_alarm_event_data_t *edata, void *user_ctx)
{
    timer_flag ^= 1; // 设置标志位
    return false; // 返回是否需要进行任务切换
}

void gptimer_init(void)
{
    gptimer_config_t timer_config = {
    .clk_src = GPTIMER_CLK_SRC_DEFAULT,
    .direction = GPTIMER_COUNT_UP,
    .flags.allow_pd = 0,
    .flags.intr_shared = 0,
    .intr_priority = 0,
    .resolution_hz = 1000000, // 1us resolution
    };
    gptimer_new_timer(&timer_config, &timer_handle);

    gptimer_alarm_config_t alarm_config = {
        .alarm_count = 1000000, // 1 second
        .reload_count = 0, // auto reload for periodic alarm
        .flags.auto_reload_on_alarm = 1,
    };
    gptimer_set_alarm_action(timer_handle, &alarm_config);

    gptimer_event_callbacks_t cbs = {
        .on_alarm = TimerCallBack,
    };
    gptimer_register_event_callbacks(timer_handle, &cbs, NULL);
    gptimer_enable(timer_handle);
    gptimer_start(timer_handle);   
}