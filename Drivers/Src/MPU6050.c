#include "main.h"
#include "MPU6050_Reg.h"
#include "stm32f103xb.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_i2c.h"

extern I2C_HandleTypeDef hi2c2;

#include <stdint.h>

#define MPU6050_Address 0xD0

void MPU6050_Init(void)
{
    HAL_Delay(100); // 👈 必须加！给传感器充足的上电稳定时间
    volatile uint8_t data;
    volatile uint8_t check;
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c2, MPU6050_Address, MPU6050_WHO_AM_I, I2C_MEMADD_SIZE_8BIT, &check, 1, 1000);//读设备id
    if(status != HAL_OK) {
       HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,GPIO_PIN_RESET);
    }
    if(check == 0x70) 
{
    data=0x01;
    HAL_I2C_Mem_Write(&hi2c2, MPU6050_Address,MPU6050_PWR_MGMT_1, I2C_MEMADD_SIZE_8BIT,&data, 1, 1000);//解除睡眠，选择陀螺仪时钟
    data=0x00;
    HAL_I2C_Mem_Write(&hi2c2,MPU6050_Address,MPU6050_PWR_MGMT_2,I2C_MEMADD_SIZE_8BIT,&data,1,1000);//苏醒状态，六轴开机
    data=0x09;
    HAL_I2C_Mem_Write(&hi2c2,MPU6050_Address,MPU6050_SMPLRT_DIV,I2C_MEMADD_SIZE_8BIT,&data,1,1000);//采样分屏，内置1000hz的低通滤波
    data=0x06;
    HAL_I2C_Mem_Write(&hi2c2,MPU6050_Address,MPU6050_CONFIG,I2C_MEMADD_SIZE_8BIT,&data,1,1000);//配置数字低通滤波
    data=0x18;
    HAL_I2C_Mem_Write(&hi2c2,MPU6050_Address,MPU6050_GYRO_CONFIG,I2C_MEMADD_SIZE_8BIT,&data,1,1000);//陀螺仪传感器
    data=0X18;
    HAL_I2C_Mem_Write(&hi2c2, MPU6050_Address, MPU6050_ACCEL_CONFIG, I2C_MEMADD_SIZE_8BIT, &data,1,1000);//加速度传感器
    }  
}
//读取加速度传感器的数据
void MPU6050_Read_ACCEL(int16_t *AccX,int16_t *AccY,int16_t *AccZ)
{
    uint8_t Data[6];
    
    HAL_I2C_Mem_Read(&hi2c2,MPU6050_Address, MPU6050_ACCEL_XOUT_H, I2C_MEMADD_SIZE_8BIT, Data, 6,1000);
    *AccX = (int16_t)(((int16_t)Data[0] << 8) | Data[1]);
    *AccY = (int16_t)(((int16_t)Data[2] << 8) | Data[3]);
    *AccZ = (int16_t)((((int16_t)Data[4] << 8) | Data[5]));
}
void MPU6050_Read_GYRO(int16_t *GyroX,int16_t *GyroY,int16_t *GyroZ)
{
    uint8_t Data[6];
    
    HAL_I2C_Mem_Read(&hi2c2,MPU6050_Address, MPU6050_GYRO_XOUT_H, I2C_MEMADD_SIZE_8BIT, Data, 6,1000);
    *GyroX = (int16_t)(((int16_t)Data[0] << 8) | Data[1]);
    *GyroY = (int16_t)(((int16_t)Data[2] << 8) | Data[3]);
    *GyroZ = (int16_t)(((int16_t)Data[4] << 8) | Data[5]);
}