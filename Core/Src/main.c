#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"

#define RCC_APB2ENR   (*(volatile uint32_t *)0x40021018)
#define GPIOC_CRH     (*(volatile uint32_t *)0x40011004)
#define GPIOC_BSRR    (*(volatile uint32_t *)0x40011010)

TaskHandle_t HighPriorityTaskHandle = NULL;

void vHighPriorityTask(void *pvParameters) {
    for(;;) {
        // Block indefinitely until vLowPriorityTask notifies us
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        // Set PC13 HIGH immediately upon preemption and leave it latched
        GPIOC_BSRR = (1 << 13);
    }
}

void vLowPriorityTask(void *pvParameters) {
    for(;;) {
        // 1. Reset both PC13 and PC14 LOW together at the start of every cycle
        GPIOC_BSRR = (1 << 29) | (1 << 30);

        // 2. Wait between cycles (~4.5 s at 8 MHz HSI, or 500 ms if configCPU_CLOCK_HZ is 8000000)
        vTaskDelay(pdMS_TO_TICKS(500));

        // 3. Set PC14 HIGH to mark the exact start of the context switch
        GPIOC_BSRR = (1 << 14);

        // 4. Unblock vHighPriorityTask (preemption occurs inside this call)
        xTaskNotifyGive(HighPriorityTaskHandle);
    }
}

int main(void) {
    // 1. Unlock AIRCR register and set PRIGROUP to 4 bits of preemption (Required by FreeRTOS)
    *(volatile uint32_t *)0xE000ED0C = 0x05FA0000 | (3 << 8);

    // 2. System Clock Setup is INTENTIONALLY COMMENTED OUT 
    // This forces the STM32 to use its internal 8 MHz HSI oscillator, bypassing a broken physical crystal.
    
   /*(volatile uint32_t*)0x40022000 |= 0x00000032;
    *(volatile uint32_t*)0x40021000 |= (1 << 16);
    while (!(*(volatile uint32_t*)0x40021000 & (1 << 17))); 
    *(volatile uint32_t*)0x40021004 |= (1 << 16) | (7 << 18) | (4 << 8);
    *(volatile uint32_t*)0x40021000 |= (1 << 24);
    while (!(*(volatile uint32_t*)0x40021000 & (1 << 25)));
    *(volatile uint32_t*)0x40021004 = (*(volatile uint32_t*)0x40021004 & ~0x3) | 0x2;
    while (((*(volatile uint32_t*)0x40021004 >> 2) & 0x3) != 0x2);
    */

    // 3. Enable GPIO clock and configure PC13 and PC14 as push-pull outputs (50MHz)
    RCC_APB2ENR |= (1 << 4);
    GPIOC_CRH &= ~(0xFF << 20); 
    GPIOC_CRH |=  (0x33 << 20); 

    // 4. Create tasks with different priorities to force preemption
    xTaskCreate(vHighPriorityTask, "Task_High", configMINIMAL_STACK_SIZE, NULL, 2, &HighPriorityTaskHandle);
    xTaskCreate(vLowPriorityTask,  "Task_Low",  configMINIMAL_STACK_SIZE, NULL, 1, NULL);

    // 5. Start FreeRTOS Scheduler
    vTaskStartScheduler();

    while (1);
}