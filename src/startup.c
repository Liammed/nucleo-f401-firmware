#include <stdint.h>

/* ייבוא סמלי הזיכרון שהוגדרו בקובץ ה-Linker Script */
extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata;
extern uint32_t _sbss, _ebss;

int main(void);

/* שגרת ברירת מחדל לפסיקות שלא מומשו */
void Default_Handler(void) {
    while (1);
}

/* הגדרות חלשות (Weak) לשגרות פסיקה - ניתנות לדריסה אוטומטית על ידי הדרייברים */
void NMI_Handler(void)           __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)      __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)           __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)      __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));

/* נקודת הכניסה הראשונה של המעבד ב-Reset */
void Reset_Handler(void) {
    /* 1. העתקת סגמנט .data מ-Flash ל-RAM */
    uint32_t *pSrc = &_sidata;
    uint32_t *pDst = &_sdata;
    while (pDst < &_edata) {
        *pDst++ = *pSrc++;
    }

    /* 2. איפוס סגמנט .bss ב-RAM */
    pDst = &_sbss;
    while (pDst < &_ebss) {
        *pDst++ = 0;
    }

    /* 3. העברת השליטה לתוכנית הראשית */
    main();

    /* 4. הגנה למקרה ש-main תחזור */
    while (1);
}

/* טבלת וקטורי הפסיקות של Cortex-M4 + פסיקות חיצוניות (עד IRQ 38 עבור USART2) */
__attribute__((section(".isr_vector")))
void (* const g_pfnVectors[])(void) = {
    (void (*)(void))(&_estack), /* 0: ראש המחסנית (Initial MSP) */
    Reset_Handler,                        /* 1: Reset */
    NMI_Handler,                          /* 2: Non Maskable Interrupt */
    HardFault_Handler,                    /* 3: All class of fault */
    MemManage_Handler,                    /* 4: Memory Management */
    BusFault_Handler,                     /* 5: Pre-fetch fault, memory access fault */
    UsageFault_Handler,                   /* 6: Undefined instruction or illegal state */
    0, 0, 0, 0,                           /* 7-10: שמור (Reserved) */
    SVC_Handler,                          /* 11: System service call */
    DebugMon_Handler,                     /* 12: Debug Monitor */
    0,                                    /* 13: שמור (Reserved) */
    PendSV_Handler,                       /* 14: Pendable request for system service */
    SysTick_Handler,                      /* 15: System tick timer */

    /* פסיקות חיצוניות (External Interrupts - IRQn 0 עד 38) */
    [16 + 38] = USART2_IRQHandler         /* IRQ 38: פסיקת USART2 ממוקמת באינדקס 54 בטבלה */
};