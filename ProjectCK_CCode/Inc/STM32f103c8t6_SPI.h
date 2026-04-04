#include <stm32f103c8t6_registers.h>
#include <stm32f103c8t6_macros.h>

#ifndef STM32F103C8T6_SPI_H
#define STM32F103C8T6_SPI_H

typedef struct{
	unsigned char mode;
	unsigned char role ;
	unsigned char dataframe;
	unsigned char baudrate;
}SPI_config;
void SPI1_Init(SPI_config *tmp ) {

 SET_BIT(RCC_APB2ENR, 12); // set CLK
 SET_BIT(SPI_CR1, 6); // enable SPI
 // Chonj mode
 if(tmp->mode == 0)
	 {CLR_BIT(SPI_CR1,0);
	 CLR_BIT(SPI_CR1,1);}

 else if (tmp-->mode == 1) {
	 SET_BIT(SPI_CR1, 0);
	 CLR_BIT(SPI_CR1, 1);
 }
 else if (tmp-->mode == 2)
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
 if(tmp-->role == 0)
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
	 switch(baurate)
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
 if(tmp-->dataframe == 8) CLR_BIT(SPI1_CR1, 11);
 else SET_BIT(SPI1_CR1, 11);

}
unsigned char SPI_Transmit_Receive(unsigned char data)
{
	while (GET_BIT(SPI1_SR, 1) == 0);
	SPI1_DR = data;

	while (GET_BIT(SPI1_SR, 0) != 1);

	return (unsigned char*)SPI1_DR;
}

#endif
