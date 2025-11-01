/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "tim.h"
#include "gpio.h"
#include "u8g2.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32_u8g2.h"
#include "test.h"
#include <stdio.h>
void manual_slide_horizontal(u8g2_t *u8g2, const char *text);
void manual_slide_vertical(u8g2_t *u8g2, const char *text);
void manual_dynamic_image(u8g2_t *u8g2);
// 帧1：睁眼
const uint8_t frame_open[] = {
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x3C,0x42,0x99,0x85,0x42,0x3C,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
  // ... 省略中间数据（共32x32/8=128字节）
};

// 帧2：半睁眼
const uint8_t frame_half[] = {
 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x3C,0x42,0x99,0x5A,0x42,0x3C,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
  // ... 省略中间数据
};

// 帧3：闭眼
const uint8_t frame_close[] = {
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x3C,0x42,0x90,0x85,0x42,0x3C,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
  // ... 省略中间数据
};
u8g2_t u8g2;
/*USER CODE END Includes */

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
  MX_I2C2_Init();
  MX_TIM1_Init();
	MX_GPIO_Init();
  /* USER CODE BEGIN 2 */
  u8g2_t u8g2;
  u8g2Init(&u8g2);	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

       u8g2_FirstPage(&u8g2);
       do
       {
				draw(&u8g2);
				 
  // 1. 左右滑动显示学号姓名
  manual_slide_horizontal(&u8g2, "632307030222");
  HAL_Delay(500);  // 停留0.5秒
  
  // 2. 上下滑动显示标语
  manual_slide_vertical(&u8g2, "632307030222");
  HAL_Delay(500);
				 u8g2DrawTest(&u8g2);
				
       } while (u8g2_NextPage(&u8g2));		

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
// 1. 左右滑动显示
void manual_slide_horizontal(u8g2_t *u8g2, const char *text) {
  int16_t x_pos = 128;  // 起始位置：屏幕右侧外（128是屏幕宽度）
  while (x_pos > -128) {  // 结束位置：文字完全滑出左侧
    u8g2_ClearBuffer(u8g2);  // 清空上一帧
    // 绘制文字（x坐标随循环减小，实现左移）
    u8g2_DrawStrX2(u8g2, x_pos, 32, text);  // y=32居中显示
    u8g2_SendBuffer(u8g2);  // 刷新显示
    x_pos -= 2;  // 每次左移2像素（值越小滑动越慢）
    HAL_Delay(30);  // 控制速度（值越大越慢）
  }
}

// 2. 上下滑动显示
void manual_slide_vertical(u8g2_t *u8g2, const char *text) {
  int16_t y_pos = 64;  // 起始位置：屏幕下方外（64是屏幕高度）
  while (y_pos > -16) {  // 结束位置：文字完全滑出上方
    u8g2_ClearBuffer(u8g2);
    u8g2_DrawStrX2(u8g2, 10, y_pos, text);  // x=10左右居中
    u8g2_SendBuffer(u8g2);
    y_pos -= 2;  // 每次上移2像素
    HAL_Delay(30);
  }
}
void manual_dynamic_image(u8g2_t *u8g2) {
  // 帧数组（和你显示单张图片的数组格式一致）
  const uint8_t *frames[] = {frame_open, frame_half, frame_close};
  uint8_t frame_index = 0;  // 当前帧索引
  
  while (1) {
    u8g2_ClearBuffer(u8g2);  // 清空上一帧
    // 显示当前帧（x=48,y=16：在128x64屏幕中居中）
    u8g2_DrawXBMP(u8g2, 48, 16, 32, 32, frames[frame_index]);
    u8g2_SendBuffer(u8g2);  // 刷新显示
    
    // 切换到下一帧（循环往复）
    frame_index = (frame_index + 1) % 3;
    HAL_Delay(200);  // 每200ms切换一帧（控制动画速度）
  }
}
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
