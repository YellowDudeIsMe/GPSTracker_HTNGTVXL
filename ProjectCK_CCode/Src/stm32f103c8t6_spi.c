//<<<<<<< Updated upstream:ProjectCK_CCode/Src/stm32f103c8t6_spi.c
#include "stm32f103c8t6_spi.h"

//=======
//#ifndef STM32F103C8T6_SPI_H
//#define STM32F103C8T6_SPI_H

#include <stm32f103c8t6_registers.h>
#include <stm32f103c8t6_macros.h>


extern unsigned char data_spi; // bien nay dung de truyen du lieu cho SPI (PHAN INTERRUPT)
//>>>>>>> Stashed changes:ProjectCK_CCode/Inc/STM32f103c8t6_SPI.h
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
 	 GPIOA_CRL &= ~(0xFFFF000);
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

	return (unsigned char)SPI1_DR;
}
void SPI1_Interrupt_Cofig()
{
	if(1 == TXE_SPI1) ENABLE_SPI1_Interrupt_TXEIE;

	ENABLE_SPI1_Interrupt_RXNEIE;
}
void SPI1_IRQHandler (void)
{   unsigned int h;
	if(TXE_SPI1 && (1 == TXEIE_SPI1))
	{
	SPI1_DR = data_spi;
	DISABLE_SPI1_Interrupt_TXEIE ;
	}
	if(1 == RXNE_SPI1)
		{ h = SPI1_DR;
		// một cơ chế của SPI , cho phép báo hiệu rằng khi thanh ghi DR được đọc thì bit RXNIE sẽ được set về 0 :)))
		 (void)h;}
}
