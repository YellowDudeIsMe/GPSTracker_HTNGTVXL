#ifndef STM32F103C8T6_SPI_H
#define STM32F103C8T6_SPI_H

#include "stm32f103c8t6_registers.h"
#include "stm32f103c8t6_macros.h"
#include "nvic.h"
#define ENABLE_SPI1_Interrupt_TXEIE (SET_BIT(SPI1_CR2,7))
#define DISABLE_SPI1_Interrupt_TXEIE (CLR_BIT(SPI1_CR2,7))
#define ENABLE_SPI1_Interrupt_RXNEIE (SET_BIT(SPI1_CR2,6))
#define DISABLE_SPI1_Interrupt_RXNEIE (CLR_BIT(SPI1_CR2,6))

#define TXE_SPI1 (GET_BIT(SPI1_SR,1))
#define RXNE_SPI1 (GET_BIT(SPI1_SR,0))
#define TXEIE_SPI1 (GET_BIT(SPI1_CR2,7))
#define RXNEIE_SPI1 (GET_BIT(SPI1_CR2,6))

#define CS_HIGH GPIOA_BSRR = (1 << 4);
#define CS_LOW GPIOA_BSRR = (1 << 4+16);


typedef enum {
	SPI_SlaveRole = 0U,
	SPI_MasterRole = 1U
} SPI_role;

typedef struct{
	unsigned char mode;
	SPI_role role;
	unsigned char dataframe;
	unsigned char baudrate;
} SPI_config;
extern volatile unsigned char *spi_tx_buf;
extern volatile unsigned int spi_tx_len;
extern volatile unsigned int spi_tx_count;

extern volatile unsigned char *spi_rx_buf;
extern volatile unsigned int spi_rx_len;
extern volatile unsigned int spi_rx_count;
void SPI1_Init(SPI_config *tmp);
unsigned char SPI_Transmit_Receive(unsigned char data);

void SPI1_Interrupt_Config();
void SPI1_IRQHandler (void);
void REMAP_SPI1();

#endif
