/*
 * run_mode_panel.c
 *
 *  Created on: Nov 28, 2026
 *      Author: Rain
 */

#include "lcd.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"



static int cursorPos=-1;// <0-光标没有选中，=0-选中了参数1
static int runMode=0;//0-Auto Run,1-One-Shot
extern EventGroupHandle_t xEventGroupForLCD;//事件组句柄

//
//@作用：绘制右上角的运行模式面板
//
void RunModePanel_Repaint(void)
{
	//1.绘制标题背景
	lcd_set_brush(0xff7bff);
	lcd_set_cursor(260, 8);
	lcd_fill_rect(60, 15);

	//2.绘制标题文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(261, 21);
	lcd_print_string("Run Mode");

	//3.绘制浅灰色的面板背景
	lcd_set_brush(0xcccccc);
	lcd_set_cursor(260, 23);
	lcd_fill_rect(60, 35);

	//4.绘制参数1
	if(cursorPos==0)
	{
		lcd_set_brush(0x00ffff);
		lcd_set_cursor(260, 34);
		lcd_fill_rect(60, 11);
	}
	else
	{
		lcd_set_brush(0xcccccc);

	}

	//绘制参数本身
	lcd_set_cursor(260, 43);
	lcd_set_pen(0x000000);

	if(runMode==0)
	{
		lcd_print_string("Auto-Run");
	}
	else
	{
		lcd_print_string("One-Shot");
	}
}

//
//@作用：用于运行面板光标选择
//
void RunModePanel_Select(void)
{
	//1.让光标选中运行面板的第一个参数
	cursorPos=0;
	//2.切换运行模式
	runMode=(runMode+1)%2;

	//3.设置事件组比特位，触发重绘
	xEventGroupSetBits(xEventGroupForLCD, RUN_MODE_PANEL_REPAINT_BIT);
}

//
//@作用：用于运行面板光标取消选择
//
void RunModePanel_Deselect(void)
{
	if(cursorPos<0)
	{
		return;
	}
	cursorPos=-1;

	//设置事件组比特位，触发重绘
	xEventGroupSetBits(xEventGroupForLCD, RUN_MODE_PANEL_REPAINT_BIT);
}
