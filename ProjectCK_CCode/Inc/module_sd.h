/*
 * module_sd.h
 *
 *  Created on: Apr 7, 2026
 *      Author: thang
 */

#ifndef MODULE_SD_H_
#define MODULE_SD_H_
#include "stm32f103c8t6_macros.h"
#include "stm32f103c8t6_SPI.h"

// 5 tap lenh chinh
#define CMD0	0 	//Reset the SD
#define CMD8	8	//Kiem tra dien ap 3.3V
#define CMD24	24	//Ghi 1 khoi 512byte vao the
#define CMD55	55	//Ho tro lenh ACMD41
#define ACMD41	41	//Khoi tao bo nho Flash
#define CMD17 17
#define CMD24 24

#define CS_LOW()  (GPIOA_BSRR = (1 << 20)) // Reset PA4 (Kéo xuống 0)
#define CS_HIGH() (GPIOA_BSRR = (1 << 4))  // Set PA4 (Kéo lên 1)

//unsigned char SPI_Transmit_Receive(unsigned char data); //Dung de chuyen data
unsigned char SD_SendCommand(unsigned char cmd, unsigned int arg, unsigned char crc); //Dong goi lenh (CMD0/8/55, ACMD41)
unsigned char SD_Init(void);//Khoi tao SD
//unsigned char SD_WriteSector(unsigned int sector, unsigned char *buffer);//Ghi data (CMD24)


unsigned char SDCard_ReadSingleBlock(unsigned int dataAddress, unsigned char* dataBuffer);
unsigned char SD_WriteSingleBlock(unsigned int dataAddress, unsigned char* dataBuffer);

#endif /* MODULE_SD_H_ */
