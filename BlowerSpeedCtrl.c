/*
 * BlowerSpeedCtrl.c
 *
 *  BlowerCtrl RTOS task (see BlowerSpeedCtrl.h). Blocks on the message queue
 *  fed by the CAN receive ISR (CanRxIsr.c) and drives the blower PWM output -
 *  no CAN_NODE calls here at all, unlike Case Study 3's design.
 *
 *  Assigned osPriorityHigh (see main.c): per Rate Monotonic Scheduling, the
 *  task reacting to the shorter-period signal gets the higher priority.
 */
#include "DAVE.h"
#include "BlowerSpeedCtrl.h"
#include "MessageQueue.h"

volatile uint8_t recieveValue = 0;   // last blower speed applied (0-7)

// --- Helper: update PWM duty cycle from 0-7 to 0-100% ---
static inline void updateBlowerPWM(uint8_t speed0_7)
{
    uint32_t dutyPercent = ((uint32_t)speed0_7 * 100U) / 7U;
    uint32_t dutyScaled  = dutyPercent * 100U;

    PWM_SetDutyCycle(&PWM_0, 10000U - dutyScaled);  // active-low LED
}

void runBlowerSpeedCtrl(void const *argument)
{
    (void)argument;

    while (1)
    {
        osEvent event = osMessageGet(message_q_id, osWaitForever);

        if (event.status == osEventMessage)
        {
            recieveValue = (uint8_t)event.value.v;
            updateBlowerPWM(recieveValue);
        }
    }
}
