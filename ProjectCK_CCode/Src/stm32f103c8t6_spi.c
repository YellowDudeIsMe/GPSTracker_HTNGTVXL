<<<<<<< Updated upstream:ProjectCK_CCode/Src/stm32f103c8t6_spi.c
#include "stm32f103c8t6_spi.h"

=======
#ifndef STM32F103C8T6_SPI_H
#define STM32F103C8T6_SPI_H

#include <stm32f103c8t6_registers.h>
#include <stm32f103c8t6_macros.h>


#define ENABLE_SPI_Interrupt_TX (SET_BIT(SPI_CR2,7))
#define ENABLE_SPI_Interrupt_RX (SET_BIT(SPI_CR2,6))


typedef struct{
	unsigned char mode;
	unsigned char role ;
	unsigned char dataframe;
	unsigned char baudrate;
}SPI_config;
>>>>>>> Stashed changes:ProjectCK_CCode/Inc/STM32f103c8t6_SPI.h
void SPI1_Init(SPI_config *tmp ) {

 SET_BIT(RCC_APB2ENR, 12); // set CLK
 SET_BIT(SPI1_CR1, 6); // enable SPI
 // Chonj mode
 if(0 == tmp->mode)
	 {CLR_BIT(SPI1_CR1,0);
	 CLR_BIT(SPI1_CR1,1);}

 else if (1 == tmp->mode) {
	 SET_BIT(SPI1_CR1, 0);
	 CLR_BIT(SPI1_CR1, 1);
 }
 else if (2 == tmp->mode)
	 {
	 CLR_BIT(SPI1_CR1, 0);
	 SET_BIT(SPI1_CR1, 1);
	 }
 else // mode 3
 {
	 SET_BIT(SPI1_CR1, 0);
	 SET_BIT(SPI1_CR1, 1);
 }
 // CHON SLAVE OR MASTER
 // 0 la slave
 // 1 la master
 	 CLR_BIT(SPI1_CR1, 2);
 	 GPIOA_CRL &= ~(0xFFFF000 << 16);
// 0xA = 1010 output mode max speed 2MHz
 if(0 == tmp->role)
	 {
	 GPIOA_CRL |= (0x4U << 16); //NSS slave select PA4
	 GPIOA_CRL |= (0x4U << 20); // SCK PA5
	 GPIOA_CRL |= (0xAU << 24); // MISO PA6
	 GPIOA_CRL |= (0x4U << 28); // MOSI PA7
	 }
 else
{
	 SET_BIT(SPI1_CR1, 2);
	 GPIOA_CRL |= (0xAU << 16); //NSS slave select PA4
	 GPIOA_CRL |= (0xAU << 20); // SCK PA5
	 GPIOA_CRL |= (0x4U << 24); // MISO PA6
	 GPIOA_CRL |= (0xAU << 28); // MOSI PA7
	 switch(tmp->baudrate)
	 {
	 case 2:
		 SPI1_CR1 &= ~(0x7U << 3);
		 break;
	 case 4:
	 		 SPI1_CR1 &= ~(0x6U << 3);
			 break;

	 case 8:
	 		 SPI1_CR1 &= ~(0x5U << 3);
			 break;

	 case 16:
	 		 SPI1_CR1 &= ~(0x4U << 3);
			 break;

	 case 32:
	 		 SPI1_CR1 &= ~(0x3U << 3);
			 break;

	 case 64:
	 		 SPI1_CR1 &= ~(0x2U << 3);
			 break;

	 case 128:
	 		 SPI1_CR1 &= ~(0x1U << 3);
			 break;
// chon f clk / 256
	 default:
	 		 SPI1_CR1 &= ~(0x0U << 3);
			 break;}
	 }
 // Chon dataframe
 if(8== tmp->dataframe) CLR_BIT(SPI1_CR1,11);
 else SET_BIT(SPI1_CR1, 11);

}
unsigned char SPI_Transmit_Receive(unsigned char data)
{
	while (0 == GET_BIT(SPI1_SR, 1));
	SPI1_DR = data;

	while (1 != GET_BIT(SPI1_SR, 0));

	return (unsigned char*)SPI1_DR;
}

