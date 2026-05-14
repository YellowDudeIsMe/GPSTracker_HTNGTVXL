/*
 * drv_imu.c
 *
 *  Created on: Apr 24, 2026
 *      Author: Duy
 */

#include "drv_imu.h"

unsigned char raw_data[14];
short acc_x, acc_y, acc_z;
short gyro_x, gyro_y, gyro_z;
float angle_x = 0.0f, angle_y = 0.0f, angle_z = 0.0f;
float start_ms, end_ms, dt;
short gyro_z_offset = 0;
short total_bias = 0;

unsigned char collisionCnt;

void IMU_Init(IMU_DataStruct* IMUData, I2C_Config* myI2C)
{
	Master_Transmit(MPU6050_ADDR, 0x6B, 0x00);
	Master_Transmit(MPU6050_ADDR, 0x19, 0x00);
	Master_Transmit(MPU6050_ADDR, 0x1A, 0x00);
	Master_Transmit(MPU6050_ADDR, 0x1B, 0x18);
	Master_Transmit(MPU6050_ADDR, 0x1C, 0x08);

	// Delay to guarantee configuration
    for (unsigned long i = 0; i < 2000; i++)
    {
        asm("nop");
    }

	long int sum = 0;
	short prev = 0;
	const long int num_samples = 100;

	for (int i = 0; i < num_samples; i++) {
			while (IMU_ReceiveIMUData(IMUData, myI2C));
			sum += (long int)(gyro_z - prev);
			prev = gyro_z;
	}

	gyro_z_offset = sum;
}

unsigned char IMU_ReceiveIMUData(IMU_DataStruct* IMUData, I2C_Config* myI2C) {
    if (SysTick_current_ms - start_ms >= 10) {
    	end_ms = SysTick_current_ms;

    	Master_Receive(MPU6050_ADDR, 0x3B, raw_data, 14);

    	dt = end_ms - start_ms;
    	start_ms = SysTick_current_ms;

        acc_x  = (raw_data[0] << 8) | raw_data[1];
        acc_y  = (raw_data[2] << 8) | raw_data[3];
        acc_z  = (raw_data[4] << 8) | raw_data[5];
        gyro_x = (raw_data[8] << 8) | raw_data[9];
        gyro_y = (raw_data[10] << 8) | raw_data[11];
        gyro_z = (raw_data[12] << 8) | raw_data[13];

        angle_y = atan2_deg((float)acc_x, sqrt((float)acc_y * acc_y + (float)acc_z * acc_z));
        angle_x = atan2_deg((float)acc_y, sqrt((float)acc_x * acc_x + (float)acc_z * acc_z));
        angle_z += ((float)(gyro_z - gyro_z_offset) / 16.4f) * dt / 1000.0;

        float ax_b = ((float)acc_x / 8192.0f);
        float ay_b = ((float)acc_y / 8192.0f);
        float az_b = ((float)acc_z / 8192.0f);

        float acc;
        acc = ax_b * ax_b + ay_b * ay_b + az_b * az_b;

        if (acc > 36.0f) collisionCnt++;

        IMU_UpdateKinematics(IMUData);

        return 0;
    } else return 1;
}

void IMU_UpdateKinematics(IMU_DataStruct* imu) {
    // 1. Convert degrees to radians for math.h functions
    float rad_x = angle_x * (PI / 180.0f); // Roll
    float rad_y = angle_y * (PI / 180.0f); // Pitch
    float rad_z = angle_z * (PI / 180.0f); // Yaw

    // Pre-calculate sines and cosines
    float cx = cos(rad_x);
    float sx = sin(rad_x);
    float cy = cos(rad_y);
    float sy = sin(rad_y);
    float cz = cos(rad_z);
    float sz = sin(rad_z);

    // 2. Convert Body Frame accel to m/s^2
    float ax_b = ((float)acc_x / 8192.0f) * GRAVITY;
    float ay_b = ((float)acc_y / 8192.0f) * GRAVITY;
    float az_b = ((float)acc_z / 8192.0f) * GRAVITY;

    // 3. Apply the 3x3 Rotation Matrix (Body to Inertial)
    imu->acceleration.x = ax_b*(cy*cz) + ay_b*(sx*sy*cz - cx*sz) + az_b*(cx*sy*cz + sx*sz);
    imu->acceleration.y = ax_b*(cy*sz) + ay_b*(sx*sy*sz + cx*cz) + az_b*(cx*sy*sz - sx*cz);
    imu->acceleration.z = ax_b*(-sy)   + ay_b*(sx*cy)            + az_b*(cx*cy);

    // 4. Remove Earth's Gravity from the Inertial Z-axis
    imu->acceleration.z += GRAVITY;

    // 5. Update Velocity (v = v + a*dt)
    imu->velocity.x += imu->acceleration.x * dt;
    imu->velocity.y += imu->acceleration.y * dt;
    imu->velocity.z += imu->acceleration.z * dt;

    // 6. Update Position (p = p + v*dt)
    // You can also add the + 0.5*a*dt^2 term, but for high sample rates (small dt),
    // it approaches zero so quickly it is often omitted to save CPU cycles.
    imu->position.x += imu->velocity.x * dt + 0.5f * imu->acceleration.x * dt * dt;
    imu->position.y += imu->velocity.y * dt + 0.5f * imu->acceleration.y * dt * dt;
    imu->position.z += imu->velocity.z * dt + 0.5f * imu->acceleration.z * dt * dt;
}
