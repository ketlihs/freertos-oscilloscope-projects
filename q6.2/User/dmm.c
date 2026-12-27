/*
 * dmm.c
 *
 *  Created on: Nov 17, 2026
 *      Author: Rain
 */

#include "FreeRTOS.h"
#include "main.h"
#include "queue.h"
#include "dmm.h"


static QueueHandle_t xMailboxForDMM;//创建邮箱句柄
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim2;


//
//@作用：对DMM模块进行初始化
//
void DMM_Init(void)
{
	xMailboxForDMM=xQueueCreate(1,sizeof(DMMData_t));

	//对ADC进行校准
	HAL_ADCEx_Calibration_Start(&hadc1);
	//启动ADC的注入序列
	HAL_ADCEx_InjectedStart_IT(&hadc1);
	//打开定时器2
	HAL_TIM_Base_Start(&htim2);

}

//
//@作用：获取DMM模块的测量结果
//
DMMData_t DMM_GetData(void)
{
	DMMData_t data={0};
	//窥探邮箱里面的数据
	xQueuePeek(xMailboxForDMM, &data, 0);

	return data;
}

//ADC注入序列转换完成的中断回调函数
void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef* hadc)
{


	if(hadc->Instance==ADC1)
	{
		DMMData_t data;
		BaseType_t xHigherPriorityTaskWoken=pdFALSE;//初始化必须是 pdFALSE
		//计算ADC_IN9的电压
		float Vadc=HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_1)/4095.0f*3.3f;

		//把原始数据直接覆写到邮箱里面
		data.Range=0;//50V
		data.Value=Vadc;

		//在中断中，使用FromISR版本的API
		xQueueOverwriteFromISR(xMailboxForDMM,&data,&xHigherPriorityTaskWoken);
		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}

}
