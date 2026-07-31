#ifndef _LOG_TASK_H__
#define _LOG_TASK_H__


#include <stdint.h>
typedef struct
{
    float AX;
    float AY;
    float AZ;
    float GX;
    float GY;
    float GZ;
    uint8_t Proof_One;
    uint8_t Proof_Two;
}Recall_Data;
void Log_Write(void);
Recall_Data Log_Read(void);

#endif
