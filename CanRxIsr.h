/*
 * CanRxIsr.h
 *
 *  CAN receive ISR - bound via DAVE's INTERRUPT app (handler name
 *  "startRecieveValue", aliased to IRQ_Hdlr_1 - see
 *  Dave/Generated/INTERRUPT/interrupt_extern.h). Fires whenever bcm_LMO_01
 *  (rx_event_enable=true, message ID 0x23A) receives a message.
 */
#ifndef CANRXISR_H_
#define CANRXISR_H_

void startRecieveValue(void);

#endif /* CANRXISR_H_ */
