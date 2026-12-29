#include <stdint.h>

void Default_Handler(void);
void Reset_Handler(void);

void NMI_Handler(void)          __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)          __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void);     // strong, определён в main.c

// Будущие периферийные IRQ — weak, если не определены, уйдут в Default_Handler
void ETH_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void OTG_HS_IRQHandler(void)    __attribute__((weak, alias("Default_Handler")));

extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

int main(void);

uint32_t SystemCoreClock = 64000000UL;
uint32_t SystemD2Clock   = 64000000UL;
const uint8_t D1CorePrescTable[16] = {0, 0, 0, 0, 1, 2, 3, 4, 1, 2, 3, 4, 6, 7, 8, 9};

__attribute__((section(".isr_vector")))
void (* const vector_table[])(void) = {
    (void (*)(void))(&_estack),    // 0: Stack pointer
    Reset_Handler,                 // 1: Reset
    NMI_Handler,                   // 2: NMI
    HardFault_Handler,             // 3: Hard Fault
    MemManage_Handler,             // 4: MemManage
    BusFault_Handler,              // 5: Bus Fault
    UsageFault_Handler,            // 6: Usage Fault
    0, 0, 0, 0,                    // 7-10: Reserved
    SVC_Handler,                   // 11: SVCall
    DebugMon_Handler,              // 12: Debug Monitor
    0,                             // 13: Reserved
    PendSV_Handler,                // 14: PendSV
    SysTick_Handler,               // 15: SysTick

    // Внешние прерывания
    [16 + 61] = ETH_IRQHandler,    // 61: Ethernet Global Interrupt
    [16 + 62] = ETH_IRQHandler,    // 62: Ethernet Wakeup (если сработает, обработает тот же хэндлер)
    [16 + 77] = OTG_HS_IRQHandler  // 77: USB OTG HS
};

void Reset_Handler(void) {
    // Enable FPU: CP10, CP11 full access
    *((volatile uint32_t *)0xE000ED88) |= ((3UL << 20) | (3UL << 22));

    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) *dst++ = *src++;

    dst = &_sbss;
    while (dst < &_ebss) *dst++ = 0;

    main();
    while (1);
}

void Default_Handler(void) {
    while (1);
}
