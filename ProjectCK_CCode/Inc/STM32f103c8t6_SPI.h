#ifndef STM32F103C8T6_SPI_H
#define STM32F103C8T6_SPI_H

#include "stm32f103c8t6_registers.h"
#include "stm32f103c8t6_macros.h"

#define ENABLE_SPI1_Interrupt_TXEIE (SET_BIT(SPI1_CR2,7))
#define DISABLE_SPI1_Interrupt_TXEIE (CLR_BIT(SPI1_CR2,7))
#define ENABLE_SPI1_Interrupt_RXNEIE (SET_BIT(SPI1_CR2,6))
#define DISABLE_SPI1_Interrupt_RXNEIE (CLR_BIT(SPI1_CR2,6))

#define TXE_SPI1 (GET_BIT(SPI1_SR,1))
#define RXNE_SPI1 (GET_BIT(SPI1_SR,0))
#define TXEIE_SPI1 (GET_BIT(SPI1_CR2,7))
#define RXNEIE_SPI1 (GET_BIT(SPI1_CR2,6))

extern unsigned char data_spi; // bien nay dung de truyen du lieu cho SPI (PHAN INTERRUPT)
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

void SPI1_Init(SPI_config *tmp);
unsigned char SPI_Transmit_Receive(unsigned char data);

void SPI1_Interrupt_Config();
void SPI1_IRQHandler (void);


#endif
