/*
 * module_sd.c
 *
 *  Created on: Apr 7, 2026
 *      Author: thang
 */
#include "module_sd.h"

unsigned char SDCard_ReadSingleBlock(unsigned int dataAddress, unsigned char* dataBuffer) {
	unsigned char res;
	unsigned int i;

	res = SD_SendCommand(CMD17, dataAddress, 0x00);
	if (res != 0x00) return res; // error

	do {
	        res = SPI_Transmit_Receive(0xFF); // Pump the clock with 0xFF
	} while (res != 0xFE);

	for (i = 0; i < 512; i++) {
		dataBuffer[i] = SPI_Transmit_Receive(0xFF);
	}

	SPI_Transmit_Receive(0xFF); // receive the CRC
	SPI_Transmit_Receive(0xFF);

	return res;
}

unsigned char SD_WriteSingleBlock(unsigned int dataAddress, unsigned char* dataBuffer) {
	unsigned char res;
	unsigned int i;

	res = SD_SendCommand(CMD24, dataAddress, 0x00);
	if (res != 0x00) return res; // error

	res = SPI_Transmit_Receive(0xFF);
	res = SPI_Transmit_Receive(0xFE);

	for (i = 0; i < 512; i++) {
		SPI_Transmit_Receive(dataBuffer[i]);
	}

	SPI_Transmit_Receive(0xFF); // send the CRC
	SPI_Transmit_Receive(0xFF);


	res = SPI_Transmit_Receive(0xFF);
	if (READ_FIELD(res, 0, 4) == 0b00101) {
		while (!SPI_Transmit_Receive(0xFF));
	}

	return res;
}
