#include "MPU6050.h"
#include "sensor_task.h"
int16_t Ax,Ay,Az,Gx,Gy,Gz;
void Sensor_Init(void)
{
    MPU6050_Init();
}
void Sensor_ReadData(void)
{
    MPU6050_Read_ACCEL(&Ax, &Ay, &Az);
    MPU6050_Read_GYRO(&Gx, &Gy, &Gz);
}