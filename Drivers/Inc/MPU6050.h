#ifndef __MPU6050_H__
#define __MPU6050_H__
#include <stdint.h>
void MPU6050_Init(void);
void MPU6050_Read_ACCEL(int16_t *AccX,int16_t *AccY,int16_t *AccZ);
void MPU6050_Read_GYRO(int16_t *GyroX,int16_t *GyroY,int16_t *GyroZ);
#endif
