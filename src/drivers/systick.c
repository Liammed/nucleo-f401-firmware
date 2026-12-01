#include "systick.h"
#include "stm32f401re.h"

static volatile uint32_t ms_ticks = 0;

void systick_init(void) {
    /* טעינת ערך ספירה ל-1ms עבור שעון 16MHz (ספירה מ-15999 ל-0 = 16000 מחזורים) */
    SYSTICK->LOAD = (16000000U / 1000U) - 1U;

    /* איפוס המונה הנוכחי */
    SYSTICK->VAL = 0U;

    /* הפעלת הטיימר: Bit 2 = שעון מעבד (16MHz), Bit 1 = הפעלת פסיקה, Bit 0 = Enable */
    SYSTICK->CTRL = (1U << 2) | (1U << 1) | (1U << 0);
}

uint32_t systick_millis(void) {
    return ms_ticks;
}

/* שגרת הפסיקה של טיימר הליבה - רצה כל 1ms ברקע */
void SysTick_Handler(void) {
    ms_ticks++;
}