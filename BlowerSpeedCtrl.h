/*
 * BlowerSpeedCtrl.h
 *
 *  BlowerCtrl RTOS task - waits on the HVAC-settings message queue and drives
 *  the blower PWM output. Has no CAN node dependency (see Case Study 4).
 */
#ifndef BLOWERSPEEDCTRL_H_
#define BLOWERSPEEDCTRL_H_

void runBlowerSpeedCtrl(void const *argument);

#endif /* BLOWERSPEEDCTRL_H_ */
