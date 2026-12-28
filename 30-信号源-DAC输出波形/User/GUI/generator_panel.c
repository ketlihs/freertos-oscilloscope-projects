/*
 * generator_panel.c
 *
 *  Created on: Nov 24, 2026
 *      Author: Rain
 */
#include "lcd.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "waveform_generator.h"

static int shape=0;//设置波形的变量，0-OFF,1-SIN,2-Triangle,3-Square
static int cursorPos=-1;//光标选择变量，<0-没有被选中，0-第一个参数，1-第二个参数
static float freq=1.0e3f;//信号的频率变量
extern EventGroupHandle_t xEventGroupForLCD;//事件组句柄

//
//@作用：绘制右下角的信号发生器的面板
//
void GeneratorPanel_Repaint(void)
{
	//1.绘制洋红色的标题背景
	lcd_set_brush(0xff7bff);
	lcd_set_cursor(260, 184);
	lcd_fill_rect(60, 15);

	//2.绘制标题文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(262, 197);
	lcd_print_string("Generato");

	//3.绘制灰色面板背景
	lcd_set_brush(0xcccccc);
	lcd_set_cursor(260, 199);
	lcd_fill_rect(60, 35);

	//4.绘制光标和第一个参数
	if(cursorPos==0)
	{
		lcd_set_brush(0x00ffff);
		lcd_set_cursor(262, 202);
		lcd_fill_rect(58, 10);
	}
	else
	{
		lcd_set_brush(0xcccccc);
	}

	lcd_set_cursor(262, 212);
	lcd_set_pen(0x000000);
	if(shape==0)
	{
		lcd_print_string("OFF");
	}
	else if(shape==1)
	{
		lcd_print_string("Sin");
	}
	else if(shape==2)
	{
		lcd_print_string("Triangle");
	}
	else
	{
		lcd_print_string("Square");
	}

	//5.绘制光标和第二个参数
	if(cursorPos==1)
	{
		lcd_set_brush(0x00ffff);
		lcd_set_cursor(262, 212);
		lcd_fill_rect(58, 10);
	}
	else
	{
		lcd_set_brush(0xcccccc);
	}

	lcd_set_cursor(263, 222);
	lcd_set_pen(0x000000);
	lcd_print_float_si(freq, 6, "Hz");
}

//
//@作用：用于执行光标的选中
//
void GeneratorPanel_Select(void)
{
	if(cursorPos<0)//如果没有被选中
	{
		cursorPos=0;//执行选中操作后，光标移动到第一个参数
	}
	else//如果已经选中
	{
		cursorPos=(cursorPos+1)%2;//在两个参数之间切换
	}

	//信号发生器面板发生了变换，向事件组写标志位触发重绘
	xEventGroupSetBits(xEventGroupForLCD, GEN_PANEL_REPAINT_BIT);
}

//
//@作用：用于光标的取消选中
//
void GeneratorPanel_Deselect(void)
{
	if(cursorPos<0)
	{
		return;//如果本来就没选中，什么都不做

	}
	cursorPos=-1;//否则(已经选中)把cursorPos设置为负数

	//信号发生器面板发生了变换，向事件组写标志位触发重绘
	xEventGroupSetBits(xEventGroupForLCD, GEN_PANEL_REPAINT_BIT);
}

//
//@作用：调整选中参数的数值
//@参数：Direction -方向，KEY_UP=+1，KEY_DOWN=-1;
//
void GeneratorPanel_Adjust(int Direction)
{
	if(cursorPos<0)
	{
		return;//如果本来就没选中，什么都不做
	}
	if(cursorPos==0)//选中参数1，调整波形的形状
	{
		shape=(shape-Direction+4)%4;

		WaveformGenerator_Reload(shape, freq);//重新加载波形
	}
	else if(cursorPos==1)//选中参数2，调整波形的频率
	{
		const float freqList[]={50,100,200,500,1000,2000,5000,10000};

		size_t len=sizeof(freqList)/sizeof(float);

		int i;

		for(i=0;i<len;i++)
		{
			if(freqList[i]==freq)
			{
				break;
			}
		}

		i=(i+Direction+len)%len;

		freq=freqList[i];

		WaveformGenerator_Reload(shape, freq);//重新加载波形

	}


	//信号发生器面板发生了变换，向事件组写标志位触发重绘
	xEventGroupSetBits(xEventGroupForLCD, GEN_PANEL_REPAINT_BIT);
}



