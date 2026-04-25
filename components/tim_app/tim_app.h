#ifndef __TIM_APP_H__
#define __TIM_APP_H__
#include <stdint.h>

extern volatile uint8_t timer_flag;
void gptimer_init(void);
#endif // !__TIM_APP_H__