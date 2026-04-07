/*
 * module_sd.h
 *
 *  Created on: Apr 7, 2026
 *      Author: thang
 */

#ifndef MODULE_SD_H_
#define MODULE_SD_H_

#define CMD17 17
#define CMD24 24

void SDCard_Read(unsigned char* dataBuffer);

void SDCard_Write();

#endif /* MODULE_SD_H_ */
