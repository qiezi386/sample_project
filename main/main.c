#include <stdio.h>
#include <stdint.h>
#include "driver/uart.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_app.h"
#include "esp_log.h"
#include "key_app.h"
#include "tim_app.h"
#include "pwm_app.h"

TaskHandle_t key_task_handle = NULL;
TaskHandle_t led_task_handle = NULL;
TaskHandle_t pwm_task_handle = NULL;
TaskHandle_t monitor_task_handle = NULL;

void key_task(void *pvParameters)
{
    uint16_t temp = 0;
    while(1)
    {
        temp = key_scan();
        if(temp == 0)
        {
            vTaskDelay(20 / portTICK_PERIOD_MS);  // 消抖延时
            if(temp == 0)  // 重新读取确认按下
            {
                ESP_LOGI("KEY", "按键按下w");
                while(temp == 0)
                {
                    vTaskDelay(1);
                };  // 等待按键松开才退出
                ESP_LOGI("KEY", "按键松开");
            }
        }
    }
}

void led_task(void *pvParameters)
{
    while(1)
    {
        gpio_set_level(GPIO_NUM_22, timer_flag);
        vTaskDelay(1);
    }
}

void pwm_task(void *pvParameters)
{
    while(1)
    {
        for(uint16_t duty = 0; duty <= 1023; duty += 10)
        {
            set_duty(duty);
            vTaskDelay(5 / portTICK_PERIOD_MS); 
        }
        for(uint16_t duty = 1023; duty >= 10; duty -= 10) 
        {
            set_duty(duty);
            vTaskDelay(5 / portTICK_PERIOD_MS);
        }  
    }
}

void monitor_task(void *pvParameters)
{
    while(1)
    {
        // 获取两个任务的剩余堆栈（历史最低剩余字节数）
        UBaseType_t key_stack_free = uxTaskGetStackHighWaterMark(key_task_handle);
        UBaseType_t led_stack_free = uxTaskGetStackHighWaterMark(led_task_handle);
        UBaseType_t pwm_stack_free = uxTaskGetStackHighWaterMark(pwm_task_handle);
        UBaseType_t monitor_stack_free = uxTaskGetStackHighWaterMark(monitor_task_handle);

        // 获取任务状态
        eTaskState key_state = eTaskGetState(key_task_handle);
        eTaskState led_state = eTaskGetState(led_task_handle);
        eTaskState pwm_state = eTaskGetState(pwm_task_handle);
        eTaskState monitor_state = eTaskGetState(monitor_task_handle);

        // 打印精确堆栈信息和状态
        ESP_LOGI("MONITOR", "Key Task - State: %d, Free Stack: %4d bytes", key_state, key_stack_free);
        ESP_LOGI("MONITOR", "LED Task - State: %d, Free Stack: %4d bytes", led_state, led_stack_free);
        ESP_LOGI("MONITOR", "PWM Task - State: %d, Free Stack: %4d bytes", pwm_state, pwm_stack_free);
        ESP_LOGI("MONITOR", "Monitor Task - State: %d, Free Stack: %4d bytes\r\n", monitor_state, monitor_stack_free);

        vTaskDelay(5000 / portTICK_PERIOD_MS);
    }
}

void app_main(void)
{
    key_init();
    led_init();
    gptimer_init();
    pwm_init();
    xTaskCreatePinnedToCore(key_task,"key_task",2048,NULL,5,&key_task_handle,tskNO_AFFINITY);
    xTaskCreatePinnedToCore(led_task,"led_task",2048,NULL,5,&led_task_handle,tskNO_AFFINITY);
    xTaskCreatePinnedToCore(pwm_task,"pwm_task",2048,NULL,5,&pwm_task_handle,tskNO_AFFINITY);
    xTaskCreatePinnedToCore(monitor_task,"monitor_task",2048,NULL,5,&monitor_task_handle,tskNO_AFFINITY);
}
