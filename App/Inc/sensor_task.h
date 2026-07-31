#ifndef _SENSOR_TASK_H__
#define _SENSOR_TASK_H__

extern int16_t Ax,Ay,Az,Gx,Gy,Gz;
void Sensor_Init(void);
void Sensor_ReadData(void);
#endif
