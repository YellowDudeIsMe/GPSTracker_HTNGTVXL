#include "drv_gps.h"

GPS_LocationStruct GPS_ConvertNMEA2Location(const unsigned char* NMEAMessageBuffer) {
	GPS_LocationStruct returnLocation = {0.0, 0.0};
	unsigned char coorStr[12], coorDecimalStr[12], isPositive, *dotPos;

	NMEAMessageBuffer = strstr(NMEAMessageBuffer, "GPGGA,"); // jump to the identifier
	if (*NMEAMessageBuffer == '\0') return returnLocation;
	NMEAMessageBuffer += 6;
	NMEAMessageBuffer = strstr(NMEAMessageBuffer, ",");
	NMEAMessageBuffer++;

	// extract the latitude
	strset(coorStr, '\0', 12);
	strset(coorDecimalStr, '\0', 12);
	memcpy(coorStr, NMEAMessageBuffer, sizeof(unsigned char) * (strstr(NMEAMessageBuffer, ",") - NMEAMessageBuffer));

	NMEAMessageBuffer = strstr(NMEAMessageBuffer, ",");
	NMEAMessageBuffer++;
	isPositive = *NMEAMessageBuffer == 'N' ? 1 : 0;

	// process the latitude
	dotPos = strstr(coorStr, '.');
	strcpy(coorDecimalStr, dotPos - 2);
	dotPos[-2] = '\0';
	returnLocation.latitude = str2uint(coorStr) + str2float(coorDecimalStr) / 60.0;
	returnLocation.latitude = isPositive ? returnLocation.latitude : -returnLocation.latitude;

	NMEAMessageBuffer = strstr(NMEAMessageBuffer, ",");
	NMEAMessageBuffer++;

	// extract the longtitude
	strset(coorStr, '\0', 12);
	strset(coorDecimalStr, '\0', 12);
	memcpy(coorStr, NMEAMessageBuffer, sizeof(unsigned char) * (strstr(NMEAMessageBuffer, ",") - NMEAMessageBuffer));

	NMEAMessageBuffer = strstr(NMEAMessageBuffer, ",");
	NMEAMessageBuffer++;
	isPositive = *NMEAMessageBuffer == 'E' ? 1 : 0;

	// process the latitude
	dotPos = strstr(coorStr, '.');
	strcpy(coorDecimalStr, dotPos - 2);
	dotPos[-2] = '\0';
	returnLocation.longtitude = str2uint(coorStr) + str2float(coorDecimalStr) / 60.0;
	returnLocation.longtitude = isPositive ? returnLocation.longtitude : -returnLocation.longtitude;

	return returnLocation;
};
