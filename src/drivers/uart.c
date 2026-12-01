#include "uart.h"
#include "stm32f401re.h"

/* גודל הבאפר חייב להיות חזקה של 2 */
#define UART_RX_BUF_SIZE  64U
#define UART_RX_BUF_MASK  (UART_RX_BUF_SIZE - 1U)

/* משתני התור המעגלי */
static volatile uint8_t  rx_buffer[UART_RX_BUF_SIZE];
static volatile uint32_t rx_head = 0;  /* אינדקס כתיבה - מנוהל רק ע"י הפסיקה */
static volatile uint32_t rx_tail = 0;  /* אינדקס קריאה - מנוהל רק ע"י main */

void uart2_init(void) {
    /* 1. הפעלת שעונים עבור GPIOA (ביט 0 ב-AHB1) ו-USART2 (ביט 17 ב-APB1) */
    RCC->AHB1ENR |= (1U << 0);
    RCC->APB1ENR |= (1U << 17);

    /* 2. הגדרת פינים PA2 (TX) ו-PA3 (RX) למצב Alternate Function (10) */
    GPIOA->MODER &= ~((3U << (2U * 2U)) | (3U << (3U * 2U)));
    GPIOA->MODER |=  ((2U << (2U * 2U)) | (2U << (3U * 2U)));

    /* 3. בחירת פונקציה חלופית AF7 (USART2) עבור PA2 ו-PA3 */
    GPIOA->AFR[0] &= ~((0xFU << (2U * 4U)) | (0xFU << (3U * 4U)));
    GPIOA->AFR[0] |=  ((7U   << (2U * 4U)) | (7U   << (3U * 4U)));

    /* 4. הגדרת קצב שידור 115200 עבור שעון 16MHz */
    USART2->BRR = 16000000U / 115200U;

    /* 5. הפעלת מודול UART, משדר, מקלט ופסיקת קליטה (RXNEIE) */
    USART2->CR1 = (1U << 13) | (1U << 3) | (1U << 2) | USART_CR1_RXNEIE;

    /* 6. פתיחת שער הפסיקה של USART2 (IRQ 38) ב-NVIC של הליבה */
    NVIC->ISER[USART2_IRQn / 32U] = (1U << (USART2_IRQn % 32U));
}

void uart2_write_char(char c) {
    while (!(USART2->SR & (1U << 7))) {}  /* המתנה ל-TXE (רגיסטר שידור פנוי) */
    USART2->DR = (uint8_t)c;
}

void uart2_write_string(const char *str) {
    while (*str) {
        uart2_write_char(*str++);
    }
}

uint8_t uart2_read_char(char *c) {
    /* אם המצביעים שווים - התור ריק */
    if (rx_head == rx_tail) {
        return 0;
    }

    *c = (char)rx_buffer[rx_tail];
    rx_tail = (rx_tail + 1U) & UART_RX_BUF_MASK;
    return 1;
}

/* שגרת הפסיקה - דורסת אוטומטית את הגדרת ה-Weak שב-startup.c */
void USART2_IRQHandler(void) {
    uint32_t sr = USART2->SR;

    /* בדיקה שהפסיקה נגרמה מקליטת בית (RXNE, ביט 5) או שגיאת דריסה (ORE, ביט 3) */
    if (sr & ((1U << 5) | (1U << 3))) {
        /* קריאת DR שולפת את הבית ומאפסת בחומרה את דגלי RXNE ו-ORE */
        uint8_t data = (uint8_t)(USART2->DR & 0xFFU);

        uint32_t next_head = (rx_head + 1U) & UART_RX_BUF_MASK;

        /* דחיפה לתור רק אם יש מקום פנוי (מונע דריסת מידע שעוד לא נקרא) */
        if (next_head != rx_tail) {
            rx_buffer[rx_head] = data;
            rx_head = next_head;
        }
    }
}