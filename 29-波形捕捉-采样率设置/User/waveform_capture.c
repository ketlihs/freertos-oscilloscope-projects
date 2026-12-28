/*
 * waveform_capture.c
 *
 *  Created on: Dec 25, 2026
 *      Author: Rain
 */


#include "main.h"
#include "dmm.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "timers.h"  //FreeRTOS软件定时器的头文件
#include <math.h>


extern TIM_HandleTypeDef htim3;
static uint16_t rawData[1024];//ADC原始数据，ADC每启动一次，采集1024个点
extern ADC_HandleTypeDef hadc1;
static float waveform[1024];
extern EventGroupHandle_t xEventGroupForLCD;
static TimerHandle_t xForceTriggerTimer;//软件定时器句柄，用于强迫触发

static void vForceTriggerTimerCallback(TimerHandle_t xTimer);//定时器回调函数

//波形捕捉器初始化
void WaveformCapture_Init(void)
{
	//启动定时器3
	HAL_TIM_Base_Start(&htim3);

	//创建定时器任务(强迫触发)
	xForceTriggerTimer=xTimerCreate("Force Trigger Timer", pdMS_TO_TICKS(100), pdTRUE, NULL, vForceTriggerTimerCallback);

	xTimerStart(xForceTriggerTimer,portMAX_DELAY);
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

		//复位软件定时器
		BaseType_t xHigherPriorityTaskWoken=pdFALSE;

		xTimerResetFromISR(xForceTriggerTimer,&xHigherPriorityTaskWoken);

		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}
}

//
//@作用：转换完成的ADC回调函数
//
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
	if(hadc->Instance==ADC1)
	{
		//从数字万用表模块的转换结果里面读取Vdda(中断内用ISR版本)
		float Vdda=DMM_GetDataFromISR().Vdda;
		//通过原始数据rawdata反推Vin
		for(int i=0;i<1024;i++)
		{
			waveform[i]=rawData[i] / 4095.0f * Vdda *2.0f -2.5f;
		}

		//转换完成后立即触发重绘
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;

		xEventGroupSetBitsFromISR(xEventGroupForLCD,WAVEFORM_PANEL_REPAINT_BIT,&xHigherPriorityTaskWoken);
		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);

		//清除旧的标志位
		__HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_3);
		HAL_NVIC_ClearPendingIRQ(EXTI3_IRQn);

		//恢复EXTI3中断
		HAL_NVIC_EnableIRQ(EXTI3_IRQn);
	}



}

//
//@作用：跨文件调用波形数据
//@返回值：数组指针
//
float *WaveformCapture_GetWaveform(void)
{
	return waveform;
}

//
//@作用：跨文件调用波形长度
//@返回值：整形长度
//
int WaveformCapture_GetWaveformLength(void)
{
	return 1024;
}

//
//@作用：强迫触发软件定时器回调
//
static void vForceTriggerTimerCallback(TimerHandle_t xTimer)
{
	//关断EXTI3中断，防止代码执行期间被打断
	HAL_NVIC_DisableIRQ(EXTI3_IRQn);

	//清除旧的中断标志
	__HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_3);
	HAL_NVIC_ClearPendingIRQ(EXTI3_IRQn);

	//使用软件方式手动产生EXTI中断
	__HAL_GPIO_EXTI_GENERATE_SWIT(GPIO_PIN_3);

	//恢复EXTI3中断
	HAL_NVIC_EnableIRQ(EXTI3_IRQn);
}

//
//@作用：设置采样率到硬件 - 改变定时器自动重装ARR的值
//@公式：ARR=内部时钟f / 采样率 / (预分配PSC+1) - 1
//@参数：要设置的采样率
//
void WaveformCapture_SetSampleRate(uint32_t SampleRate)
{
	//ADC硬件最高支持约500kHz采样率
	if(SampleRate>500000)
	{
		SampleRate=500000;
	}

	uint32_t psc=0;//假定PSC=0
	uint32_t arr=(uint32_t)roundf(72.0e6f / SampleRate / (psc + 1)) - 1;//roundf(引用math.h)用于四舍五入

	while(arr>65535) //定时器的ARR最大不能超过65535
	{
		psc++;//增大PSC再重新算一遍
		arr=(uint32_t)roundf(72.0e6f / SampleRate / (psc + 1)) - 1;
	}

	HAL_TIM_Base_Stop(&htim3);//先关定时器，防止定时器运行出错
	__HAL_TIM_SET_PRESCALER(&htim3,psc);//设置PSC的值
	__HAL_TIM_SET_AUTORELOAD(&htim3,arr);//设置ARR的值
	HAL_TIM_Base_Start(&htim3);//开启定时器
}

//
//@作用：获取当前采样率的大小
//@公式：采样率=72MHz/(PSC+1)/(ARR+1)
//
uint32_t WaveformCapture_GetSampleRate(void)
{
	uint16_t psc=htim3.Instance->PSC;
	uint16_t arr=htim3.Instance->ARR;
	return (uint32_t)roundf(72.0e6f/(psc+1)/(arr+1));
}
