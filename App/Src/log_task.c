#include <stdint.h>
#include "W25Q64.h"
#include "log_task.h"
#include "sensor_task.h"
#define Add 0x000000

void Log_Write(void)
{
    uint8_t Data[14];
    Data[0] = Ax & 0xFF;
    Data[1] = (Ax >> 8) & 0xFF;
    Data[2] = Ay & 0xFF;
    Data[3] = (Ay >> 8) & 0xFF;
    Data[4] = Az & 0xFF;
    Data[5] = (Az>> 8) & 0xFF;
    Data[6] = Gx & 0xFF;
    Data[7] = (Gx >> 8) & 0xFF;
    Data[8] = Gy & 0xFF;
    Data[9] = (Gy >> 8) & 0xFF;
    Data[10]= Gz & 0xFF;
    Data[11]= (Gz >> 8) & 0xFF;
    Data[12]= 0xAA;
    Data[13]= 0x55;// 校验标志，也可单独放在最后
    Flash_EraseSector(Add);   // 写之前先擦除（重要！）
    Flash_WritePage(Add, Data, 14);
}
Recall_Data Log_Read(void)
{
    Recall_Data Data;
    uint8_t Receive[14];
    Flash_ReadData(Add, Receive, 14); 
    Data.Proof_One = Receive[12];
    Data.Proof_Two = Receive[13];

    /* 先校验，再解析 */
    if (Data.Proof_One == 0xAA && Data.Proof_Two == 0x55)
    {
        Data.AX = (int16_t)((Receive[1] << 8) | Receive[0]);
        Data.AY = (int16_t)((Receive[3] << 8) | Receive[2]);
        Data.AZ = (int16_t)((Receive[5] << 8) | Receive[4]);
        Data.GX = (int16_t)((Receive[7] << 8) | Receive[6]);
        Data.GY = (int16_t)((Receive[9] << 8) | Receive[8]);
        Data.GZ = (int16_t)((Receive[11] << 8) | Receive[10]);
    }
    else
    {
        Data.AX = Data.AY = Data.AZ = 0;
        Data.GX = Data.GY = Data.GZ = 0;
    }
    return Data;
}