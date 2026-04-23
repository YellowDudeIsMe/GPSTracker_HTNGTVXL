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

// Legacy macros
// ---------------------------------------
// 				GPIO
// ---------------------------------------
// GPIOA

#define GPIOA_CRL (*(volatile unsigned long *) (GPIOA_BASE + 0x00))
#define GPIOA_CRH (*(volatile unsigned long *) (GPIOA_BASE + 0x04))
#define GPIOA_IDR (*(volatile unsigned long *) (GPIOA_BASE + 0x08))
#define GPIOA_ODR (*(volatile unsigned long *) (GPIOA_BASE + 0x0C))
#define GPIOA_BSRR (*(volatile unsigned long *) (GPIOA_BASE + 0x10))

// GPIOB

#define GPIOB_CRL (*(volatile unsigned long *) (GPIOB_BASE + 0x00))
#define GPIOB_CRH (*(volatile unsigned long *) (GPIOB_BASE + 0x04))
#define GPIOB_IDR (*(volatile unsigned long *) (GPIOB_BASE + 0x08))
#define GPIOB_ODR (*(volatile unsigned long *) (GPIOB_BASE + 0x0C))
#define GPIOB_BSRR (*(volatile unsigned long *) (GPIOB_BASE + 0x10))

// GPIOC

#define GPIOC_CRL (*(volatile unsigned long *) (GPIOC_BASE + 0x00))
#define GPIOC_CRH (*(volatile unsigned long *) (GPIOC_BASE + 0x04))
#define GPIOC_IDR (*(volatile unsigned long *) (GPIOC_BASE + 0x08))
#define GPIOC_ODR (*(volatile unsigned long *) (GPIOC_BASE + 0x0C))
#define GPIOC_BSRR (*(volatile unsigned long *) (GPIOC_BASE + 0x10))

// ---------------------------------------
// 				U(S)ART
// ---------------------------------------
// USART1

#define USART1_SR (*(volatile unsigned long *) (USART1_BASE + 0x00))
#define USART1_DR (*(volatile unsigned long *) (USART1_BASE + 0x04))
#define USART1_BRR (*(volatile unsigned long *) (USART1_BASE + 0x08))
#define USART1_CR1 (*(volatile unsigned long *) (USART1_BASE + 0x0C))
#define USART1_CR2 (*(volatile unsigned long *) (USART1_BASE + 0x10))
#define USART1_CR3 (*(volatile unsigned long *) (USART1_BASE + 0x14))
#define USART1_GTPR (*(volatile unsigned long *) (USART1_BASE + 0x18))

// USART2

#define USART2_SR (*(volatile unsigned long *) (USART2_BASE + 0x00))
#define USART2_DR (*(volatile unsigned long *) (USART2_BASE + 0x04))
#define USART2_BRR (*(volatile unsigned long *) (USART2_BASE + 0x08))
#define USART2_CR1 (*(volatile unsigned long *) (USART2_BASE + 0x0C))
#define USART2_CR2 (*(volatile unsigned long *) (USART2_BASE + 0x10))
#define USART2_CR3 (*(volatile unsigned long *) (USART2_BASE + 0x14))
#define USART2_GTPR (*(volatile unsigned long *) (USART2_BASE + 0x18))

// USART3

#define USART3_SR (*(volatile unsigned long *) (USART3_BASE + 0x00))
#define USART3_DR (*(volatile unsigned long *) (USART3_BASE + 0x04))
#define USART3_BRR (*(volatile unsigned long *) (USART3_BASE + 0x08))
#define USART3_CR1 (*(volatile unsigned long *) (USART3_BASE + 0x0C))
#define USART3_CR2 (*(volatile unsigned long *) (USART3_BASE + 0x10))
#define USART3_CR3 (*(volatile unsigned long *) (USART3_BASE + 0x14))
#define USART3_GTPR (*(volatile unsigned long *) (USART3_BASE + 0x18))

// UART4

#define UART4_SR (*(volatile unsigned long *) (UART4_BASE + 0x00))
#define UART4_DR (*(volatile unsigned long *) (UART4_BASE + 0x04))
#define UART4_BRR (*(volatile unsigned long *) (UART4_BASE + 0x08))
#define UART4_CR1 (*(volatile unsigned long *) (UART4_BASE + 0x0C))
#define UART4_CR2 (*(volatile unsigned long *) (UART4_BASE + 0x10))
#define UART4_CR3 (*(volatile unsigned long *) (UART4_BASE + 0x14))
#define UART4_GTPR (*(volatile unsigned long *) (UART4_BASE + 0x18))

// UART5

#define UART5_SR (*(volatile unsigned long *) (UART5_BASE + 0x00))
#define UART5_DR (*(volatile unsigned long *) (UART5_BASE + 0x04))
#define UART5_BRR (*(volatile unsigned long *) (UART5_BASE + 0x08))
#define UART5_CR1 (*(volatile unsigned long *) (UART5_BASE + 0x0C))
#define UART5_CR2 (*(volatile unsigned long *) (UART5_BASE + 0x10))
#define UART5_CR3 (*(volatile unsigned long *) (UART5_BASE + 0x14))
#define UART5_GTPR (*(volatile unsigned long *) (UART5_BASE + 0x18))

// ---------------------------------------
// 				SPI
// ---------------------------------------
// SPI1

#define SPI1_CR1 (*(volatile unsigned long *) (SPI1_BASE + 0x00))
#define SPI1_CR2 (*(volatile unsigned long *) (SPI1_BASE + 0x04))
#define SPI1_SR (*(volatile unsigned long *) (SPI1_BASE + 0x08))
#define SPI1_DR (*(volatile unsigned long *) (SPI1_BASE + 0x0C))
#define SPI1_CRCPR (*(volatile unsigned long *) (SPI1_BASE + 0x10))
#define SPI1_RXCRCR (*(volatile unsigned long *) (SPI1_BASE + 0x14))
#define SPI1_TXCRCR (*(volatile unsigned long *) (SPI1_BASE + 0x18))
#define SPI1_I2SCFGR (*(volatile unsigned long *) (SPI1_BASE + 0x1C))
#define SPI1_I2SPR (*(volatile unsigned long *) (SPI1_BASE + 0x20))

// SPI2

#define SPI2_CR1 (*(volatile unsigned long *) (SPI2_BASE + 0x00))
#define SPI2_CR2 (*(volatile unsigned long *) (SPI2_BASE + 0x04))
#define SPI2_SR (*(volatile unsigned long *) (SPI2_BASE + 0x08))
#define SPI2_DR (*(volatile unsigned long *) (SPI2_BASE + 0x0C))
#define SPI2_CRCPR (*(volatile unsigned long *) (SPI2_BASE + 0x10))
#define SPI2_RXCRCR (*(volatile unsigned long *) (SPI2_BASE + 0x14))
#define SPI2_TXCRCR (*(volatile unsigned long *) (SPI2_BASE + 0x18))
#define SPI2_I2SCFGR (*(volatile unsigned long *) (SPI2_BASE + 0x1C))
#define SPI2_I2SPR (*(volatile unsigned long *) (SPI2_BASE + 0x20))

// SPI3

#define SPI3_CR1 (*(volatile unsigned long *) (SPI3_BASE + 0x00))
#define SPI3_CR2 (*(volatile unsigned long *) (SPI3_BASE + 0x04))
#define SPI3_SR (*(volatile unsigned long *) (SPI3_BASE + 0x08))
#define SPI3_DR (*(volatile unsigned long *) (SPI3_BASE + 0x0C))
#define SPI3_CRCPR (*(volatile unsigned long *) (SPI3_BASE + 0x10))
#define SPI3_RXCRCR (*(volatile unsigned long *) (SPI3_BASE + 0x14))
#define SPI3_TXCRCR (*(volatile unsigned long *) (SPI3_BASE + 0x18))
#define SPI3_I2SCFGR (*(volatile unsigned long *) (SPI3_BASE + 0x1C))
#define SPI3_I2SPR (*(volatile unsigned long *) (SPI3_BASE + 0x20))

// ---------------------------------------
// 				I2C
// ---------------------------------------
// I2C1

#define I2C1_CR1 (*(volatile unsigned long *) (I2C1_BASE + 0x00))
#define I2C1_CR2 (*(volatile unsigned long *) (I2C1_BASE + 0x04))
#define I2C1_OAR1 (*(volatile unsigned long *) (I2C1_BASE + 0x08))
#define I2C1_OAR2 (*(volatile unsigned long *) (I2C1_BASE + 0x0C))
#define I2C1_DR (*(volatile unsigned long *) (I2C1_BASE + 0x10))
#define I2C1_SR1 (*(volatile unsigned long *) (I2C1_BASE + 0x14))
#define I2C1_SR2 (*(volatile unsigned long *) (I2C1_BASE + 0x18))
#define I2C1_CCR (*(volatile unsigned long *) (I2C1_BASE + 0x1C))
#define I2C1_TRISE (*(volatile unsigned long *) (I2C1_BASE + 0x20))

// I2C2

#define I2C2_CR1 (*(volatile unsigned long *) (I2C2_BASE + 0x00))
#define I2C2_CR2 (*(volatile unsigned long *) (I2C2_BASE + 0x04))
#define I2C2_OAR1 (*(volatile unsigned long *) (I2C2_BASE + 0x08))
#define I2C2_OAR2 (*(volatile unsigned long *) (I2C2_BASE + 0x0C))
#define I2C2_DR (*(volatile unsigned long *) (I2C2_BASE + 0x10))
#define I2C2_SR1 (*(volatile unsigned long *) (I2C2_BASE + 0x14))
#define I2C2_SR2 (*(volatile unsigned long *) (I2C2_BASE + 0x18))
#define I2C2_CCR (*(volatile unsigned long *) (I2C2_BASE + 0x1C))
#define I2C2_TRISE (*(volatile unsigned long *) (I2C2_BASE + 0x20))

// ---------------------------------------
// 				TIM
// ---------------------------------------
// TIM1

#define TIM1_CR1 (*(volatile unsigned long *) (TIM1_BASE + 0x00))
#define TIM1_CR2 (*(volatile unsigned long *) (TIM1_BASE + 0x04))
#define TIM1_SMCR (*(volatile unsigned long *) (TIM1_BASE + 0x08))
#define TIM1_DIER (*(volatile unsigned long *) (TIM1_BASE + 0x0C))
#define TIM1_SR (*(volatile unsigned long *) (TIM1_BASE + 0x10))
#define TIM1_EGR (*(volatile unsigned long *) (TIM1_BASE + 0x14))
#define TIM1_CCMR1 (*(volatile unsigned long *) (TIM1_BASE + 0x18))
#define TIM1_CCER (*(volatile unsigned long *) (TIM1_BASE + 0x20))
#define TIM1_CNT (*(volatile unsigned long *) (TIM1_BASE + 0x24))
#define TIM1_PSC (*(volatile unsigned long *) (TIM1_BASE + 0x28))
#define TIM1_ARR (*(volatile unsigned long *) (TIM1_BASE + 0x2C))
#define TIM1_RCR (*(volatile unsigned long *) (TIM1_BASE + 0x30))
#define TIM1_CCR1 (*(volatile unsigned long *) (TIM1_BASE + 0x34))
#define TIM1_CCR2 (*(volatile unsigned long *) (TIM1_BASE + 0x38))
#define TIM1_CCR3 (*(volatile unsigned long *) (TIM1_BASE + 0x3C))
#define TIM1_CCR4 (*(volatile unsigned long *) (TIM1_BASE + 0x40))
#define TIM1_BDTR (*(volatile unsigned long *) (TIM1_BASE + 0x44))
#define TIM1_DCR (*(volatile unsigned long *) (TIM1_BASE + 0x48))
#define TIM1_DMAR (*(volatile unsigned long *) (TIM1_BASE + 0x4C))

// TIM2

#define TIM2_CR1 (*(volatile unsigned long *) (TIM2_BASE + 0x00))
#define TIM2_CR2 (*(volatile unsigned long *) (TIM2_BASE + 0x04))
#define TIM2_SMCR (*(volatile unsigned long *) (TIM2_BASE + 0x08))
#define TIM2_DIER (*(volatile unsigned long *) (TIM2_BASE + 0x0C))
#define TIM2_SR (*(volatile unsigned long *) (TIM2_BASE + 0x10))
#define TIM2_EGR (*(volatile unsigned long *) (TIM2_BASE + 0x14))
#define TIM2_CCMR1 (*(volatile unsigned long *) (TIM2_BASE + 0x18))
#define TIM2_CCER (*(volatile unsigned long *) (TIM2_BASE + 0x20))
#define TIM2_CNT (*(volatile unsigned long *) (TIM2_BASE + 0x24))
#define TIM2_PSC (*(volatile unsigned long *) (TIM2_BASE + 0x28))
#define TIM2_ARR (*(volatile unsigned long *) (TIM2_BASE + 0x2C))
#define TIM2_CCR1 (*(volatile unsigned long *) (TIM2_BASE + 0x34))
#define TIM2_CCR2 (*(volatile unsigned long *) (TIM2_BASE + 0x38))
#define TIM2_CCR3 (*(volatile unsigned long *) (TIM2_BASE + 0x3C))
#define TIM2_CCR4 (*(volatile unsigned long *) (TIM2_BASE + 0x40))
#define TIM2_DCR (*(volatile unsigned long *) (TIM2_BASE + 0x48))
#define TIM2_DMAR (*(volatile unsigned long *) (TIM2_BASE + 0x4C))

// TIM3

#define TIM3_CR1 (*(volatile unsigned long *) (TIM3_BASE + 0x00))
#define TIM3_CR2 (*(volatile unsigned long *) (TIM3_BASE + 0x04))
#define TIM3_SMCR (*(volatile unsigned long *) (TIM3_BASE + 0x08))
#define TIM3_DIER (*(volatile unsigned long *) (TIM3_BASE + 0x0C))
#define TIM3_SR (*(volatile unsigned long *) (TIM3_BASE + 0x10))
#define TIM3_EGR (*(volatile unsigned long *) (TIM3_BASE + 0x14))
#define TIM3_CCMR1 (*(volatile unsigned long *) (TIM3_BASE + 0x18))
#define TIM3_CCER (*(volatile unsigned long *) (TIM3_BASE + 0x20))
#define TIM3_CNT (*(volatile unsigned long *) (TIM3_BASE + 0x24))
#define TIM3_PSC (*(volatile unsigned long *) (TIM3_BASE + 0x28))
#define TIM3_ARR (*(volatile unsigned long *) (TIM3_BASE + 0x2C))
#define TIM3_CCR1 (*(volatile unsigned long *) (TIM3_BASE + 0x34))
#define TIM3_CCR2 (*(volatile unsigned long *) (TIM3_BASE + 0x38))
#define TIM3_CCR3 (*(volatile unsigned long *) (TIM3_BASE + 0x3C))
#define TIM3_CCR4 (*(volatile unsigned long *) (TIM3_BASE + 0x40))
#define TIM3_DCR (*(volatile unsigned long *) (TIM3_BASE + 0x48))
#define TIM3_DMAR (*(volatile unsigned long *) (TIM3_BASE + 0x4C))

// TIM4

#define TIM4_CR1 (*(volatile unsigned long *) (TIM4_BASE + 0x00))
#define TIM4_CR2 (*(volatile unsigned long *) (TIM4_BASE + 0x04))
#define TIM4_SMCR (*(volatile unsigned long *) (TIM4_BASE + 0x08))
#define TIM4_DIER (*(volatile unsigned long *) (TIM4_BASE + 0x0C))
#define TIM4_SR (*(volatile unsigned long *) (TIM4_BASE + 0x10))
#define TIM4_EGR (*(volatile unsigned long *) (TIM4_BASE + 0x14))
#define TIM4_CCMR1 (*(volatile unsigned long *) (TIM4_BASE + 0x18))
#define TIM4_CCER (*(volatile unsigned long *) (TIM4_BASE + 0x20))
#define TIM4_CNT (*(volatile unsigned long *) (TIM4_BASE + 0x24))
#define TIM4_PSC (*(volatile unsigned long *) (TIM4_BASE + 0x28))
#define TIM4_ARR (*(volatile unsigned long *) (TIM4_BASE + 0x2C))
#define TIM4_CCR1 (*(volatile unsigned long *) (TIM4_BASE + 0x34))
#define TIM4_CCR2 (*(volatile unsigned long *) (TIM4_BASE + 0x38))
#define TIM4_CCR3 (*(volatile unsigned long *) (TIM4_BASE + 0x3C))
#define TIM4_CCR4 (*(volatile unsigned long *) (TIM4_BASE + 0x40))
#define TIM4_DCR (*(volatile unsigned long *) (TIM4_BASE + 0x48))
#define TIM4_DMAR (*(volatile unsigned long *) (TIM4_BASE + 0x4C))

#endif
