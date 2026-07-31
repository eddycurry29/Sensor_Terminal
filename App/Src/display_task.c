#include "oled.h"
#include "sensor_task.h"



void Display_Init(void)
{
    OLED_Init();
    OLED_Clear();
}
void Display_Progress(void)
{
    OLED_ShowSignedNum(2,1,Ax,6);
    OLED_ShowSignedNum(3,1,Ay,6);
    OLED_ShowSignedNum(4,1,Az,6);
    OLED_ShowSignedNum(2,9,Gx,6);
    OLED_ShowSignedNum(3,9,Gy,6);
    OLED_ShowSignedNum(4,9,Gz,6);
}