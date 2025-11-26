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
#include <stdint.h>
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
 
// Function prototypes
void BlinkSingle(GPIO_TypeDef* port, uint16_t pin, uint32_t freq, uint32_t cycles);
void BlinkAlternate(uint32_t freq, uint32_t cycles);
void MorseSOS(void);
void MorseDot(void);
void MorseDash(void);
void FreqIncreaseBlink(void);
void FreqDecreaseAlternate(void);
 
uint8_t ReadButtons(void);
 
/* USER CODE END PV */
 
/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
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
  /* USER CODE BEGIN 2 */
 
  // Ensure LEDs are off at startup
  HAL_GPIO_WritePin(GPIOC, Zelena_LED_Pin | Modra_LED_Pin, GPIO_PIN_RESET);
 
  HAL_Delay(50);
 
  /* USER CODE END 2 */
 
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
      uint8_t pressed = ReadButtons();
 
      switch (pressed)
      {
          case 1:
              BlinkSingle(GPIOC, Zelena_LED_Pin, 2, 5);
              break;
 
          case 2:
              BlinkSingle(GPIOC, Modra_LED_Pin, 2, 5);
              break;
 
          case 3:
              BlinkAlternate(1, 5);
              break;
 
          case 4:
              MorseSOS();
              break;
 
          case 5:
              FreqIncreaseBlink();
              break;
 
          case 6:
              FreqDecreaseAlternate();
              break;
 
          default:
              break;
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL12;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
 
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
 
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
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
  GPIO_InitTypeDef GPIO_InitStruct = {0};
 
  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
__HAL_RCC_GPIOC_CLK_ENABLE();
 
  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, Modra_LED_Pin|Zelena_LED_Pin, GPIO_PIN_RESET);
 
  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_EVT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);
 
  /*Configure GPIO pins : Tipka1_Pin Tipka2_Pin Tipka3_Pin Tipka4_Pin
                           Tipka5_Pin Tipka6_Pin */
  GPIO_InitStruct.Pin = Tipka1_Pin|Tipka2_Pin|Tipka3_Pin|Tipka4_Pin
                          |Tipka5_Pin|Tipka6_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
 
  /*Configure GPIO pins : Modra_LED_Pin Zelena_LED_Pin */
  GPIO_InitStruct.Pin = Modra_LED_Pin|Zelena_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
 
}
 
/* USER CODE BEGIN 4 */
 
// ------------------------------------------------------
// Read which button is pressed (active-high rising edge)
// ------------------------------------------------------
uint8_t ReadButtons(void)
{
    if (HAL_GPIO_ReadPin(GPIOB, Tipka1_Pin)) return 1;
    if (HAL_GPIO_ReadPin(GPIOB, Tipka2_Pin)) return 2;
    if (HAL_GPIO_ReadPin(GPIOB, Tipka3_Pin)) return 3;
    if (HAL_GPIO_ReadPin(GPIOB, Tipka4_Pin)) return 4;
    if (HAL_GPIO_ReadPin(GPIOB, Tipka5_Pin)) return 5;
    if (HAL_GPIO_ReadPin(GPIOB, Tipka6_Pin)) return 6;
    return 0;
}
 
// ------------------------------------------------------
// Blink one LED at a frequency for N cycles
// ------------------------------------------------------
void BlinkSingle(GPIO_TypeDef* port, uint16_t pin, uint32_t freq, uint32_t cycles)
{
    uint32_t delay_ms = 1000 / (2 * freq);
 
    for (uint32_t i = 0; i < cycles * 2; i++)
    {
        HAL_GPIO_TogglePin(port, pin);
        HAL_Delay(delay_ms);
    }
    HAL_GPIO_WritePin(port, pin, GPIO_PIN_RESET);
}
 
// ------------------------------------------------------
// Alternate blinking: green ↔ blue
// ------------------------------------------------------
void BlinkAlternate(uint32_t freq, uint32_t cycles)
{
    uint32_t delay_ms = 1000 / (2 * freq);
 
    for (uint32_t i = 0; i < cycles; i++)
    {
        // GREEN blink
        HAL_GPIO_WritePin(GPIOC, Zelena_LED_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC, Modra_LED_Pin, GPIO_PIN_RESET);
        HAL_Delay(delay_ms);
 
        HAL_GPIO_WritePin(GPIOC, Zelena_LED_Pin, GPIO_PIN_RESET);
        HAL_Delay(delay_ms);
 
        // BLUE blink
        HAL_GPIO_WritePin(GPIOC, Modra_LED_Pin, GPIO_PIN_SET);
        HAL_Delay(delay_ms);
 
        HAL_GPIO_WritePin(GPIOC, Modra_LED_Pin, GPIO_PIN_RESET);
        HAL_Delay(delay_ms);
    }
 
    HAL_GPIO_WritePin(GPIOC, Zelena_LED_Pin | Modra_LED_Pin, GPIO_PIN_RESET);
}
 
 
// ------------------------------------------------------
// Morse code: dot = 200ms, dash = 600ms
// ------------------------------------------------------
void MorseDot(void)
{
    HAL_GPIO_WritePin(GPIOC, Zelena_LED_Pin, GPIO_PIN_SET);
    HAL_Delay(200);
    HAL_GPIO_WritePin(GPIOC, Zelena_LED_Pin, GPIO_PIN_RESET);
    HAL_Delay(200);
}
 
void MorseDash(void)
{
    HAL_GPIO_WritePin(GPIOC, Zelena_LED_Pin, GPIO_PIN_SET);
    HAL_Delay(600);
    HAL_GPIO_WritePin(GPIOC, Zelena_LED_Pin, GPIO_PIN_RESET);
    HAL_Delay(200);
}
 
void MorseSOS(void)
{
    // Blue LED ON for 1 second → START marker
    HAL_GPIO_WritePin(GPIOC, Modra_LED_Pin, GPIO_PIN_SET);
    HAL_Delay(1000);   // 1 second
    HAL_GPIO_WritePin(GPIOC, Modra_LED_Pin, GPIO_PIN_RESET);
 
    // --- S : dot dot dot ---
    MorseDot();
    MorseDot();
    MorseDot();
 
    HAL_Delay(600); // Gap between letters
 
    // --- O : dash dash dash ---
    MorseDash();
    MorseDash();
    MorseDash();
 
    HAL_Delay(600); // Gap between letters
 
    // --- S : dot dot dot ---
    MorseDot();
    MorseDot();
    MorseDot();
 
    // Blue LED ON for 1 second → END marker
    HAL_GPIO_WritePin(GPIOC, Modra_LED_Pin, GPIO_PIN_SET);
    HAL_Delay(1000);   // 1 second
    HAL_GPIO_WritePin(GPIOC, Modra_LED_Pin, GPIO_PIN_RESET);
}
 
// ------------------------------------------------------
// Freq increase: 1 Hz doubling until 1000 Hz
// ------------------------------------------------------
void FreqIncreaseBlink(void)
{
    float f = 1.0f;
 
    while (f <= 1000.0f)
    {
        BlinkSingle(GPIOC, Zelena_LED_Pin, (uint32_t)f, 1);
        f *= 2.0f;
    }
}
 
// ------------------------------------------------------
// Freq decrease: 1000 Hz halving until 1 Hz
// ------------------------------------------------------
void FreqDecreaseAlternate(void)
{
    float f = 1000.0f;
 
    while (f >= 1.0f)
    {
        BlinkAlternate((uint32_t)f, 1);
        f /= 2.0f;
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
