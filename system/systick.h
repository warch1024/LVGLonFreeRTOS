#ifndef __SYSTICK_H__
#define __SYSTICK_H__
#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"

void systick_init(void);



static inline void delay_us(uint32_t nus)
{
    uint32_t ticks;
    uint32_t told, tnow, tcnt = 0;
    uint32_t reload = SysTick->LOAD;           // 系统定时器的重载值
    ticks = nus * (SystemCoreClock / 1000000); // 需要的节拍数
    told = SysTick->VAL;                       // 刚进入时的计数器值

    /* 挂起调度器[可选,会导致高优先级任务无法抢占当前任务，但能够提高当前任务时间的精确性] */
    vTaskSuspendAll();

    while (1)
    {
        tnow = SysTick->VAL;

        if (tnow != told)
        {
            /* SYSTICK是一个递减的计数器 */
            if (tnow < told)
                tcnt += told - tnow;
            else
                tcnt += reload - tnow + told;

            told = tnow;

            /* 时间超过/等于要延迟的时间,则退出。*/
            if (tcnt >= ticks)
                break;
        }
    }

    /* 恢复调度器[可选] */
    xTaskResumeAll();
}

static inline void delay_ms(uint32_t nms)
{
    vTaskDelay(nms);
}
// 支持 0.1μs 精度（假设 21MHz）
static inline void delay_100ns(uint32_t ns_100) {
    uint32_t ticks;
    uint32_t told, tnow, tcnt = 0;
    uint32_t reload = SysTick->LOAD;           // 系统定时器的重载值
    ticks = ns_100 * (SystemCoreClock / 10000); // 需要的节拍数
    told = SysTick->VAL;                       // 刚进入时的计数器值

    /* 挂起调度器[可选,会导致高优先级任务无法抢占当前任务，但能够提高当前任务时间的精确性] */
    vTaskSuspendAll();

    while (1)
    {
        tnow = SysTick->VAL;

        if (tnow != told)
        {
            /* SYSTICK是一个递减的计数器 */
            if (tnow < told)
                tcnt += told - tnow;
            else
                tcnt += reload - tnow + told;

            told = tnow;

            /* 时间超过/等于要延迟的时间,则退出。*/
            if (tcnt >= ticks)
                break;
        }
    }

    /* 恢复调度器[可选] */
    xTaskResumeAll();
}
// 使用：delay_100ns(2) → 约 0.2μs
#endif


