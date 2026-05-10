#ifndef DRV_GPS_H_
#define DRV_GPS_H_

#include "cstring_helper.h"
#include "mcu_uart.h"

typedef enum {
	GPS_QUALITY_INVALID = 0U,
	GPS_QUALITY_STD_GNSS_FIX = 1U,
	GPS_QUALITY_DIF_GNSS_FIX = 2U
} GPS_FixQuality;

typedef enum {
	GPS_NO_ERROR = 0U,
	GPS_ERROR_TIME = 1U << 0U,
	GPS_ERROR_2D_LOCATION = 1U << 1U,
	GPS_ERROR_ALTITUDE = 1U << 2U,
	GPS_ERROR_VELOCITY = 1U << 3U,
	GPS_ERROR_QUALITY = 1U << 4U,
	GPS_ERROR_SATELLITE_CNT = 1U << 5U,
	GPS_ERROR_HDOP = 1U << 6U
} GPS_ErrorFlag;

typedef struct {
	unsigned char YY;
	unsigned char MM;
	unsigned char DD;
	unsigned char hh;
	unsigned char mm;
	unsigned char ss;
} GPS_TimeData;

typedef struct {
	float latitude;
	float longitude;
	float altitude;
	float speedMPS;
	float course;
} GPS_SpatialData;

typedef struct {
	GPS_TimeData time;
	GPS_SpatialData space;
	GPS_FixQuality quality;
	unsigned char satelliteCnt;
	float HDOP;

	GPS_ErrorFlag errorFlag;
} GPS_DataStruct;

typedef struct {
	unsigned char type[6];
	unsigned char* itemPtrArr[24];
	unsigned char itemCnt;
} GPS_NMEASentence;

static unsigned int sentenceTrackerBitmask;
static const unsigned char SENTENCE_TYPE_ARR[9][6] = {
			"GNGGA",
			"GNGLL",
			"GNGSA",
			"GPGSV",
			"BDGSV",
			"GNRMC",
			"GNVTG",
			"GNZDA",
			"GPTXT"
};

unsigned char* GPS_GetNMEASentence(const unsigned char* NMEAMessageBuffer, GPS_NMEASentence* NMEASentence);
unsigned char GPS_CopyItem2Buffer(const unsigned char* itemPtr, unsigned char* buffer);
unsigned char GPS_UpdateNMEASentenceTracker(GPS_NMEASentence* NMEASentence);

void GPS_ConvertBuffer2Time(const unsigned char buffer[2][16], GPS_DataStruct* GPSData);
void GPS_ConvertBuffer2Space(const unsigned char buffer[7][16], GPS_DataStruct* GPSData);
void GPS_ConvertBuffer2Meta(const unsigned char buffer[3][4], GPS_DataStruct* GPSData);

void GPS_UpdateDataFromNMEAMessage(GPS_NMEASentence* NMEAMessage, unsigned char sentenceCnt, GPS_DataStruct* GPSData);

void GPS_Init(GPS_NMEASentence* sentenceArr, unsigned char** NMEABufferArr, UART_Config *myUART);
void GPS_ReceiveGPSData(GPS_NMEASentence* sentenceArr, unsigned char** NMEABufferArr, unsigned char bufferLen, GPS_DataStruct* GPSData, UART_Config *myUART);

#endif /* DRV_GPS_H_ */
