/*
 * scale_panel.c
 *
 *  Created on: Nov 29, 2026
 *      Author: Rain
 */

#include "lcd.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "waveform_capture.h"

static int cursorPos=-1;// <0-光标没有选中，=0-选中了参数1
extern EventGroupHandle_t xEventGroupForLCD;//事件组句柄
//x轴缩放列表
static const float xScaleList[]={10.0e-6f,20.0e-6f,50.0e-6f,100.0e-6f,200.0e-6f,500.0e-6f,1.0e-3f,2.0e-3f,5.0e-3f,10.0e-3f,20.0e-3f,50.0e-3f,100.0e-3f,200.0e-3f,500.0e-3f};
//列表的长度
static const int xScaleListLen=sizeof(xScaleList)/sizeof(float);
//当前挡位在列表中的位置
static int xScaleIndex=5;

//y轴缩放列表
static const float yScaleList[]={1.0e-3f,2.0e-3f,5.0e-3f,10.0e-3f,20.0e-3f,50.0e-3f,100.0e-3f,200.0e-3f,500.0e-3f,1.0f};
//列表的长度
static const int yScaleListLen=sizeof(yScaleList)/sizeof(float);
//当前挡位在列表中的位置
static int yScaleIndex=8;

//
//@作用：用于缩放面板的绘制
//
void ScalePanel_Repaint(void)
{
	//#1.绘制标题背景
	lcd_set_brush(0xff7bff);
	lcd_set_cursor(260, 67);
	lcd_fill_rect(60, 35);

	//#2.绘制标题文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(275, 80);
	lcd_print_string("Scale");

	//#3.绘制面板背景
	lcd_set_brush(0xcccccc);
	lcd_set_cursor(260, 82);
	lcd_fill_rect(60, 35);

	//#4.绘制参数1-横向缩放比x
	//先绘制光标
	if(cursorPos==0)
	{
		lcd_set_brush(0x00ffff);
		lcd_set_cursor(274, 89);
		lcd_fill_rect(9, 11);
	}
	//参数文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(275, 98);
	lcd_print_string("x");

	//#5.绘制参数2-纵向缩放比y
	if(cursorPos==1)
	{
		lcd_set_brush(0x00ffff);
		lcd_set_cursor(294, 89);
		lcd_fill_rect(9, 11);
	}
	//参数文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(295, 98);
	lcd_print_string("y");

}

//
//@作用：用于运行面板光标选择
//
void ScalePanel_Select(void)
{
	if(cursorPos<0)
	{
		cursorPos=0;//如果之前未选中，光标指向第一个参数
	}
	else
	{
		cursorPos=(cursorPos+1)%2;//否则在两个参数之间切换

	}

	//触发重绘
	xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_REPAINT_BIT);
}

//
//@作用：用于运行面板光标取消选择
//
void ScalePanel_Deselect(void)
{
	//如果面板什么都没有选中，什么都不做
	if(cursorPos<0)
	{
		return;
	}

	//否则把cursorPos设置为负数
	cursorPos=-1;

	//触发重绘
	xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_REPAINT_BIT);
}

//
//@作用：用于调整缩放比例大小
//@参数：Direction- key_Up +1 ,key_Down -1
//
void ScalePanel_Adjust(int Direction)
{
	if(cursorPos<0)
	{
		return;
	}

	//如果第一个参数被选中,调整第一个参数，x轴
	if(cursorPos==0)
	{
		//切换x轴缩放比
		xScaleIndex=xScaleIndex+Direction;

		//限制缩放比索引范围,0<=xScaleIndex<列表最大长度
		if(xScaleIndex<0)
		{
			xScaleIndex=0;
		}
		if(xScaleIndex>=xScaleListLen)
		{
			xScaleIndex=xScaleListLen-1;
		}

		uint32_t bestSampleRate=1024.0f/(xScaleList[xScaleIndex]*8);//最优采样率

		WaveformCapture_SetSampleRate(bestSampleRate);//设置最优采样率
	}
	else  //第二个参数被选中,调整第二个参数，y轴
	{
		//切换y轴缩放比
		yScaleIndex=yScaleIndex+Direction;

		//限制缩放比索引范围,0<=yScaleIndex<列表最大长度
		if(yScaleIndex<0)
		{
			yScaleIndex=0;
		}
		if(yScaleIndex>=yScaleListLen)
		{
			yScaleIndex=yScaleListLen-1;
		}
	}
	//触发scale_label和cursor_label的重绘
	xEventGroupSetBits(xEventGroupForLCD, SCALE_LABEL_REPAINT_BIT|CURSOR_LABEL_REPAINT_BIT);
}

//
//@作用：用于跨文件访问X缩放比
//
float GetXScale(void)
{
	return xScaleList[xScaleIndex];
}

//
//@作用：用于跨文件访问X缩放比
//
float GetYScale(void)
{
	return yScaleList[yScaleIndex];
}
