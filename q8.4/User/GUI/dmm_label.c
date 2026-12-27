/*
 * dmm_label.c
 *
 *  Created on: Nov 17, 2026
 *      Author: Rain
 */

#include "dmm.h"
#include "lcd.h"

//
//@作用：绘制数字万用表的界面
//
void DMMLabel_Repaint(void)
{
	//获取DMM的值
	DMMData_t data=DMM_GetData();

	//#1.绘制浅灰色的背景
	lcd_set_brush(0xcccccc);
	lcd_set_cursor(110, 215);
	lcd_fill_rect(120, 15);

	//#2.绘制挡位信息
	const char *rangeNames[]={"DMM-50V:","DMM-10V:","DMM-2V:","DMM--1k:","DMM-10k:","DMM100k:","DMM--1M:"};
	lcd_set_cursor(116, 226);
	lcd_set_pen(0x000000);
	lcd_print_string(rangeNames[data.Range]);

	//#3.显示具体的测量结果
	const char *unitNames[]={"V","V","V","R","R","R","R"};
	lcd_print_float_si(data.Value, 5, unitNames[data.Range]);

}
