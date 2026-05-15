/*
 * drv_accelerometer.h
 *
 *  Created on: Apr 24, 2026
 *      Author: Duy
 */

#ifndef DRV_IMU_H_
#define DRV_IMU_H_

#include "mcu_I2C.h"
#include "mcu_stk.h"
#include "util_math.h"

#define MPU6050_ADDR 0x68
#define GRAVITY 9.81f

typedef struct {
	float x;
	float y;
	float z;
} IMU_Acceleration;

typedef struct {
	float x;
	float y;
	float z;
} IMU_Velocity;

typedef struct {
	float x;
	float y;
	float z;
} IMU_Position;

typedef struct {
	IMU_Acceleration acceleration;
	IMU_Velocity velocity;
	IMU_Position position;
} IMU_DataStruct;

void IMU_Init(IMU_DataStruct* IMUData, I2C_Config* myI2C);
char IMU_HasCollision(IMU_DataStruct* imu);
unsigned char IMU_ReceiveIMUData(IMU_DataStruct* IMUData, I2C_Config* myI2C);
void IMU_UpdateKinematics(IMU_DataStruct* imu);

#endif /* DRV_IMU_H_ */
