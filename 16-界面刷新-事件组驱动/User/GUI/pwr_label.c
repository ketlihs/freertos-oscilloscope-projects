/*
 * pwr_label.c
 *
 *  Created on: Nov 22, 2026
 *      Author: Rain
 */

#include "lcd.h"
#include "dmm.h"

//
//@作用：重绘底部状态栏的 PWR 对外供电电压面板
//@参数：无
//
void PwrLabel_Repaint(void)
{

	lcd_set_brush(0xcccccc);
	lcd_set_cursor(6, 215);
	lcd_fill_rect(90, 15);


	lcd_set_cursor(15, 227);
	lcd_set_pen(0x000000);
	lcd_print_string("Pwr");//库自动把光标推到串尾，数值紧接其后

	//从结构体里面获取数据
	float Vpwr=DMM_GetData().Vpwr;
	lcd_print_float_si(Vpwr, 5, "V");
}
