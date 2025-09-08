/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "led.h"
#include "key.h"
#include "beep.h"
#include "tim.h"
#include "usart.h"
#include "flash.h"
#include "stm32f1xx_hal_tim.h"

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

/**
 * 以下为ECE实习I作业实现函数，根据需要调用
 */

/** 作业1 用GPIO控制LED发光*/
void HW1_SpmLight(void); // 用寄存器的方式，分别地发射绿光、蓝光
void HW1_MixLight(void); // 用寄存器的方式，控制LED发射黄光、紫光、白光
void HW1_Submit(void); // 选择黄光、紫光、白光的任意一种提交工程压缩包

/** 作业2 按KEY1，控制LED灯在“红光-绿光-蓝光-白光”四种方式之间切换
         按KEY2，控制LED灯熄灭*/
static uint8_t current_mode = 4;  // 0:红,1:绿,2:蓝,3:白,4:熄灭(默认)
static uint8_t mode = 0;//初始状态
void HW2(void);

/**作业3 使用SysTick方法，计时0.25s使蜂鸣器产生n次短鸣+1长鸣，
 *      n=mod(学号末位，5)+1短鸣的时间为0.25s，
 *      长鸣时间为1s，每次鸣响之间间隔1s蜂鸣响起的同时，红色LED灯同时亮起 */
void HW3(void);

void HW4(void) {
  USART1_UART_Init();

  /* 1. 普通发送 */
  UART_SendString("Hello, I'm lamaper! This is UART direct send!\r\n");

  /* 2. Flash 存储一句话 */
  char msg[] = "Hello from Flash + DMA!\r\n";
  Flash_Write(FLASH_PAGE_ADDR, (uint8_t*)msg, strlen(msg)+1);

  /* 3. 读回并用 DMA 发送 */
  char buf[64];
  Flash_Read(FLASH_PAGE_ADDR, (uint8_t*)buf, strlen(msg)+1);
  UART_SendString_DMA(buf);
}
void HW5(void) {
  TIM3_PWM_Init(999, 7);   // 1kHz PWM
  Rainbow_Init();
}
void HW6(void) {
  TIM3_PWM_Init(999, 7);   // 1kHz PWM
  Breath_Init();
}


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
  /* USER CODE BEGIN 2 */
  LED_Init();     // LED初始化（来自led.h）
  BEEP_Init();    // 蜂鸣器初始化（来自beep.h）
  /* 根据要求取消注释以实现函数功能 */
  // HW4();
  // HW5();
  // HW6();
  /* USER CODE END 2 */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  while (1) {
    /* 根据要求取消注释以实现函数功能 */
    // HW1_SpmLight();// 用寄存器的方式，分别地发射绿光、蓝光
    // HW1_MixLight(); // 用寄存器的方式，控制LED发射黄光、紫光、白光
    // HW1_Submit(); // 选择黄光、紫光、白光的任意一种提交工程压缩包
    // HW2();
    // HW3();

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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();  // 使能LED所在GPIOB时钟
  __HAL_RCC_GPIOC_CLK_ENABLE();  // 使能KEY2所在GPIOC时钟
  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HW1_SpmLight(void)// 用寄存器的方式，分别地发射绿光、蓝光
{
  LED_Green();  HAL_Delay(500);  // 绿灯亮500ms
  LED_Blue();   HAL_Delay(500);  // 蓝灯亮500ms
}
void HW1_MixLight(void) // 用寄存器的方式，控制LED发射黄光、紫光、白光
{
  LED_Yellow(); HAL_Delay(500);  // 黄灯亮500ms
  LED_Purple(); HAL_Delay(500);  // 紫灯亮500ms
  LED_White();  HAL_Delay(500);  // 白灯亮500ms
}
void HW1_Submit(void) // 选择黄光、紫光、白光的任意一种提交工程压缩包
{
  LED_Yellow(); // 黄灯长亮
}

void HW2(void) {
  if (mode == 0) {
    LED_RGBOff();
    mode += 1;
  }
  // 作业2：KEY1切换模式（红光→绿光→蓝光→白光循环）
  if (KEY_Scan(KEY1_GPIO_PORT, KEY1_GPIO_PIN) == 1)
  {
    current_mode++;
    if (current_mode >= 4)  // 超过白光模式(3)则回到红光(0)
      current_mode = 0;

    // 根据当前模式切换LED（直接使用led.h中的宏）
    switch(current_mode)
    {
      case 0: LED_Red();HAL_Delay(200);    break;
      case 1: LED_Green();HAL_Delay(200);  break;
      case 2: LED_Blue();HAL_Delay(200);   break;
      case 3: LED_White();HAL_Delay(200);  break;
      default: LED_RGBOff();break;
    }
  }

  // 作业2：KEY2熄灭LED
  if (KEY_Scan(KEY2_GPIO_PORT, KEY2_GPIO_PIN) == 1)
  {
    current_mode = 4;  // 标记为熄灭模式
    LED_RGBOff();
  }

  HAL_Delay(10);  // 消抖延时
}

void HW3(void) {
    uint8_t student_id_last = 5; // 学号末尾为5
    uint8_t beep_times = (student_id_last % 5) + 1; // 计算得到n=1
    BEEP_AlarmWithLED(beep_times); // 执行“1次短鸣 + 1次长鸣”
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
