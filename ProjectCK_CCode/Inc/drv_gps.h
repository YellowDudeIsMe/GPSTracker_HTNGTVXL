#ifndef DRV_GPS_H_
#define DRV_GPS_H_

#include "cstring_helper.h"

typedef struct {
	float latitude;
	float longtitude;
} GPS_LocationStruct;

GPS_LocationStruct GPS_ConvertNMEA2Location(const unsigned char* NMEAMessageBuffer);

#endif /* DRV_GPS_H_ */
