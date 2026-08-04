/*
 * MessageQueue.h
 *
 *  Shared handle for the HVAC-settings message queue that decouples the CAN
 *  receive ISR (CanRxIsr.c) from the BlowerSpeedCtrl task (BlowerSpeedCtrl.c) -
 *  see Case Study 4, "RTOS Design #2".
 */
#ifndef MESSAGEQUEUE_H_
#define MESSAGEQUEUE_H_

#include "DAVE.h"

extern osMessageQId message_q_id;

#endif /* MESSAGEQUEUE_H_ */
