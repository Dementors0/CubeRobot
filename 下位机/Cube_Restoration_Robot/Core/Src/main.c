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
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "motor.h"
#include <string.h>
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define MAX 300 // 定义足够大的数组大小
int i, ch, time = 0;
char Received[MAX]; // 用于储存接收到的字符串
char *s[MAX];		// 指针数组来存储子字符串的指针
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
	MX_USART1_UART_Init();
	MX_USART2_UART_Init();
	/* USER CODE BEGIN 2 */
	// Emm_V5_Pos_Control(1, 0, 1000, 0, 3200, 0, 0);

	/* USER CODE END 2 */
	printf("\nReady to restore a Cube\n");
	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1)
	{
		i = 0;
		memset(Received, 0, sizeof(Received));						  // 重置索引和Received数组
		while ((ch = getchar()) != 'a' && i < (sizeof(Received) - 1)) // 输入字符，遇到'a'停止

		{
			Received[i] = ch;
			i++;
		}
		Received[i] = '\0';								  // 确保字符串终止
														  // 将串口接收到的字符串存入Received数组
		printf("Receive over. Data:\n %s .\n", Received); // 打印接收到的字符串

		char *token = strtok(Received, " "); // 使用空格作为分隔符，将字符串分割成子字符串
		int subStrCount = 0;				 // 计数器，用于记录子字符串的数量

		// 将子字符串存入指针数组s中
		while (token != NULL && subStrCount < MAX)
		{
			s[subStrCount++] = token;
			token = strtok(NULL, " ");
		}
		printf("Start to restore.\n");
		time = HAL_GetTick();				  // 获取当前时间
		for (int j = 0; j < subStrCount; j++) // 遍历子字符串数组
		{
			switch (s[j][0]) // 根据子字符串的首字母判断旋转面，下同
			{
			case 'F':
				switch (s[j][1]) // 根据子字符串的第二个字母判断旋转角度，下同
				{
				case NULL:
					printf("F ");
					F_90();
					break;
				case '2':
					printf("F2 ");
					F_180();
					break;
				case '3':
					printf("F' ");
					F_270();
					break;
				}
				break;
			case 'B':
				switch (s[j][1])
				{
				case NULL:
					printf("B ");
					B_90();
					break;
				case '2':
					printf("B2 ");
					B_180();
					break;
				case '3':
					printf("B' ");
					B_270();
					break;
				}
				break;
			case 'U':
				switch (s[j][1])
				{
				case NULL:
					printf("U ");
					U_90();
					break;
				case '2':
					printf("U2 ");
					U_180();
					break;
				case '3':
					printf("U' ");
					U_270();
					break;
				}
				break;
			case 'D':
				switch (s[j][1])
				{
				case NULL:
					printf("D ");
					D_90();
					break;
				case '2':
					printf("D2 ");
					D_180();
					break;
				case '3':
					printf("D' ");
					D_270();
					break;
				}
				break;
			case 'L':
				switch (s[j][1])
				{
				case NULL:
					printf("L ");
					L_90();
					break;
				case '2':
					printf("L2 ");
					L_180();
					break;
				case '3':
					printf("L' ");
					L_270();
					break;
				}
				break;
			case 'R':
				switch (s[j][1])
				{
				case NULL:
					printf("R ");
					R_90();
					break;
				case '2':
					printf("R2 ");
					R_180();
					break;
				case '3':
					printf("R' ");
					R_270();
					break;
				}
				break;
			default:
				break;
			}
		}
		time = HAL_GetTick() - time;					// 计算还原魔方所需时间
		printf("\nRestore over. Time : %d ms\n", time); // 打印时间
		HAL_Delay(100);
		printf("\nReady to restore a Cube\n");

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
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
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
int fputc(int ch, FILE *f)

{
	// 采用轮询方式发送1字节数据，超时时间设置为无限等待

	HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
	return ch;
}
int fgetc(FILE *f)

{
	uint8_t ch;

	// 采用轮询方式接收 1字节数据，超时时间设置为无限等待

	HAL_UART_Receive(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
	return ch;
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
