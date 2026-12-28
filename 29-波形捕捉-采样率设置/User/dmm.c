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
#include "event_groups.h"
#include "lcd_task.h"


static QueueHandle_t xMailboxForDMM;//创建邮箱句柄
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim2;
extern EventGroupHandle_t xEventGroupForLCD;//事件组句柄

static uint8_t DMM_GetRange();
static float DMM_GetValue(uint16_t Range,float Vadc);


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

//
//@作用：获取DMM模块的测量结果(中断内使用的ISR版本)
//
DMMData_t DMM_GetDataFromISR(void)
{
	DMMData_t data={0};
	//窥探邮箱里面的数据
	xQueuePeekFromISR(xMailboxForDMM, &data);

	return data;
}
//ADC注入序列转换完成的中断回调函数
void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef* hadc)
{


	if(hadc->Instance==ADC1)
	{
		DMMData_t data;
		BaseType_t xHigherPriorityTaskWoken=pdFALSE;//初始化必须是 pdFALSE
		//内部adc供电
		//VDDA = VREFINT × 4095 / 码值：F1 没有出厂校准寄存器，按手册典型值 1.20V 反推
		uint16_t rawVrefint=HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_2);//VREFINT 通道原始码值
		if(rawVrefint==0) rawVrefint=1;//除零保护，读数异常时给 1
		float Vdda=1.20f*4095.0f/rawVrefint;

		//计算ADC_IN9的电压
		float Vdmm=HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_1)/4095.0f*Vdda;

		//计算稳压电源的adc测试值
		float Vpwr=HAL_ADCEx_InjectedGetValue(hadc,ADC_INJECTED_RANK_3)/4095.0f*Vdda*13.0f;

		//计算触发电压
		float Trigger=HAL_ADCEx_InjectedGetValue(hadc,ADC_INJECTED_RANK_4)/4095.0f*Vdda*2.0f-2.5f;

		//把原始数据直接覆写到邮箱里面
		data.Range=DMM_GetRange();//把挡位获取的返回值放到邮箱
		data.Value=DMM_GetValue(data.Range,Vdmm);
		data.Vdda=Vdda;
		data.Vpwr=Vpwr;
		data.Trigger=Trigger;

		//在中断中，使用FromISR版本的API
		xQueueOverwriteFromISR(xMailboxForDMM,&data,&xHigherPriorityTaskWoken);

		//结构体内容发生变化，向事件组写入比特位，触发重绘
		xEventGroupSetBitsFromISR(xEventGroupForLCD,DMM_LABEL_REPAINT_BIT|PWR_LABEL_REPAINT_BIT|WAVEFORM_PANEL_REPAINT_BIT,&xHigherPriorityTaskWoken);
		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}

}

//
//@作用：获取数字万用表的挡位信息
//@返回值：0-50V电压档，1-10V电压档，2-2V电压档，3-1k电阻档，4-10k电阻档，5-100k电阻档，6-1M电阻档
//
static uint8_t DMM_GetRange()
{
	if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12)==GPIO_PIN_SET)
	{
		return 0;//50V
	}
	else if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13)==GPIO_PIN_SET)
	{
		return 1;//10V
	}
	else if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14)==GPIO_PIN_SET)
	{
		return 2;//2V
	}
	else if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7)==GPIO_PIN_SET)
	{
		return 6;//1MR
	}
	else if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6)==GPIO_PIN_SET)
	{
		return 5;//100kR
	}
	else if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15)==GPIO_PIN_SET)
	{
		return 4;//10kR
	}
	else
	{
		return 3;//1kRb
	}

}

//
//@作用：通过单片机ADC检测到的值反推外部测试的电压/电阻
//@参数：Range：电压/电阻挡位
//@参数：Vadc：单片机ADC检测到的值
//@返回值：float类型的外部电压/电阻值
//
static float DMM_GetValue(uint16_t Range,float Vadc)
{
	if(Range<=2)//电压档
	{
		const float R1[]={960.0e3f, 800.0e3f, 0.0f};
		const float R2[]={40.0e3f, 200.0e3f, 1.0e6f};

		float Vin=(2.0f *Vadc -2.0f)*(R1[Range] + R2[Range]) / R2[Range];

		return Vin;
	}
	else
	{
		const float R3[]={200.0f,2.0e3f,20.0e3f,200.0e3f};

		float R4=(2.0f *Vadc - 2.0f) / (4.5f - 2.0f*Vadc) *R3[Range-3];

		float Rin=R4 * 1.0e6f / (1.0e6f - R4);

		return Rin;
	}


}
