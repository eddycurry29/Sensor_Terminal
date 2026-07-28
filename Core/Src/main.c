/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "stm32f103xb.h"
#include "stm32f1xx_hal_def.h"
#include "stm32f1xx_hal_tim.h"
#include "stm32f1xx_hal_uart.h"
#include "tim.h"
#include "gpio.h"
#include "oled.h"
#include "MPU6050.h"
#include "usart.h"
#include "spi.h"
#include <stdint.h>
#include <stdio.h>
#include <sys/_intsup.h>
#include "W25Q64.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#define Add 0x000000
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
int16_t Ax,Ay,AZ,Gx,Gy,Gz;
/* Flag set by timer ISR when new sensor read should occur */
volatile uint8_t MPU6050_Flag = 0;
volatile uint16_t CNT=0;
volatile uint8_t CNT_Flag=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim == &htim1)
  {
    MPU6050_Flag = 1;
    CNT++;
    if(CNT==1000)
    {
    CNT_Flag=1;
    CNT=0;
    }
  }
  
}
int _write(int file, char *ptr, int len)
{
  if (file == 1 || file == 2)
  {
    HAL_UART_Transmit(&huart1, (uint8_t *)ptr, len, HAL_MAX_DELAY);
    return len;
  }
  return -1;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
   HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_I2C2_Init();
  MX_TIM1_Init();
  MX_USART1_UART_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
  OLED_Init();
  MPU6050_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  HAL_TIM_Base_Start_IT(&htim1);
  while (1)
  {
    if(MPU6050_Flag==1)
    {
    MPU6050_Flag=0;
    MPU6050_Read_ACCEL(&Ax, &Ay, &AZ);
    MPU6050_Read_GYRO(&Gx, &Gy, &Gz);
    OLED_ShowSignedNum(2,1, Ax, 6);
    OLED_ShowSignedNum(3,1, Ay, 6);
    OLED_ShowSignedNum(4,1, AZ, 6);
    OLED_ShowSignedNum(2,9, Gx, 6);
    OLED_ShowSignedNum(3,9,Gy, 6);
    OLED_ShowSignedNum(4,9, Gz, 6);
    printf("x=%d\n,y=%d\n,z=%d\n", Ax, Ay, AZ);
    printf("x=%d\n,y=%d\n,z=%d\n", Gx, Gy, Gz);
    }
    // 写入
    if(CNT_Flag==1)
    {
    OLED_ShowSignedNum(2,1, CNT, 6);
    uint8_t Data[14];
    Data[0] = Ax & 0xFF;
    Data[1] = (Ax >> 8) & 0xFF;
    Data[2] = Ay & 0xFF;
    Data[3] = (Ay >> 8) & 0xFF;
    Data[4] = AZ & 0xFF;
    Data[5] = (AZ >> 8) & 0xFF;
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
    // 读取
    uint8_t Receive[14];
    Flash_ReadData(Add, Receive, 14); 
    int16_t ax = (int16_t)((Receive[1] << 8)|Receive[0] );
    int16_t ay = (int16_t)((Receive[3] << 8)|Receive[2]);
    int16_t az = (int16_t)((Receive[5] << 8)|Receive[4]);
    int16_t gx = (int16_t)((Receive[7] << 8)|Receive[6]);
    int16_t gy = (int16_t)((Receive[9] << 8)|Receive[8]);
    int16_t gz = (int16_t)((Receive[11] << 8)|Receive[10] );
    OLED_ShowSignedNum(4,9,Receive[12] , 2);
    OLED_ShowSignedNum(3,9, Receive[13], 2);
    if(Receive[12]==0xAA&&Receive[13]==0x55)
    {
      OLED_ShowSignedNum(2,1, ax, 6);
      OLED_ShowSignedNum(3,1, ay, 6);
      OLED_ShowSignedNum(4,1, az, 6);
      OLED_ShowSignedNum(2,9, gx, 6);
      OLED_ShowSignedNum(3,9, gy, 6);
      OLED_ShowSignedNum(4,9, gz, 6);
    }
    CNT_Flag=0;
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
