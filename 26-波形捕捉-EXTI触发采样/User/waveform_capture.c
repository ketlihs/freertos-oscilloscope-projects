/*
 * waveform_capture.c
 *
 *  Created on: Dec 25, 2026
 *      Author: Rain
 */


#include "main.h"

extern TIM_HandleTypeDef htim3;
static uint16_t rawData[1024];//ADC原始数据，ADC每启动一次，采集1024个点
extern ADC_HandleTypeDef hadc1;

//波形捕捉器初始化
void WaveformCapture_Init(void)
{
	//启动定时器3
	HAL_TIM_Base_Start(&htim3);
}

//
//@作用：上升沿触发成功后自动调用EXTI的回调函数
//@参数：触发引脚
//
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin==GPIO_PIN_3)
	{
		//1.关掉EXTI3中断，防止重复触发
		HAL_NVIC_DisableIRQ(EXTI3_IRQn);

		//2.启动ADC采集1024个点，采集的数据会由DMA自动搬运到rawData数组中
		HAL_ADC_Start_DMA(&hadc1, (uint32_t*)rawData, 1024);
	}
}

//
//@作用：转换完成的ADC回调函数
//
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
	if(hadc->Instance==ADC1)
	{
		//清除旧的中断位
		__HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_3);
		HAL_NVIC_ClearPendingIRQ(EXTI3_IRQn);

		//恢复EXTI3中断
		HAL_NVIC_EnableIRQ(EXTI3_IRQn);
	}
}



