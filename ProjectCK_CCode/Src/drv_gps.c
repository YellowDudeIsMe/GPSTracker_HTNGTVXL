#include "drv_gps.h"

GPS_LocationStruct GPS_ConvertNMEA2Location(const unsigned char* NMEAMessageBuffer) {
	GPS_LocationStruct returnLocation = {0.0, 0.0};
	unsigned char coorStr[12], coorDecimalStr[12], isPositive, *dotPos, *tmpPointer;

	NMEAMessageBuffer = strstr(NMEAMessageBuffer, "GNGGA,"); // jump to the identifier
	if (*NMEAMessageBuffer == '\0') return returnLocation;
	NMEAMessageBuffer += 6;

	// ---------------------------------------- LATITUDE ----------------------------------------
	// move to the next comma, preparing to extract the longtitude
	NMEAMessageBuffer = strstr(NMEAMessageBuffer, ",");
	if (*NMEAMessageBuffer == '\0') return returnLocation;
	NMEAMessageBuffer++;

	// extract the latitude
	strset(coorStr, '\0', 12);
	strset(coorDecimalStr, '\0', 12);

	tmpPointer = strstr(NMEAMessageBuffer, ",");
	if (*tmpPointer == '\0' || (tmpPointer - NMEAMessageBuffer) > 11) return returnLocation;

	memcpy(coorStr, NMEAMessageBuffer, sizeof(unsigned char) * (tmpPointer - NMEAMessageBuffer));

	NMEAMessageBuffer = tmpPointer;
	if (*NMEAMessageBuffer == '\0') return returnLocation;
	NMEAMessageBuffer++;
	isPositive = *NMEAMessageBuffer == 'N' ? 1 : 0;

	// process the latitude
	dotPos = strstr(coorStr, ".");
	if (*dotPos == '\0') return returnLocation;
	strcpy(coorDecimalStr, dotPos - 2);
	dotPos[-2] = '\0';
	returnLocation.latitude = str2uint(coorStr) + str2float(coorDecimalStr) / 60.0;
	returnLocation.latitude = isPositive ? returnLocation.latitude : -returnLocation.latitude;

	// ---------------------------------------- LONGTITUDE ----------------------------------------
	// move to the next comma, preparing to extract the longtitude
	NMEAMessageBuffer = strstr(NMEAMessageBuffer, ",");
	if (*NMEAMessageBuffer == '\0') return returnLocation;
	NMEAMessageBuffer++;

	// extract the longtitude
	strset(coorStr, '\0', 12);
	strset(coorDecimalStr, '\0', 12);

	tmpPointer = strstr(NMEAMessageBuffer, ",");
	if (*tmpPointer == '\0' || (tmpPointer - NMEAMessageBuffer) > 11) return returnLocation;

	memcpy(coorStr, NMEAMessageBuffer, sizeof(unsigned char) * (tmpPointer - NMEAMessageBuffer));

	NMEAMessageBuffer = tmpPointer;
	if (*NMEAMessageBuffer == '\0') return returnLocation;
	NMEAMessageBuffer++;
	isPositive = *NMEAMessageBuffer == 'E' ? 1 : 0;

	// process the latitude
	dotPos = strstr(coorStr, ".");
	if (*dotPos == '\0') return returnLocation;
	strcpy(coorDecimalStr, dotPos - 2);
	dotPos[-2] = '\0';
	returnLocation.longtitude = str2uint(coorStr) + str2float(coorDecimalStr) / 60.0;
	returnLocation.longtitude = isPositive ? returnLocation.longtitude : -returnLocation.longtitude;

	return returnLocation;
};
