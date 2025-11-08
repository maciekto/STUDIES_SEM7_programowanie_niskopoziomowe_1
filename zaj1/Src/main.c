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
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  int diode_prev = 0;
  int diode_pos = 0;
  int last_operation = 1;
//  HAL_GPIO_WritePin(DIODE_4_GPIO_Port, DIODE_4_Pin, GPIO_PIN_SET);

  void resetAllDiodes() {
	 HAL_GPIO_WritePin(DIODE_1_GPIO_Port, DIODE_1_Pin, GPIO_PIN_RESET);
	 HAL_GPIO_WritePin(DIODE_2_GPIO_Port, DIODE_2_Pin, GPIO_PIN_RESET);
	 HAL_GPIO_WritePin(DIODE_3_GPIO_Port, DIODE_3_Pin, GPIO_PIN_RESET);
	 HAL_GPIO_WritePin(DIODE_4_GPIO_Port, DIODE_4_Pin, GPIO_PIN_RESET);
	 HAL_GPIO_WritePin(DIODE_5_GPIO_Port, DIODE_5_Pin, GPIO_PIN_RESET);
  }


  //	  --------------- LAB 1 ---------------
  // Podłączenie zegara do portu GPIOA ( z manuala strona 151)
  // RCC->IOPENR |= 1 << 0; // Przesunięcie bitowe w lewo o zero miejsc
  // GPIOA->MODER |= 1 << 10;
  // GPIOA->MODER &= ~(1<<11);
  //	  --------------- LAB 1 ---------------




  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

//	  if(HAL_GPIO_ReadPin(BLUE_BUTTON_GPIO_Port, BLUE_BUTTON_Pin) == GPIO_PIN_RESET) {
//		  HAL_GPIO_WritePin(GREEN_LED_GPIO_Port, GREEN_LED_Pin, GPIO_PIN_SET);
//	  } else {
//		  HAL_GPIO_WritePin(GREEN_LED_GPIO_Port, GREEN_LED_Pin, GPIO_PIN_RESET);
//	  }
	 if(HAL_GPIO_ReadPin(PLUS_BUTTON_GPIO_Port, PLUS_BUTTON_Pin) == GPIO_PIN_RESET) {
		 if(last_operation != 1) {
			 last_operation = 1;
			 diode_prev = diode_pos;
			 resetAllDiodes();
			 diode_pos--;
			 if(diode_pos < 0) {
				 diode_pos = 4;
			 }
			 HAL_Delay(200);
		 }

	 }

	 if(HAL_GPIO_ReadPin(MINUS_BUTTON_GPIO_Port, MINUS_BUTTON_Pin) == GPIO_PIN_RESET) {
		 if(last_operation != 0) {
			 last_operation = 0;
			 diode_prev = diode_pos;
			 resetAllDiodes();
			 diode_pos++;
			 if(diode_pos > 4) {
				 diode_pos = 0;
			 }
			 HAL_Delay(200);
		 }
	 }


	 if(HAL_GPIO_ReadPin(MINUS_BUTTON_GPIO_Port, MINUS_BUTTON_Pin) == GPIO_PIN_SET && HAL_GPIO_ReadPin(PLUS_BUTTON_GPIO_Port, PLUS_BUTTON_Pin) == GPIO_PIN_SET) {
		 if(last_operation == 1) {
			 diode_pos = diode_prev + 1;
		 }
		 if(last_operation == 0) {
			 diode_pos = diode_prev - 1;
		 }
		 last_operation = -1;  

		 if(diode_pos > 4) {
							 diode_pos = 0;
						 }
		 if(diode_pos < 0) {
							 diode_pos = 4;
						 }
		 switch(diode_pos) {
			 case 0:
				 HAL_GPIO_WritePin(DIODE_1_GPIO_Port, DIODE_1_Pin, GPIO_PIN_SET);
				 break;
			 case 1:
				 HAL_GPIO_WritePin(DIODE_2_GPIO_Port, DIODE_2_Pin, GPIO_PIN_SET);
				 break;
			 case 2:
				 HAL_GPIO_WritePin(DIODE_3_GPIO_Port, DIODE_3_Pin, GPIO_PIN_SET);
				break;
			 case 3:
				 HAL_GPIO_WritePin(DIODE_4_GPIO_Port, DIODE_4_Pin, GPIO_PIN_SET);
				break;
			 case 4:
				 HAL_GPIO_WritePin(DIODE_5_GPIO_Port, DIODE_5_Pin, GPIO_PIN_SET);
				 break;
			 default:
				 resetAllDiodes();
				 break;
		 }
	 }








	//	 --------------- LAB 1 ---------------
	//	  for(int i = 10; i < 100; ++i) {
	//		  GPIOA->ODR |= 1 << 5;
	//		  HAL_Delay(i);
	//
	//		  GPIOA->BSRR |= 1 << 21;
	//		  HAL_Delay(i);
	//
	//		  if(i == 99) {
	//			  i = 10;
	//		  }
	//	  }

	// Za pomocą HAL
	//	  for(int i = 10; i < 100; ++i) {
	//		  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
	//		  HAL_Delay(i);
	//
	//		  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
	//		  HAL_Delay(i);
	//
	//		  if(i == 99) {
	//			  i = 10;
	//		  }
	//	  }
	//	  --------------- LAB 1 ---------------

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
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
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
