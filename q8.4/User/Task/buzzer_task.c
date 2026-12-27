/*
 * buzzer_task.c
 *
 *  Created on: Nov 14, 2026
 *      Author: Rain
 */


#include "FreeRTOS.h"
#include "semphr.h"
#include "main.h"

static SemaphoreHandle_t xBuzzerSemphr;
//
//@作用 创建蜂鸣器使用的二进制信号量
//@参数 无
//
void Buzzer_Init(void)
{
	xBuzzerSemphr=xSemaphoreCreateBinary();//为蜂鸣器二进制信号量句柄创建信号量
}


//
//@作用 等待信号量，收到后让蜂鸣器鸣叫 100ms
//@参数 pvParameters：任务参数（未使用）
//
void vBuzzerTask(void *pvParameters)
{
	for(;;)
	{
		//接收二进制信号量
		xSemaphoreTake(xBuzzerSemphr,portMAX_DELAY);

		HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_SET);
		vTaskDelay(pdMS_TO_TICKS(100));
		HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET);

	}
}
//
//@作用 释放信号量，请求蜂鸣器鸣叫一次
//@参数 无
//
void Buzzer_Beep()
{
	xSemaphoreGive(xBuzzerSemphr);//发送二进制信号量
}
