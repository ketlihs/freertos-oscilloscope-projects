/*
 * cursor_panel.c
 *
 *  Created on: Dec 17, 2026
 *      Author: Rain
 */
#include "lcd.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"

static int cursorPos=-1;
extern EventGroupHandle_t xEventGroupForLCD;//事件组句柄
static int cursorX1=25;//游标x1所在的位置，百分比，0~100
static int cursorX2=75;//游标x2所在的位置，百分比，0~100
static int cursorY1=-50;//游标y1所在的位置，百分比，-100~100
static int cursorY2=50;//游标y2所在的位置，百分比，-100~100

//
//@作用：对游标面板进行重绘
//
void CursorPanel_Repaint(void)
{
	//#1.绘制粉红色的标题背景
	lcd_set_brush(0xff7bff);
	lcd_set_cursor(260, 127);
	lcd_fill_rect(60, 15);

	//#2.绘制标题文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(272, 140);
	lcd_print_string("Cursor");

	//#3.绘制浅灰色的面板背景
	lcd_set_brush(0xcccccc);
	lcd_set_cursor(260, 142);
	lcd_fill_rect(60, 35);

	//#4.绘制参数1 x1
	//光标
	if(cursorPos==0)
	{
		lcd_set_brush(0x00ffff);
		lcd_set_cursor(271, 148);
		lcd_fill_rect(16, 10);
	}
	else
	{
		lcd_set_brush(0xcccccc);
	}

	//文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(272, 158);
	lcd_print_string("x1");

	//#5.绘制参数2 x2
	//光标
	if(cursorPos==1)
	{
		lcd_set_brush(0x00ffff);
		lcd_set_cursor(292, 148);
		lcd_fill_rect(16, 10);
	}
	else
	{
		lcd_set_brush(0xcccccc);
	}

	//文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(293, 158);
	lcd_print_string("x2");

	//#6.绘制参数3 y1
	//光标
	if(cursorPos==2)
	{
		lcd_set_brush(0x00ffff);
		lcd_set_cursor(271, 161);
		lcd_fill_rect(16, 10);
	}
	else
	{
		lcd_set_brush(0xcccccc);
	}

	//文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(272, 171);
	lcd_print_string("y1");

	//#7.绘制参数4 y2
	//光标
	if(cursorPos==3)
	{
		lcd_set_brush(0x00ffff);
		lcd_set_cursor(292, 161);
		lcd_fill_rect(16, 10);
	}
	else
	{
		lcd_set_brush(0xcccccc);
	}

	//文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(293, 171);
	lcd_print_string("y2");
}

//
//@作用：光标选中游标面板
//
void CursorPanel_Select(void)
{
	if(cursorPos<0)//如果面板未选中
	{
		cursorPos=0;//选中第一个参数
	}
	else//已选中
	{
		cursorPos=(cursorPos+1)%4;//光标在四个参数之间切换
	}

	//触发重绘
	xEventGroupSetBits(xEventGroupForLCD, CURSOR_PANEL_REPAINT_BIT);
}

//
//@作用：光标取消选中
//
void CursorPanel_Deselect(void)
{
	if(cursorPos<0)
	{
		return;
	}
	cursorPos=-1;

	//触发重绘
	xEventGroupSetBits(xEventGroupForLCD, CURSOR_PANEL_REPAINT_BIT);
}

//
//@作用：光标位置调整
//@参数：+1 / -1
//
void CursorPanel_Adjust(int Direction)
{
	if(cursorPos<0)
	{
		return;//什么都不做
	}

	//选中第一个
	if(cursorPos==0)
	{
		cursorX1+=Direction;

		//限幅
		if(cursorX1<0)cursorX1=0;
		if(cursorX1>100)cursorX1=100;
	}
	else if(cursorPos==1)
	{
		cursorX2+=Direction;

		//限幅
		if(cursorX2<0)cursorX2=0;
		if(cursorX2>100)cursorX2=100;
	}
	else if(cursorPos==2)
	{
		cursorY1+=Direction;

		//限幅
		if(cursorY1<-100)cursorY1=-100;
		if(cursorY1>100)cursorY1=100;
	}
	else if(cursorPos==3)
	{
		cursorY2+=Direction;

		//限幅
		if(cursorY2<-100)cursorY2=-100;
		if(cursorY2>100)cursorY2=100;
	}
	//触发波形面板和游标标签重绘
	xEventGroupSetBits(xEventGroupForLCD, WAVEFORM_PANEL_REPAINT_BIT | CURSOR_LABEL_REPAINT_BIT);
}

//@作用：获取x1游标位置，跨文件访问
int GetCursorX1(void)
{
	return cursorX1;
}

//@作用：获取x2游标位置，跨文件访问
int GetCursorX2(void)
{
	return cursorX2;
}
//@作用：获取y1游标位置，跨文件访问
int GetCursorY1(void)
{
	return cursorY1;
}
//@作用：获取y2游标位置，跨文件访问
int GetCursorY2(void)
{
	return cursorY2;
}
