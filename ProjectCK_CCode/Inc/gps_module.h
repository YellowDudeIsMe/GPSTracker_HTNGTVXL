#ifndef GPS_MODULE_H_
#define GPS_MODULE_H_

typedef struct {
	double latitude;
	double longtitude;
} GPS_Location;

void GPS_ConvertNMEA2Location(char*);

#endif /* GPS_MODULE_H_ */
