/*
 * waveform_panel.c
 *
 *  Created on: Dec 25, 2026
 *      Author: Rain
 */

#include "lcd.h"
#include "scale_panel.h"
#include "cursor_panel.h"
#include "dmm.h"
#include "waveform_capture.h"

//
//@作用：绘制波形面板
//
void WaveformPanel_Repaint(void)
{
	WaveformParamTypeDef waveformParam = {0};

	waveformParam.XScale=GetXScale();//x轴缩放比
	waveformParam.YScale=GetYScale();//y轴缩放比
	waveformParam.CursorX1Pct=GetCursorX1();//游标x1的位置
	waveformParam.CursorX2Pct=GetCursorX2();//游标x2的位置
	waveformParam.CursorY1Pct=GetCursorY1();//游标y1的位置
	waveformParam.CursorY2Pct=GetCursorY2();//游标y2的位置
	waveformParam.Trigger=DMM_GetData().Trigger;//触发电压
	waveformParam.Waveform=WaveformCapture_GetWaveform();//波形的具体数值
	waveformParam.WaveLength=WaveformCapture_GetWaveformLength();//波形的长度
	waveformParam.SampleRate=WaveformCapture_GetSampleRate();//采样率

	lcd_draw_waveform(&waveformParam);
}
