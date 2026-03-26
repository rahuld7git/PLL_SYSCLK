// main.c

#include "stm32f4xx_hal.h"
#include "main.h"
#include <string.h>
#include <stdbool.h>
#include <stdio.h>

void UART2_Init(void);
void Error_handler(void);
void SystemClock_Config(uint8_t clock_freq);

uint8_t convert_to_upper(uint8_t data);

typedef enum
{
	SYS_CLOCK_FREQ_50_MHZ = 0,
	SYS_CLOCK_FREQ_84_MHZ,
	SYS_CLOCK_FREQ_120_MHZ
} system_clock_freq_t;

UART_HandleTypeDef huart2;

char *user_data = "The application is running\r\n";

uint8_t data_buffer[100];
uint32_t count = 0;
uint8_t recv_data;
char msg[100];

uint8_t F_Latency = 0;

bool reception_complete = false;

int main(void)
{
	HAL_Init();
	SystemClock_Config(SYS_CLOCK_FREQ_120_MHZ);
	UART2_Init();

	RCC_OscInitTypeDef osc_init = {0};
	RCC_ClkInitTypeDef clk_init = {0};

	memset(msg,0,sizeof(msg));
	sprintf(msg, "SYSCLK : %luHz\r\n", HAL_RCC_GetSysClockFreq());
	HAL_UART_Transmit(&huart2,(uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg,0,sizeof(msg));
	sprintf(msg, "HCLK : %luHz\r\n", HAL_RCC_GetHCLKFreq());
	HAL_UART_Transmit(&huart2,(uint8_t *)msg, strlen(msg), HAL_MAX_DELAY); 

	memset(msg,0,sizeof(msg));
	sprintf(msg, "PCLK1 : %luHz\r\n", HAL_RCC_GetPCLK1Freq());
	HAL_UART_Transmit(&huart2,(uint8_t *)msg, strlen(msg), HAL_MAX_DELAY); 

	memset(msg,0,sizeof(msg));
	sprintf(msg, "PCLK2 : %luHz\r\n", HAL_RCC_GetPCLK2Freq());
	HAL_UART_Transmit(&huart2,(uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);  

	return 0;
}

void SystemClock_Config(uint8_t clock_freq)
{
	RCC_OscInitTypeDef osc_init;
	RCC_ClkInitTypeDef clk_init;

	osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSI;
	osc_init.HSIState = RCC_HSI_ON;
	osc_init.HSICalibrationValue = 16;
	osc_init.PLL.PLLState = RCC_PLL_ON;
	osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSI;

	switch(clock_freq)
	{
		case SYS_CLOCK_FREQ_50_MHZ:
			osc_init.PLL.PLLM = 16;
			osc_init.PLL.PLLN = 100;
			osc_init.PLL.PLLP = RCC_PLLP_DIV2;

			clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
			clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
			clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
			clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
			clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

			F_Latency = FLASH_ACR_LATENCY_1WS;
			break;

		case SYS_CLOCK_FREQ_84_MHZ:
			osc_init.PLL.PLLM = 16;
			osc_init.PLL.PLLN = 168;
			osc_init.PLL.PLLP = RCC_PLLP_DIV2;

			clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
			clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
			clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
			clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
			clk_init.APB2CLKDivider = RCC_HCLK_DIV1;

			F_Latency = FLASH_ACR_LATENCY_3WS;
			break;

		case SYS_CLOCK_FREQ_120_MHZ:
			osc_init.PLL.PLLM = 16;
			osc_init.PLL.PLLN = 240;
			osc_init.PLL.PLLP = RCC_PLLP_DIV2;

			clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
			clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
			clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
			clk_init.APB1CLKDivider = RCC_HCLK_DIV4;
			clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

			F_Latency = FLASH_ACR_LATENCY_3WS;
			break;

		default:
			return;
	}

	if (HAL_OK != HAL_RCC_OscConfig(&osc_init))
	{
		Error_handler();
	}

	if (HAL_OK != HAL_RCC_ClockConfig(&clk_init, F_Latency))
	{
		Error_handler();
	}

}

void UART2_Init()
{
	huart2.Instance                     =    USART2;
	huart2.Init.BaudRate                =    115200;
	huart2.Init.WordLength              =    UART_WORDLENGTH_8B;
	huart2.Init.StopBits                =    UART_STOPBITS_1;
	huart2.Init.Parity                  =    UART_PARITY_NONE;
	huart2.Init.HwFlowCtl               =    UART_HWCONTROL_NONE;
	huart2.Init.Mode                    =    UART_MODE_TX_RX;

	if (HAL_OK != HAL_UART_Init(&huart2))
	{
		//There is a problem
		Error_handler();
	}
}

void Error_handler(void)
{
	while(1) ;
}