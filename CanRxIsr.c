/*
 * CanRxIsr.c
 *
 *  CAN receive ISR (see CanRxIsr.h for the interrupt binding). Kept minimal
 *  and CAN-specific on purpose: it only receives the frame and forwards the
 *  blower speed to BlowerSpeedCtrl via a message queue - it does not touch
 *  the PWM/LED output itself, so BlowerSpeedCtrl has no CAN node dependency
 *  (Case Study 4's "make BlowerCtrl more modular" goal).
 */
#include "DAVE.h"
#include "CanRxIsr.h"
#include "MessageQueue.h"

volatile uint32_t rx_hits = 0;   // Debug counter for received frames

void startRecieveValue(void)
{
    if (CAN_NODE_MO_GetStatus(&bcm_LMO_01_Config) & XMC_CAN_MO_STATUS_RX_PENDING)
    {
        CAN_NODE_MO_Receive((CAN_NODE_LMO_t *)&bcm_LMO_01_Config);

        uint32_t canRxBlowerSpeedCmd = bcm_LMO_01_Config.mo_ptr->can_data_byte[6] & 0x0FU;

        CAN_NODE_MO_ClearStatus(&bcm_LMO_01_Config, XMC_CAN_MO_STATUS_RX_PENDING);

        osMessagePut(message_q_id, canRxBlowerSpeedCmd, 0);   // no timeout if queue full

        rx_hits++;
    }
}
