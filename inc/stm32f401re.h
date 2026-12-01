#ifndef STM32F401RE_H
#define STM32F401RE_H

#include <stdint.h>

#define __IO volatile

/* 1. כתובות בסיס של אפיקי החומרה (Buses) */
#define PERIPH_BASE           0x40000000UL
#define APB1PERIPH_BASE       PERIPH_BASE
#define AHB1PERIPH_BASE       (PERIPH_BASE + 0x00020000UL)

/* 2. כתובות בסיס של מודולים (Peripherals) */
#define GPIOA_BASE            (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOC_BASE            (AHB1PERIPH_BASE + 0x0800UL)
#define RCC_BASE              (AHB1PERIPH_BASE + 0x3800UL)
#define USART2_BASE           (APB1PERIPH_BASE + 0x4400UL)

/* 3. מבני הרגיסטרים (Structs) */
typedef struct {
    __IO uint32_t MODER;    /* 0x00: Port mode register */
    __IO uint32_t OTYPER;   /* 0x04: Port output type register */
    __IO uint32_t OSPEEDR;  /* 0x08: Port output speed register */
    __IO uint32_t PUPDR;    /* 0x0C: Port pull-up/pull-down register */
    __IO uint32_t IDR;      /* 0x10: Port input data register */
    __IO uint32_t ODR;      /* 0x14: Port output data register */
    __IO uint32_t BSRR;     /* 0x18: Port bit set/reset register */
    __IO uint32_t LCKR;     /* 0x1C: Port configuration lock register */
    __IO uint32_t AFR[2];   /* 0x20-0x24: Alternate function registers (AFRL, AFRH) */
} GPIO_TypeDef;

typedef struct {
    __IO uint32_t CR;           /* 0x00 */
    __IO uint32_t PLLCFGR;      /* 0x04 */
    __IO uint32_t CFGR;         /* 0x08 */
    __IO uint32_t CIR;          /* 0x0C */
    __IO uint32_t AHB1RSTR;     /* 0x10 */
    __IO uint32_t AHB2RSTR;     /* 0x14 */
    uint32_t      RESERVED0[2]; /* 0x18-0x1C */
    __IO uint32_t APB1RSTR;     /* 0x20 */
    __IO uint32_t APB2RSTR;     /* 0x24 */
    uint32_t      RESERVED1[2]; /* 0x28-0x2C */
    __IO uint32_t AHB1ENR;      /* 0x30 */
    __IO uint32_t AHB2ENR;      /* 0x34 */
    uint32_t      RESERVED2[2]; /* 0x38-0x3C */
    __IO uint32_t APB1ENR;      /* 0x40 */
    __IO uint32_t APB2ENR;      /* 0x44 */
} RCC_TypeDef;

typedef struct {
    __IO uint32_t SR;   /* 0x00: Status register */
    __IO uint32_t DR;   /* 0x04: Data register */
    __IO uint32_t BRR;  /* 0x08: Baud rate register */
    __IO uint32_t CR1;  /* 0x0C: Control register 1 */
    __IO uint32_t CR2;  /* 0x10: Control register 2 */
    __IO uint32_t CR3;  /* 0x14: Control register 3 */
    __IO uint32_t GTPR; /* 0x18: Guard time and prescaler register */
} USART_TypeDef;

/* 4. מצביעים ממופים לכתובות החומרה */
#define GPIOA   ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOC   ((GPIO_TypeDef *) GPIOC_BASE)
#define RCC     ((RCC_TypeDef *)  RCC_BASE)
#define USART2  ((USART_TypeDef *) USART2_BASE)

/* 5. הגדרות ביטים (Bit Definitions) לקריאות הקוד */
#define RCC_AHB1ENR_GPIOAEN   (1U << 0)
#define RCC_AHB1ENR_GPIOCEN   (1U << 2)
#define RCC_APB1ENR_USART2EN  (1U << 17)

#define USART_SR_RXNE         (1U << 5)
#define USART_SR_TXE          (1U << 7)

#define USART_CR1_RE          (1U << 2)
#define USART_CR1_TE          (1U << 3)
#define USART_CR1_UE          (1U << 13)

/* ========================================================================= */
/* 4. Cortex-M4 Core Peripherals (NVIC)                                      */
/* ========================================================================= */
#define SCS_BASE              0xE000E000UL
#define NVIC_BASE             (SCS_BASE + 0x0100UL)

typedef struct {
    __IO uint32_t ISER[8];       /* 0x000: Interrupt Set-Enable Registers */
         uint32_t RESERVED0[24];
    __IO uint32_t ICER[8];       /* 0x080: Interrupt Clear-Enable Registers */
         uint32_t RESERVED1[24];
    __IO uint32_t ISPR[8];       /* 0x100: Interrupt Set-Pending Registers */
         uint32_t RESERVED2[24];
    __IO uint32_t ICPR[8];       /* 0x180: Interrupt Clear-Pending Registers */
         uint32_t RESERVED3[24];
    __IO uint32_t IABR[8];       /* 0x200: Interrupt Active Bit Registers */
         uint32_t RESERVED4[56];
    __IO uint8_t  IPR[240];      /* 0x300: Interrupt Priority Registers */
} NVIC_TypeDef;

#define NVIC                  ((NVIC_TypeDef *) NVIC_BASE)

/* מספרי פסיקות חיצוניות (IRQn) וביטי פסיקה ב-USART2 */
#define USART2_IRQn           38U
#define USART_CR1_RXNEIE      (1U << 5)


/* ========================================================================= */
/* 5. Cortex-M4 SysTick Timer                                                */
/* ========================================================================= */
#define SYSTICK_BASE          (SCS_BASE + 0x0010UL)

typedef struct {
    __IO uint32_t CTRL;          /* 0x00: Control and Status Register */
    __IO uint32_t LOAD;          /* 0x04: Reload Value Register (24-bit) */
    __IO uint32_t VAL;           /* 0x08: Current Value Register */
    __IO uint32_t CALIB;         /* 0x0C: Calibration Value Register */
} SysTick_TypeDef;

#define SYSTICK               ((SysTick_TypeDef *) SYSTICK_BASE)

#endif /* STM32F401RE_H */