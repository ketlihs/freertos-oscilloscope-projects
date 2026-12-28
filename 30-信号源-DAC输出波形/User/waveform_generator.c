/*
 * waveform_generator.c
 *
 *  Created on: Dec 27, 2026
 *      Author: Rain
 */

#include "main.h"
#include <math.h>
#include "dmm.h"

#define PI 3.1415926535897932384626433832795

static uint16_t waveform[1000];
extern TIM_HandleTypeDef htim5;
extern DAC_HandleTypeDef hdac;

static void SetDACSampleRate(uint32_t SampleRate);
static void PrepareWaveformData(int Shape,uint32_t NumberOfPoints);

//
//@作用：不同频率和不同波情况下，波形的重载
//@参数：Shape - 波形形状  Frequency - 波形频率
//
void WaveformGenerator_Reload(int Shape,float Frequency)
{
	HAL_DAC_Stop_DMA(&hdac, DAC_CHANNEL_1);//先关闭DAC

	//#1.计算采样率和单周期的采样点数
	//声明两个变量，一个代表采样率，一个代表单周期采样点数
	uint32_t sampleRate,numOfPoints=1000;

	//按照第一种情形(波形频率低频)计算采样率大小
	sampleRate=Frequency*1000;

	//如果采样率大于500kHz,再调整单周期的波形点数
	if(sampleRate>500e3)
	{
		sampleRate=500e3;

		numOfPoints=sampleRate/Frequency;
	}

	//#2.设置采样率到硬件
	SetDACSampleRate(sampleRate);

	//#3.重新填充waveform数组
	PrepareWaveformData(Shape, numOfPoints);

	HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t)waveform, numOfPoints, DAC_ALIGN_12B_R);
}


//
//@作用：设置采样率到硬件 - 改变定时器自动重装ARR的值
//@公式：ARR=内部时钟f / 采样率 / (预分配PSC+1) - 1
//@参数：要设置的采样率
//
static void SetDACSampleRate(uint32_t SampleRate)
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

	HAL_TIM_Base_Stop(&htim5);//先关定时器，防止定时器运行出错
	__HAL_TIM_SET_PRESCALER(&htim5,psc);//设置PSC的值
	__HAL_TIM_SET_AUTORELOAD(&htim5,arr);//设置ARR的值
	HAL_TIM_Base_Start(&htim5);//开启定时器
}

//
//@作用：准备waveform数组里的波形数据
//@参数：Shape - 波形形状  NumberOfPoints - 点数(高频下小于1000点)
//
static void PrepareWaveformData(int Shape,uint32_t NumberOfPoints)
{



	float Vdda=DMM_GetData().Vdda;
	if(Shape==0) //OFF
	{
		//OFF挡，输出电压0V
		for(int i=0;i<NumberOfPoints;i++)
		{
			waveform[i]=(0.0f / 2.0f + 1.0f) / Vdda * 4095.0f;
		}

	}
	else if(Shape==1) //Sin
	{
		for(int i=0;i<NumberOfPoints;i++)
		{
			waveform[i]=(1.0f * sinf(2*PI*i/NumberOfPoints) / 2.0f +1.0f) / Vdda * 4095.0f;
		}
	}
	else if(Shape==2) //Triangle
	{
		for(int i=0;i<NumberOfPoints;i++)
		{
			waveform[i]=(((float)i / NumberOfPoints - 0.5f) * 2.0f / 2.0f+1.0f) / Vdda * 4095.0f;
		}
	}
	else //Square
	{
		for(int i=0;i<NumberOfPoints;i++)
		{
			if(i<NumberOfPoints/2) //前半周期，输出2V电压
			{
				waveform[i]=(1.0f / 2.0f + 1.0f)/ Vdda * 4095.0f;
			}
			else //后半周期，输出-2V电压
			{
				waveform[i]=(-1.0f / 2.0f + 1.0f)/ Vdda * 4095.0f;
			}
		}
	}
}
