/*
 * AdcTask.c
 *
 *  See AdcTask.h. Assigned osPriorityLow and a 1-second period (see main.c) -
 *  by far the longest period / lowest priority of the three tasks, which is
 *  exactly right under Rate Monotonic Scheduling (shortest period = highest
 *  priority) and matches "how easy it is to integrate this new feature" from
 *  the task sheet: it needed no changes to BlowerSpeedCtrl or BlowerTest.
 */
#include "DAVE.h"
#include "AdcTask.h"

volatile uint16_t potRawValue = 0;   // last raw ADC reading (0-4095, 12-bit)
volatile uint8_t  potLevel    = 0;   // quantized to 0-7, same scale as blower speed

void runAdcTask(void const *argument)
{
    (void)argument;

    while (1)
    {
        ADC_MEASUREMENT_StartConversion(&ADC_MEASUREMENT_0);
        osDelay(1);   // more than enough time for a single 12-bit conversion to complete

        potRawValue = ADC_MEASUREMENT_GetResult(&ADC_MEASUREMENT_Channel_A_handle);
        potLevel = (uint8_t)((potRawValue * 8U) / 4096U);   // 0-4095 -> 0-7

        (potLevel & 0x1U) ? DIGITAL_IO_SetOutputLow(&led0) : DIGITAL_IO_SetOutputHigh(&led0);
        (potLevel & 0x2U) ? DIGITAL_IO_SetOutputLow(&led1) : DIGITAL_IO_SetOutputHigh(&led1);
        (potLevel & 0x4U) ? DIGITAL_IO_SetOutputLow(&led2) : DIGITAL_IO_SetOutputHigh(&led2);

        osDelay(1000);   // low frequency: poll once per second
    }
}
