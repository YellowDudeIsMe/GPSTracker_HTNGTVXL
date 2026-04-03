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
// GPIOA
#define GPIOA_BASE 0x40010800
#define GPIOA_CRL (*(volatile unsigned long *) (GPIOA_BASE + 0x00))
#define GPIOA_CRH (*(volatile unsigned long *) (GPIOA_BASE + 0x04))
#define GPIOA_IDR (*(volatile unsigned long *) (GPIOA_BASE + 0x08))
#define GPIOA_ODR (*(volatile unsigned long *) (GPIOA_BASE + 0x0C))
#define GPIOA_BSRR (*(volatile unsigned long *) (GPIOA_BASE + 0x10))

// GPIOB
#define GPIOB_BASE 0x40010C00
#define GPIOB_CRL (*(volatile unsigned long *) (GPIOB_BASE + 0x00))
#define GPIOB_CRH (*(volatile unsigned long *) (GPIOB_BASE + 0x04))
#define GPIOB_IDR (*(volatile unsigned long *) (GPIOB_BASE + 0x08))
#define GPIOB_ODR (*(volatile unsigned long *) (GPIOB_BASE + 0x0C))
#define GPIOB_BSRR (*(volatile unsigned long *) (GPIOB_BASE + 0x10))

// GPIOC
#define GPIOC_BASE 0x40011000
#define GPIOC_CRL (*(volatile unsigned long *) (GPIOC_BASE + 0x00))
#define GPIOC_CRH (*(volatile unsigned long *) (GPIOC_BASE + 0x04))
#define GPIOC_IDR (*(volatile unsigned long *) (GPIOC_BASE + 0x08))
#define GPIOC_ODR (*(volatile unsigned long *) (GPIOC_BASE + 0x0C))
#define GPIOC_BSRR (*(volatile unsigned long *) (GPIOC_BASE + 0x10))

// ---------------------------------------
// 				U(S)ART
// ---------------------------------------
// USART1
#define USART1_BASE 0x40013800
#define USART1_SR (*(volatile unsigned long *) (USART1_BASE + 0x00))
#define USART1_DR (*(volatile unsigned long *) (USART1_BASE + 0x04))
#define USART1_BRR (*(volatile unsigned long *) (USART1_BASE + 0x08))
#define USART1_CR1 (*(volatile unsigned long *) (USART1_BASE + 0x0C))
#define USART1_CR2 (*(volatile unsigned long *) (USART1_BASE + 0x10))
#define USART1_CR3 (*(volatile unsigned long *) (USART1_BASE + 0x14))
#define USART1_GTPR (*(volatile unsigned long *) (USART1_BASE + 0x18))

// USART2
#define USART2_BASE 0x40004400
#define USART2_SR (*(volatile unsigned long *) (USART2_BASE + 0x00))
#define USART2_DR (*(volatile unsigned long *) (USART2_BASE + 0x04))
#define USART2_BRR (*(volatile unsigned long *) (USART2_BASE + 0x08))
#define USART2_CR1 (*(volatile unsigned long *) (USART2_BASE + 0x0C))
#define USART2_CR2 (*(volatile unsigned long *) (USART2_BASE + 0x10))
#define USART2_CR3 (*(volatile unsigned long *) (USART2_BASE + 0x14))
#define USART2_GTPR (*(volatile unsigned long *) (USART2_BASE + 0x18))

// USART3
#define USART3_BASE 0x40004800
#define USART3_SR (*(volatile unsigned long *) (USART3_BASE + 0x00))
#define USART3_DR (*(volatile unsigned long *) (USART3_BASE + 0x04))
#define USART3_BRR (*(volatile unsigned long *) (USART3_BASE + 0x08))
#define USART3_CR1 (*(volatile unsigned long *) (USART3_BASE + 0x0C))
#define USART3_CR2 (*(volatile unsigned long *) (USART3_BASE + 0x10))
#define USART3_CR3 (*(volatile unsigned long *) (USART3_BASE + 0x14))
#define USART3_GTPR (*(volatile unsigned long *) (USART3_BASE + 0x18))

// UART4
#define UART4_BASE 0x40004C00
#define UART4_SR (*(volatile unsigned long *) (UART4_BASE + 0x00))
#define UART4_DR (*(volatile unsigned long *) (UART4_BASE + 0x04))
#define UART4_BRR (*(volatile unsigned long *) (UART4_BASE + 0x08))
#define UART4_CR1 (*(volatile unsigned long *) (UART4_BASE + 0x0C))
#define UART4_CR2 (*(volatile unsigned long *) (UART4_BASE + 0x10))
#define UART4_CR3 (*(volatile unsigned long *) (UART4_BASE + 0x14))
#define UART4_GTPR (*(volatile unsigned long *) (UART4_BASE + 0x18))

// UART5
#define UART5_BASE 0x40005000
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
#define SPI1_BASE 0x40013000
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
#define SPI2_BASE 0x40003800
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
#define SPI3_BASE 0x40003C00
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
#define I2C1_BASE 0x40005400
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
#define I2C2_BASE 0x40005800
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
#define TIM1_BASE 0x40012C00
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
#define TIM2_BASE 0x40000000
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
#define TIM3_BASE 0x40000400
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
#define TIM4_BASE 0x40000800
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

// ---------------------------------------
// 				SysTick TIM
// ---------------------------------------
#define STK_BASE 0xE000E010
#define STK_CTRL (*(volatile unsigned long *) (STK_BASE + 0x00))
#define STK_VAL (*(volatile unsigned long *) (STK_BASE + 0x08))
#define STK_LOAD (*(volatile unsigned long *) (STK_BASE + 0x04))

#endif
