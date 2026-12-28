/*
 * generator_panel.c
 *
 *  Created on: Nov 24, 2026
 *      Author: Rain
 */
#include "lcd.h"
static int shape=0;//设置波形的变量，0-OFF,1-SIN,2-Triangle,3-Square
static int cursorPos=-1;//光标选择变量，<0-没有被选中，0-第一个参数，1-第二个参数
static float freq=1.0e3f;//信号的频率变量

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
