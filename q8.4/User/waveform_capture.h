/*
 * waveform_capturn.h
 *
 *  Created on: Dec 25, 2026
 *      Author: Rain
 */

#ifndef WAVEFORM_CAPTURE_H_
#define WAVEFORM_CAPTURE_H_

void WaveformCapture_Init(void);
float *WaveformCapture_GetWaveform(void);
int WaveformCapture_GetWaveformLength(void);


#endif /* WAVEFORM_CAPTURE_H_ */
