#include "task1.h"
#include "uart.h"
#include "key_interrupt.h"
#include "ultra_sound.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "systick.h"
#include "led.h"
#include "beep.h"
#include "event_groups.h"
#include <string.h>
#include "temperature_humidity_sensor.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "event_groups.h"

#include "lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
#include "lv_demo_widgets.h"
#include "touch.h"
#include "task1.h"
#include "timer.h"
#include "stdio.h"
#include "my_lvgl_demo.h"


extern QueueHandle_t usart1_recvQueue;
//任务句柄
TaskHandle_t app_task_init_handle = NULL;
TaskHandle_t app_task_lvgl_handle = NULL;
TaskHandle_t usart1_recv_tackle_handle = NULL;

void tasks_create(void){
    /* 创建app_task_init任务 */
    xTaskCreate((TaskFunction_t)app_task_init,          /* 任务入口函数 */
                (const char *)"app_task_init",          /* 任务名字 */
                (uint16_t)512,                          /* 任务栈大小 */
                (void *)NULL,                           /* 任务入口函数参数 */
                (UBaseType_t)5,                         /* 任务的优先级 */
                (TaskHandle_t *)&app_task_init_handle); /* 任务控制块指针 */
}

void timer_cb(lv_timer_t * timer){
    printf("timer_cb: \r\n");
}

// 初始化任务
void app_task_init(void* pvParameters){
    usart1_init(115200);
    printf("lvgv init: \r\n");
    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();

    // ui_init();
    
    // lvgl_tick_init();

    printf("lvgl init done \r\n");
    //lvgl定时器创建
    // lv_timer_create(timer_cb, 1000, NULL);

    /* 创建app_task_lvgl任务 */
    xTaskCreate((TaskFunction_t)app_task_lvgl,          /* 任务入口函数 */
                (const char *)"app_task_lvgl",          /* 任务名字 */
                (uint16_t)512,                          /* 任务栈大小 */
                (void *)NULL,                           /* 任务入口函数参数 */
                (UBaseType_t)7,                         /* 任务的优先级 */
                (TaskHandle_t *)&app_task_lvgl_handle); /* 任务控制块指针 */

    //             /* 创建usart1_recv_tackle任务 */
    // xTaskCreate((TaskFunction_t)task_usart1_recv_tackle,          /* 任务入口函数 */
    //             (const char *)"task_usart1_recv_tackle",          /* 任务名字 */
    //             (uint16_t)512,                          /* 任务栈大小 */
    //             (void *)NULL,                           /* 任务入口函数参数 */
    //             (UBaseType_t)8,                         /* 任务的优先级 */
    //             (TaskHandle_t *)&usart1_recv_tackle_handle); /* 任务控制块指针 */
    vTaskDelete(NULL);
}

void app_task_lvgl(void* pvParameters){
    printf("app_task_lvgl start \r\n");
    my_lvgl_demo();//显示demo_widgets
    while(1){
        // printf("app_task_lvgl demo widgets \r\n");
        lv_task_handler();
        vTaskDelay(5);
    }
}





void task_usart1_recv_tackle(void *pvParameters){
    static uint8_t cmd_line[65] = {0}, index = 0;
    while(1){
        // // 等待接收信号量
        // xSemaphoreTake(usart1_recvSemaphore, portMAX_DELAY);
        // // 处理接收中断
        // volatile uint8_t recv_byte = USART_ReceiveData(USART1); // 接收字节
        // printf("%c", recv_byte);
        xQueueReceive(usart1_recvQueue, &cmd_line[index++], portMAX_DELAY);
        if( cmd_line[index - 1] == '\n' || index >= sizeof(cmd_line) - 1){
            index = 0;
            printf("%s", cmd_line);

            memset(cmd_line, '\0', sizeof(cmd_line));
        }
    }
}