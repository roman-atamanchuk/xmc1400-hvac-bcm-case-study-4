/*
 * AdcTask.h
 *
 *  Low-priority RTOS task that polls the potentiometer (ADC_MEASUREMENT_0,
 *  Channel_A on P2.5) at a low frequency and displays a quantized 0-7 level
 *  in binary on the LEDs (led0/led1/led2, P4.0-P4.2) - Case Study 4's "new
 *  low priority task" requirement.
 */
#ifndef ADCTASK_H_
#define ADCTASK_H_

void runAdcTask(void const *argument);

#endif /* ADCTASK_H_ */
