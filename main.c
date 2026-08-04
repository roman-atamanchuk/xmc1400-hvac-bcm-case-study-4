/*
 * main.c
 *
 * HVAC BCM - Case Study 4, RTOS Design #2: message passing.
 *
 * Improves on Case Study 3's design (see git history for that version):
 *  - CAN messages are detected by an ISR (CanRxIsr.c) rather than polled.
 *  - BlowerSpeedCtrl (BlowerSpeedCtrl.c) is now decoupled from CAN entirely -
 *    it only waits on a message queue fed by the ISR.
 *  - Priorities reflect task periods (Rate Monotonic Scheduling): BlowerCtrl
 *    reacts to the shorter-period signal, so it gets osPriorityHigh;
 *    BlowerTest (200ms) stays at osPriorityNormal.
 */
#include "DAVE.h"
#include "BlowerSpeedCtrl.h"
#include "BlowerTest.h"
#include "MessageQueue.h"

osThreadId tid_BlowerSpeedCtrlThread;
osThreadId tid_BlowerTestThread;

osMessageQDef(message_q, 5, uint32_t);   // 5-element queue, holds blower speed (0-7)
osMessageQId message_q_id;

osThreadDef(runBlowerSpeedCtrl, osPriorityHigh,   1, 512);
osThreadDef(runBlowerTest,      osPriorityNormal, 1, 512);

// -------------------------------------------------------------------------
// Tick ISR for FreeRTOS runtime tracing (configGENERATE_RUN_TIME_STATS) -
// already wired to a CCU4 timer + INTERRUPT_0 (IRQ_Hdlr_0) in this project.
// -------------------------------------------------------------------------
volatile uint32_t g_stat_timer_ticks;

void FreeRtosTraceIsr(void)
{
    g_stat_timer_ticks++;
}

int main(void)
{
    DAVE_STATUS_t status = DAVE_Init();
    if (status != DAVE_STATUS_SUCCESS)
    {
        XMC_DEBUG("DAVE APPs initialization failed\n");
        while (1U) {}
    }

    PWM_Start(&PWM_0);

    tid_BlowerSpeedCtrlThread = osThreadCreate(osThread(runBlowerSpeedCtrl), NULL);

    message_q_id = osMessageCreate(osMessageQ(message_q), tid_BlowerSpeedCtrlThread);

#ifdef TESTMODE
    tid_BlowerTestThread = osThreadCreate(osThread(runBlowerTest), NULL);
#endif

    osKernelStart();

    // Placeholder - osKernelStart() does not return under normal operation.
    while (1)
    {
        __WFI();
    }
}
