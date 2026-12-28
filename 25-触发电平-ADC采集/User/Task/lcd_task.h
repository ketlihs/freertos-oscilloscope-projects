/*
 * lcd_task.h
 *
 *  Created on: Nov 14, 2026
 *      Author: Rain
 */

#ifndef TASK_LCD_TASK_H_
#define TASK_LCD_TASK_H_

#include "event_groups.h"

#define DMM_LABEL_REPAINT_BIT  ((EventBits_t)(0x01 << 0)) //事件组倒数第一位：数字万用表标签
#define PWR_LABEL_REPAINT_BIT  ((EventBits_t)(0x01 << 1)) //事件组倒数第二位：外供电电压标签
#define GEN_PANEL_REPAINT_BIT  ((EventBits_t)(0x01 << 2)) //事件组倒数第三位：信号发生器面板
#define RUN_MODE_PANEL_REPAINT_BIT  ((EventBits_t)(0x01 << 3)) //事件组倒数第四位：运行模式面板
#define SCALE_PANEL_REPAINT_BIT  ((EventBits_t)(0x01 << 4)) //事件组倒数第五位：缩放面板
#define SCALE_LABEL_REPAINT_BIT  ((EventBits_t)(0x01 << 5)) //事件组倒数第六位：缩放标签
#define CURSOR_PANEL_REPAINT_BIT  ((EventBits_t)(0x01 << 6)) //事件组倒数第七位：游标面板
#define WAVEFORM_PANEL_REPAINT_BIT  ((EventBits_t)(0x01 << 7)) //事件组倒数第八位：波形面板
#define CURSOR_LABEL_REPAINT_BIT  ((EventBits_t)(0x01 << 8)) //事件组倒数第九位：游标标签

#define ALL_REPAINT_BITS (DMM_LABEL_REPAINT_BIT|PWR_LABEL_REPAINT_BIT|GEN_PANEL_REPAINT_BIT|RUN_MODE_PANEL_REPAINT_BIT|SCALE_PANEL_REPAINT_BIT|SCALE_LABEL_REPAINT_BIT|CURSOR_PANEL_REPAINT_BIT|WAVEFORM_PANEL_REPAINT_BIT|CURSOR_LABEL_REPAINT_BIT)

void LCDTask_Init(void);
void vLCDTask(void *pvParameters);

#endif /* TASK_LCD_TASK_H_ */
