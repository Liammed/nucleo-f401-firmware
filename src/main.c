#include <stdint.h>
#include "stm32f401re.h"
#include "uart.h"
#include "systick.h"

static void led_init(void) {
    RCC->AHB1ENR |= (1U << 0);
    GPIOA->MODER &= ~(3U << (5U * 2U));
    GPIOA->MODER |=  (1U << (5U * 2U));
}

int main(void) {
    led_init();
    systick_init();
    uart2_init();

    uart2_write_string("\r\n--- STM32F401RE Interrupt UART + SysTick Ready ---\r\n");

    char received_char;
    uint32_t last_blink_ms = 0;

    while (1) {
        /* 1. שליפה לא-חוסמת מה-Ring Buffer של ה-UART */
        if (uart2_read_char(&received_char)) {
            uart2_write_string("Echo: ");
            uart2_write_char(received_char);
            uart2_write_string("\r\n");
        }

        /* 2. תזמון מדויק של 500ms להבהוב הלד (חוסן גם לגלישת מונה) */
        if ((systick_millis() - last_blink_ms) >= 500U) {
            GPIOA->ODR ^= (1U << 5);
            last_blink_ms = systick_millis();
        }
    }

    return 0;
}