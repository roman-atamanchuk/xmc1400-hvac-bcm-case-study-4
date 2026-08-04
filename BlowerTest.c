/*
 * BlowerTest.c
 *
 *  BlowerTest RTOS task (see BlowerTest.h). Transmits a CAN loopback test
 *  message every 200ms via test_LMO_01 (message ID 0x23A), which bcm_LMO_01
 *  receives, triggering the CAN Rx ISR (CanRxIsr.c).
 *
 *  Assigned osPriorityNormal (see main.c): longer period than BlowerCtrl, so
 *  lower priority under Rate Monotonic Scheduling.
 */
#include "DAVE.h"
#include "BlowerTest.h"

volatile uint8_t  transmitValue = 0;   // Probe slider writes this value (TX)
volatile uint32_t tx_ticks = 0;        // Debug counter for transmit events

void runBlowerTest(void const *argument)
{
    (void)argument;

    while (1)
    {
        uint8_t txData[8] = {0};

        txData[6] = transmitValue & 0x0FU;   // lower nibble only

        CAN_NODE_MO_UpdateData(&test_LMO_01_Config, txData);
        CAN_NODE_MO_Transmit(&test_LMO_01_Config);

        tx_ticks++;

        osDelay(200);   // 200ms period
    }
}
