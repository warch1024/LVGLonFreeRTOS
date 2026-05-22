#include"stm32f4xx.h"
#include"key_interrupt.h"
#include"led.h"
#include"tools.h"
#include"mq_2.h"
#include "systick.h"
#include "timer.h"
#include "beep.h"
#include "pwm.h"
#include "motor.h"
#include "uart.h"
#include "retarget.h"
#include "CO2_sensor.h"
#include "DX_BT24.h"
#include "DFA_event_queue.h"
#include "esp8266.h"
#include "USART_config.h"
#include "esp8266_mqtt.h"
#include "RS485.h"
#include "ultra_sound.h"
#include "radar.h"
#include "temperature_humidity_sensor.h"
#include "IWDG.h"
#include "RTC.h"
#include "Flash.h"
#include "eeprom.h"
#include "oled_iic.h"
#include "spi_flash.h"
#include "SPI.h"
#include "RC522.h"
#include "rc522_app.h"
#include "SPI_LCD.h"
// #include "lcd_demo.h"
#include "lcd.h"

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

//free rtos 任务调度器钩子函数，用于更新lvgl时间戳
void vApplicationTickHook(void){
    lv_tick_inc(1);
}

void init(void){
    /* 设置系统中断优先级分组4 */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);

    /* 系统定时器中断频率为configTICK_RATE_HZ */
    SysTick_Config(SystemCoreClock / configTICK_RATE_HZ);//设置值每秒中断1000次



}


int main(){
    init();
    /* 创建任务并开启任务调度 */
    tasks_create();
    vTaskStartScheduler();
    while(1){
    }
    return 0;
}


