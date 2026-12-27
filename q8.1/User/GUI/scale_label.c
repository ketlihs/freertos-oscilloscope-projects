/*
 * scale_label.c
 *
 *  Created on: Dec 17, 2026
 *      Author: Rain
 */
#include "lcd.h"
#include "scale_panel.h"



//
//@作用：缩放标签的重绘
//
void ScaleLabel_Repaint(void)
{
	//#1.绘制暗黄色的背景
	lcd_set_brush(0xdaa400);
	lcd_set_cursor(187, 6);
	lcd_fill_rect(60, 25);

	//#2.绘制x轴缩放比
	//获取x轴缩放比
	float xScale=GetXScale();
	lcd_set_pen(0x000000);
	lcd_set_cursor(195, 18);
	lcd_print_float_si(xScale, 5, "S");

	//#3.绘制y轴缩放比
	//获取y轴缩放比
	float yScale=GetYScale();
	lcd_set_pen(0x000000);
	lcd_set_cursor(195, 29);
	lcd_print_float_si(yScale, 5, "V");

}
