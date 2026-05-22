#ifndef __TASK1_H__
#define __TASK1_H__
#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "key_interrupt.h"

void app_task_init(void *pvParameters);
void app_task_lvgl(void *pvParameters);
void tasks_create(void);
void task_usart1_recv_tackle(void *pvParameters);



#endif


