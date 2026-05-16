#include "drv_gps.h"

extern UART_IT_Config UART_IT_Tx[3];
extern UART_IT_Config UART_IT_Rx[3];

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

GPS_NMEASentence sentenceArr[2];
unsigned char NMEABufferArr[2][128];
char bufferLen = 0;

unsigned char* GPS_GetNMEASentence(const unsigned char* NMEAMessageBuffer, GPS_NMEASentence* NMEASentence) {
	// Assume that the buffer points to $
	unsigned char *bufferPtr, *endBufferPtr, itemCnt;
	if (!NMEAMessageBuffer || *NMEAMessageBuffer == "\0") return 0x0;

	NMEAMessageBuffer = strstr(NMEAMessageBuffer, "$");
	if (!NMEAMessageBuffer || *NMEAMessageBuffer == "\0") return 0x0;
	if (*NMEAMessageBuffer == '\n') NMEAMessageBuffer++;
	if (*NMEAMessageBuffer == '$') NMEAMessageBuffer++;
	endBufferPtr = strstr(NMEAMessageBuffer, "\r");

	// TYPE
	strset(NMEASentence->type, '\0', 6);
	memcpy(NMEASentence->type, NMEAMessageBuffer, sizeof(unsigned char) * 5);

	// ITEMS
	bufferPtr = NMEAMessageBuffer;
	itemCnt = 0;
	while (bufferPtr < endBufferPtr) {
		bufferPtr = strstr(bufferPtr, ",");
		NMEASentence->itemPtrArr[itemCnt++] = ++bufferPtr;
	}

	NMEASentence->itemCnt = itemCnt;

	return endBufferPtr + 1;
}

unsigned char GPS_CopyItem2Buffer(const unsigned char* itemPtr, unsigned char* buffer) {
	if (*itemPtr == ',' || *itemPtr == '\r' || *itemPtr == '\0') return 1;
	while (*itemPtr != ',' && *itemPtr != '\r' && *itemPtr != '\0') *buffer++ = *itemPtr++;
	*buffer = '\0';

	return 0;
}

unsigned char GPS_UpdateNMEASentenceTracker(GPS_NMEASentence* NMEASentence) {
	// return 1 upon tracking all sentence types, and then the tracker will be automatically reset
	// return 0 otherwise
	char i;

	for (i = 0; i < 9; i++) {
		if (strcmp(NMEASentence->type, SENTENCE_TYPE_ARR[i]) == 0) {
			sentenceTrackerBitmask |= 1U << i;
		}
	}

	if (sentenceTrackerBitmask ^ 0x1FF) return 0U;
	else {
		sentenceTrackerBitmask = 0U;
		return 1U;
	}
}

void GPS_ConvertBuffer2Time(const unsigned char buffer[2][16], GPS_DataStruct* GPSData) {
	// buffer[0] is the "DDMMYY"
	// buffer[1] is the "hhmmss.sss"

	GPS_TimeData* time = &GPSData->time;
	unsigned char twoDig[4];

	strset(twoDig, '\0', 4);
	memcpy(twoDig, buffer[0] + 0, 2);
	time->DD = str2uint(twoDig);

	strset(twoDig, '\0', 4);
	memcpy(twoDig, buffer[0] + 2, 2);
	time->MM = str2uint(twoDig);

	strset(twoDig, '\0', 4);
	memcpy(twoDig, buffer[0] + 4, 2);
	time->YY = str2uint(twoDig);

	strset(twoDig, '\0', 4);
	memcpy(twoDig, buffer[1] + 0, 2);
	time->hh = str2uint(twoDig);

	strset(twoDig, '\0', 4);
	memcpy(twoDig, buffer[1] + 2, 2);
	time->mm = str2uint(twoDig);

	strset(twoDig, '\0', 4);
	memcpy(twoDig, buffer[1] + 4, 2);
	time->ss = str2uint(twoDig);
}

void GPS_ConvertBuffer2Space(const unsigned char buffer[7][16], GPS_DataStruct* GPSData) {
	// buffer[0] is the raw latitude "dd(d)mm.mmmmm"
	// buffer[1] is N/S
	// buffer[2] is the raw longitude "dd(d)mm.mmmmm"
	// buffer[3] is E/S
	// buffer[4] is altitude
	// buffer[5] is speed over ground (in knots)
	// buffer[6] is course over ground (in degrees)

	GPS_SpatialData* space = &GPSData->space;
	unsigned char coorMantissa[4], coorFraction[9], *dotPos;

	strset(coorMantissa, '\0', 4);
	strset(coorFraction, '\0', 9);
	dotPos = strstr(buffer[0], ".");
	if (*dotPos == '.' && dotPos - 2 > buffer[0] && (buffer[1][0] == 'N' || buffer[1][0] == 'S')) {
		memcpy(coorMantissa, buffer[0], sizeof(unsigned char) * (dotPos - 2 - buffer[0]));
		memcpy(coorFraction, dotPos - 2, sizeof(unsigned char) * 8);

		space->latitude = str2uint(coorMantissa) + str2float(coorFraction) / 60.0;
		space->latitude = buffer[1][0] == 'N' ? space->latitude : -space->latitude;
	} else GPSData->errorFlag &= GPS_ERROR_2D_LOCATION;

	strset(coorMantissa, '\0', 4);
	strset(coorFraction, '\0', 9);
	dotPos = strstr(buffer[2], ".");
	if (*dotPos == '.' && dotPos - 2 > buffer[2] && (buffer[3][0] == 'E' || buffer[3][0] == 'W')) {
		memcpy(coorMantissa, buffer[2], sizeof(unsigned char) * (dotPos - 2 - buffer[2]));
		memcpy(coorFraction, dotPos - 2, sizeof(unsigned char) * 8);

		space->longitude = str2uint(coorMantissa) + str2float(coorFraction) / 60.0;
		space->longitude = buffer[3][0] == 'E' ? space->longitude : -space->longitude;
	} else GPSData->errorFlag &= GPS_ERROR_2D_LOCATION;

	space->altitude = str2float(buffer[4]);
	space->speedMPS = str2float(buffer[5]) * 1.852f / 3.6f;
	space->course = str2float(buffer[6]);

	if (space->course < 0.0f || space->course > 360.0f) GPSData->errorFlag &= GPS_ERROR_VELOCITY;
}

void GPS_ConvertBuffer2Meta(const unsigned char buffer[3][4], GPS_DataStruct* GPSData) {
	// buffer[0] is Fix Quality
	// buffer[1] is Satellite Cnt
	// buffer[2] is HDOP

	GPSData->quality = (GPS_FixQuality) str2uint(buffer[0]);
	GPSData->satelliteCnt = str2uint(buffer[1]);
	GPSData->HDOP = str2float(buffer[2]);
}

void GPS_UpdateDataFromNMEAMessage(GPS_NMEASentence* NMEAMessage, unsigned char sentenceCnt, GPS_DataStruct* GPSData) {
	unsigned char timeBuffer[2][16], spaceBuffer[7][16], metaBuffer[3][4];
	GPS_NMEASentence* NMEASentence;

	strset((unsigned char *)timeBuffer, '\0', 2 * 16);
	strset((unsigned char *)spaceBuffer, '\0', 7 * 16);
	strset((unsigned char *)metaBuffer, '\0', 3 * 4);
	strset((unsigned char *)GPSData, 0U, sizeof(GPS_DataStruct));

	// Looking for GNGGA and GNRMC sentences
	while (sentenceCnt--) {
		NMEASentence = NMEAMessage + sentenceCnt;

		if (strcmp(NMEASentence->type, "GNGGA") == 0) {
			// UTC Time
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[0], timeBuffer[1]))
				GPSData->errorFlag &= GPS_ERROR_TIME;

			// Latitude & Longitude
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[1], spaceBuffer[0]))
				GPSData->errorFlag &= GPS_ERROR_2D_LOCATION;
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[2], spaceBuffer[1]))
				GPSData->errorFlag &= GPS_ERROR_2D_LOCATION;
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[3], spaceBuffer[2]))
				GPSData->errorFlag &= GPS_ERROR_2D_LOCATION;
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[4], spaceBuffer[3]))
				GPSData->errorFlag &= GPS_ERROR_2D_LOCATION;

			// Metadata: Fix Quality, Satellite Cnt, HDOP
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[5], metaBuffer[0]))
				GPSData->errorFlag &= GPS_ERROR_QUALITY;
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[6], metaBuffer[1]))
				GPSData->errorFlag &= GPS_ERROR_SATELLITE_CNT;
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[7], metaBuffer[2]))
				GPSData->errorFlag &= GPS_ERROR_HDOP;

			// Altitude
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[8], spaceBuffer[4]))
				GPSData->errorFlag &= GPS_ERROR_ALTITUDE;
		}

		if (strcmp(NMEASentence->type, "GNRMC") == 0) {
			// UTC Time
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[0], timeBuffer[1]))
				GPSData->errorFlag &= GPS_ERROR_TIME;

			// Latitude & Longitude
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[2], spaceBuffer[0]))
				GPSData->errorFlag &= GPS_ERROR_2D_LOCATION;
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[3], spaceBuffer[1]))
				GPSData->errorFlag &= GPS_ERROR_2D_LOCATION;
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[4], spaceBuffer[2]))
				GPSData->errorFlag &= GPS_ERROR_2D_LOCATION;
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[5], spaceBuffer[3]))
				GPSData->errorFlag &= GPS_ERROR_2D_LOCATION;

			// Velocity: speed & course
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[6], spaceBuffer[5]))
				GPSData->errorFlag &= GPS_ERROR_VELOCITY;
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[7], spaceBuffer[6]))
				GPSData->errorFlag &= GPS_ERROR_VELOCITY;

			// UTC Date
			if (GPS_CopyItem2Buffer(NMEASentence->itemPtrArr[8], timeBuffer[0]))
				GPSData->errorFlag &= GPS_ERROR_TIME;
		}
	}

	// Update the GPSData
	GPS_ConvertBuffer2Time(timeBuffer, GPSData);
	GPS_ConvertBuffer2Space(spaceBuffer, GPSData);
	GPS_ConvertBuffer2Meta(metaBuffer, GPSData);
}

void GPS_Init(UART_Config *myUART) {
	unsigned char *CAS03Command = (unsigned char *)"$PCAS03,1,0,0,0,1,0,0,0*02\r\n";

	UART_Transmit_Buffer_IT(myUART, CAS03Command, 28, '\n');
	UART_Transmit_Buffer_IT(myUART, CAS03Command, 28, '\n');
	UART_Receive_Buffer_IT(myUART, NMEABufferArr[bufferLen], 128, '\r');

};
