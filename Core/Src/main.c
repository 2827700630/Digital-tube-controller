/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2024 STMicroelectronics.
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
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "rtc.h"
#include "spi.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "segment_display.h"
#include "string.h"
#include "stdlib.h"
#include "nongli.h"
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

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_DMA_Init();
  MX_SPI1_Init();
  MX_I2C1_Init();
  MX_ADC1_Init();
  MX_USART2_UART_Init();
  MX_USART6_UART_Init();
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */
  uint16_t ADCresult; // ADC原始数据
  HAL_ADC_Start_DMA(&hadc1, (uint32_t *)&ADCresult, 1);
  int temperature = 0;
  RTC_TimeTypeDef sTime = {0}; // 时间
  RTC_DateTypeDef sDate = {0}; // 日期
  // RTC选bin格式更方便。掉电走时需要安装备用电池，开启低速晶体振荡器（LSE）并在时钟树中把RTC切换为外部低速晶振（默认是高速晶振，断电不会走时），还要将rtc.c里添加一个return,具体如下。
  /* USER CODE BEGIN Check_RTC_BKUP */
  // 在下面return，每次上电时就不会重新设置时间了，就可以做到时间保持
  // return;
  /* USER CODE END Check_RTC_BKUP */

  int digit[10] = {0};      // 用于存放拆分数字
  int shownumber[23] = {0}; // 数码管显示数字
  shownumber[1] = 2;
  shownumber[2] = 0;
  lunar_t lunar;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN); // 获取时间和日期
    HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
    temperature = (ADCresult * 3.3 / 4095 - 0.76) / 0.0025 + 25; // 计算温度

    // 将年份拆成数字
    splitNumber(sDate.Year, digit);
    if (sDate.Year < 10) // 不满10在第一个数码管显示0
    {
      shownumber[3] = 0;
      shownumber[4] = digit[0];
    }
    else
    {
      shownumber[3] = digit[0];
      shownumber[4] = digit[1];
    }
    // 将月拆成数字
    splitNumber(sDate.Month, digit);
    if (sDate.Month < 10) // 不满10在第一个数码管不显示
    {
      shownumber[5] = 10;
      shownumber[6] = digit[0];
    }
    else
    {
      shownumber[5] = digit[0];
      shownumber[6] = digit[1];
    }
    // 将日拆成数字
    splitNumber(sDate.Date, digit);
    if (sDate.Date < 10)
    {
      shownumber[15] = 10;
      shownumber[16] = digit[0];
    }
    else
    {
      shownumber[15] = digit[0];
      shownumber[16] = digit[1];
    }
    // 将小时拆成数字
    splitNumber(sTime.Hours, digit);
    if (sTime.Hours < 10)
    {
      shownumber[9] = 10;
      shownumber[10] = digit[0];
    }
    else
    {
      shownumber[9] = digit[0];
      shownumber[10] = digit[1];
    }
    // 将分钟拆成数字
    splitNumber(sTime.Minutes, digit);
    if (sTime.Minutes < 10)
    {
      shownumber[11] = 10;
      shownumber[12] = digit[0];
    }
    else
    {
      shownumber[11] = digit[0];
      shownumber[12] = digit[1];
    }
    // 将秒拆成数字
    splitNumber(sTime.Seconds, digit);
    if (sTime.Seconds < 10)
    {
      shownumber[13] = 10;
      shownumber[14] = digit[0];
    }
    else
    {
      shownumber[13] = digit[0];
      shownumber[14] = digit[1];
    }
    // 星期
    splitNumber(sDate.WeekDay, digit);
    shownumber[19] = 10;
    shownumber[20] = digit[0];
    // 温度
    splitNumber(temperature, digit);
    if (temperature < 10)
    {
      shownumber[17] = 10;
      shownumber[18] = digit[0];
    }
    else
    {
      shownumber[17] = digit[0];
      shownumber[18] = digit[1];
    }
    nongli(sDate.Year + 2000, sDate.Month, sDate.Date, &lunar); // 计算农历
    splitNumber(lunar.month, digit);                            // 将农历月份拆成数字
    if (lunar.month < 10)
    {
      shownumber[7] = 10;
      shownumber[8] = digit[0];
    }
    else
    {
      shownumber[7] = digit[0];
      shownumber[8] = digit[1];
    }
    splitNumber(lunar.day, digit); // 将农历日拆成数字
    if (lunar.day < 10)
    {
      shownumber[21] = 10;
      shownumber[22] = digit[0];
    }
    else
    {
      shownumber[21] = digit[0];
      shownumber[22] = digit[1];
    }
    for (int i = 1; i <= 22; i++) // 显示
    {
      display_digit_on_channel(i, shownumber[i], 1);
      // HAL_Delay(1);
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 84;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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

#ifdef  USE_FULL_ASSERT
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
