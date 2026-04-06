#ifndef STM32F103C8T6_SPI_H
#define STM32F103C8T6_SPI_H

#include "stm32f103c8t6_registers.h"
#include "stm32f103c8t6_macros.h"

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

#endif
