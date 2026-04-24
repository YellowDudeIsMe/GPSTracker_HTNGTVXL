#ifndef STM32F103C8T6_REGISTERS_H
#define STM32F103C8T6_REGISTERS_H

// ---------------------------------------
// 				RCC Clock
// ---------------------------------------

#define RCC_BASE 0x40021000
#define RCC_APB2ENR (*(volatile unsigned long *) (RCC_BASE + 0x18))
#define RCC_APB1ENR (*(volatile unsigned long *) (RCC_BASE + 0x1C))
#define RCC_CFGR (*(volatile unsigned long *) (RCC_BASE + 0x04))

// ---------------------------------------
// 				GPIO
// ---------------------------------------
#define GPIOA_BASE 0x40010800
#define GPIOB_BASE 0x40010C00
#define GPIOC_BASE 0x40011000

#define GPIO_CRL(base) (*(volatile unsigned long *) ((base) + 0x00))
#define GPIO_CRH(base) (*(volatile unsigned long *) ((base) + 0x04))
#define GPIO_IDR(base) (*(volatile unsigned long *) ((base) + 0x08))
#define GPIO_ODR(base) (*(volatile unsigned long *) ((base) + 0x0C))
#define GPIO_BSRR(base) (*(volatile unsigned long *) ((base) + 0x10))

// ---------------------------------------
// 				U(S)ART
// ---------------------------------------
#define USART1_BASE 0x40013800
#define USART2_BASE 0x40004400
#define USART3_BASE 0x40004800
#define UART4_BASE 0x40004C00
#define UART5_BASE 0x40005000

#define USART_SR(base) (*(volatile unsigned long *) ((base) + 0x00))
#define USART_DR(base) (*(volatile unsigned long *) ((base) + 0x04))
#define USART_BRR(base) (*(volatile unsigned long *) ((base) + 0x08))
#define USART_CR1(base) (*(volatile unsigned long *) ((base) + 0x0C))
#define USART_CR2(base) (*(volatile unsigned long *) ((base) + 0x10))
#define USART_CR3(base) (*(volatile unsigned long *) ((base) + 0x14))
#define USART_GTPR(base) (*(volatile unsigned long *) ((base) + 0x18))

// ---------------------------------------
// 				SPI
// ---------------------------------------
#define SPI1_BASE 0x40013000
#define SPI2_BASE 0x40003800
#define SPI3_BASE 0x40003C00

#define SPI_CR1(base) (*(volatile unsigned long *) ((base) + 0x00))
#define SPI_CR2(base) (*(volatile unsigned long *) ((base) + 0x04))
#define SPI_SR(base) (*(volatile unsigned long *) ((base) + 0x08))
#define SPI_DR(base) (*(volatile unsigned long *) ((base) + 0x0C))
#define SPI_CRCPR(base) (*(volatile unsigned long *) ((base) + 0x10))
#define SPI_RXCRCR(base) (*(volatile unsigned long *) ((base) + 0x14))
#define SPI_TXCRCR(base) (*(volatile unsigned long *) ((base) + 0x18))
#define SPI_I2SCFGR(base) (*(volatile unsigned long *) ((base) + 0x1C))
#define SPI_I2SPR(base) (*(volatile unsigned long *) ((base) + 0x20))

// ---------------------------------------
// 				I2C
// ---------------------------------------
#define I2C1_BASE 0x40005400
#define I2C2_BASE 0x40005800

#define I2C_CR1(base) (*(volatile unsigned long *) ((base) + 0x00))
#define I2C_CR2(base) (*(volatile unsigned long *) ((base) + 0x04))
#define I2C_OAR1(base) (*(volatile unsigned long *) ((base) + 0x08))
#define I2C_OAR2(base) (*(volatile unsigned long *) ((base) + 0x0C))
#define I2C_DR(base) (*(volatile unsigned long *) ((base) + 0x10))
#define I2C_SR1(base) (*(volatile unsigned long *) ((base) + 0x14))
#define I2C_SR2(base) (*(volatile unsigned long *) ((base) + 0x18))
#define I2C_CCR(base) (*(volatile unsigned long *) ((base) + 0x1C))
#define I2C_TRISE(base) (*(volatile unsigned long *) ((base) + 0x20))

// ---------------------------------------
// 				TIM
// ---------------------------------------
#define TIM1_BASE 0x40012C00
#define TIM2_BASE 0x40000000
#define TIM3_BASE 0x40000400
#define TIM4_BASE 0x40000800

#define TIM_CR1(base) (*(volatile unsigned long *) ((base) + 0x00))
#define TIM_CR2(base) (*(volatile unsigned long *) ((base) + 0x04))
#define TIM_SMCR(base) (*(volatile unsigned long *) ((base) + 0x08))
#define TIM_DIER(base) (*(volatile unsigned long *) ((base) + 0x0C))
#define TIM_SR(base) (*(volatile unsigned long *) ((base) + 0x10))
#define TIM_EGR(base) (*(volatile unsigned long *) ((base) + 0x14))
#define TIM_CCMR1(base) (*(volatile unsigned long *) ((base) + 0x18))
#define TIM_CCER(base) (*(volatile unsigned long *) ((base) + 0x20))
#define TIM_CNT(base) (*(volatile unsigned long *) ((base) + 0x24))
#define TIM_PSC(base) (*(volatile unsigned long *) ((base) + 0x28))
#define TIM_ARR(base) (*(volatile unsigned long *) ((base) + 0x2C))
#define TIM_RCR(base) (*(volatile unsigned long *) ((base) + 0x30))
#define TIM_CCR1(base) (*(volatile unsigned long *) ((base) + 0x34))
#define TIM_CCR2(base) (*(volatile unsigned long *) ((base) + 0x38))
#define TIM_CCR3(base) (*(volatile unsigned long *) ((base) + 0x3C))
#define TIM_CCR4(base) (*(volatile unsigned long *) ((base) + 0x40))
#define TIM_BDTR(base) (*(volatile unsigned long *) ((base) + 0x44))
#define TIM_DCR(base) (*(volatile unsigned long *) ((base) + 0x48))
#define TIM_DMAR(base) (*(volatile unsigned long *) ((base) + 0x4C))

// ---------------------------------------
// 				SysTick TIM
// ---------------------------------------
#define STK_BASE 0xE000E010
#define STK_CTRL (*(volatile unsigned long *) (STK_BASE + 0x00))
#define STK_VAL (*(volatile unsigned long *) (STK_BASE + 0x08))
#define STK_LOAD (*(volatile unsigned long *) (STK_BASE + 0x04))

// ---------------------------------------
// 				AFIO
// ---------------------------------------
#define AFIO_BASE         0x40010000
#define AFIO_EVCR         (*(volatile unsigned long *)(AFIO_BASE + 0x00))
#define AFIO_MAPR         (*(volatile unsigned long *)(AFIO_BASE + 0x04))
#define AFIO_EXTICR1      (*(volatile unsigned long *)(AFIO_BASE + 0x08))
#define AFIO_EXTICR2      (*(volatile unsigned long *)(AFIO_BASE + 0x0C))
#define AFIO_EXTICR3      (*(volatile unsigned long *)(AFIO_BASE + 0x10))
#define AFIO_EXTICR4      (*(volatile unsigned long *)(AFIO_BASE + 0x14))
#define AFIO_MAPR2        (*(volatile unsigned long *)(AFIO_BASE + 0x1C))

// ---------------------------------------
// 				NVIC
// ---------------------------------------
#define ICTR              (*(volatile unsigned long *)(0xE000E004))

/* Interrupt Set-Enable Registers */
#define NVIC_ISER0        (*(volatile unsigned long *)(0xE000E100))
#define NVIC_ISER1        (*(volatile unsigned long *)(0xE000E104))
#define NVIC_ISER2        (*(volatile unsigned long *)(0xE000E108))
#define NVIC_ISER3        (*(volatile unsigned long *)(0xE000E10C))
#define NVIC_ISER4        (*(volatile unsigned long *)(0xE000E110))
#define NVIC_ISER5        (*(volatile unsigned long *)(0xE000E114))
#define NVIC_ISER6        (*(volatile unsigned long *)(0xE000E118))
#define NVIC_ISER7        (*(volatile unsigned long *)(0xE000E11C))

/* Interrupt Clear-Enable Registers */
#define NVIC_ICER0        (*(volatile unsigned long *)(0xE000E180))
#define NVIC_ICER1        (*(volatile unsigned long *)(0xE000E184))
#define NVIC_ICER2        (*(volatile unsigned long *)(0xE000E188))
#define NVIC_ICER3        (*(volatile unsigned long *)(0xE000E18C))
#define NVIC_ICER4        (*(volatile unsigned long *)(0xE000E190))
#define NVIC_ICER5        (*(volatile unsigned long *)(0xE000E194))
#define NVIC_ICER6        (*(volatile unsigned long *)(0xE000E198))
#define NVIC_ICER7        (*(volatile unsigned long *)(0xE000E19C))

/* Interrupt Set-Pending Registers */
#define NVIC_ISPR0        (*(volatile unsigned long *)(0xE000E200))
#define NVIC_ISPR1        (*(volatile unsigned long *)(0xE000E204))
#define NVIC_ISPR2        (*(volatile unsigned long *)(0xE000E208))
#define NVIC_ISPR3        (*(volatile unsigned long *)(0xE000E20C))
#define NVIC_ISPR4        (*(volatile unsigned long *)(0xE000E210))
#define NVIC_ISPR5        (*(volatile unsigned long *)(0xE000E214))
#define NVIC_ISPR6        (*(volatile unsigned long *)(0xE000E218))
#define NVIC_ISPR7        (*(volatile unsigned long *)(0xE000E21C))

/* Interrupt Clear-Pending Registers */
#define NVIC_ICPR0        (*(volatile unsigned long *)(0xE000E280))
#define NVIC_ICPR1        (*(volatile unsigned long *)(0xE000E284))
#define NVIC_ICPR2        (*(volatile unsigned long *)(0xE000E288))
#define NVIC_ICPR3        (*(volatile unsigned long *)(0xE000E28C))
#define NVIC_ICPR4        (*(volatile unsigned long *)(0xE000E290))
#define NVIC_ICPR5        (*(volatile unsigned long *)(0xE000E294))
#define NVIC_ICPR6        (*(volatile unsigned long *)(0xE000E298))
#define NVIC_ICPR7        (*(volatile unsigned long *)(0xE000E29C))

/* Interrupt Active Bit Registers */
#define NVIC_IABR0        (*(volatile unsigned long *)(0xE000E300))
#define NVIC_IABR1        (*(volatile unsigned long *)(0xE000E304))
#define NVIC_IABR2        (*(volatile unsigned long *)(0xE000E308))
#define NVIC_IABR3        (*(volatile unsigned long *)(0xE000E30C))
#define NVIC_IABR4        (*(volatile unsigned long *)(0xE000E310))
#define NVIC_IABR5        (*(volatile unsigned long *)(0xE000E314))
#define NVIC_IABR6        (*(volatile unsigned long *)(0xE000E318))
#define NVIC_IABR7        (*(volatile unsigned long *)(0xE000E31C))

#endif
