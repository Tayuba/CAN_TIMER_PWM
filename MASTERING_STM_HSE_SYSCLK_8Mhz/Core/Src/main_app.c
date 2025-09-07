/*
 * main_app.c
 *
 *  Created On : Jun 1, 2025
 *  Author Name: Ayuba Tahiru
 *
 *  - Using HSE Configure the SYSCLK as 8MHz.
 *  - AHB clock as 4MHz (HCLK)
 *  - APB1 clock as 2MHz (PCLK1)
 *  - APB2 clock as 2MHz (PCLK2)
 */

#include <main_app.h>
#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdio.h>

void UART2_Init();
void Error_Handler();

// Handle variable of UART defined as global
UART_HandleTypeDef huart2;



int main(void){

	RCC_OscInitTypeDef osc_init;
	RCC_ClkInitTypeDef clk_init;

	HAL_Init();
	UART2_Init();

	char msg[100];
	memset(msg, 0, sizeof(msg));

	memset(&osc_init, 0, sizeof(osc_init));
	memset(&clk_init, 0, sizeof(clk_init));

	memset(msg, 0, sizeof(msg));
	sprintf((char *)msg, "SYSCLK: %ldMHz\r\n", HAL_RCC_GetSysClockFreq());
	HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf((char *)msg, "HCLK: %ldMHz\r\n", HAL_RCC_GetHCLKFreq());
	HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf((char *)msg, "PCLK1: %ldMHz\r\n", HAL_RCC_GetPCLK1Freq());
	HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf((char *)msg, "PCLK2: %ldMHz\r\n", HAL_RCC_GetPCLK2Freq());
	HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf((char *)msg, "%s\r\n", "*************************************************");
	HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

	osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	osc_init.HSEState = RCC_HSE_BYPASS;

	if (HAL_RCC_OscConfig(&osc_init) !=  HAL_OK){
		Error_Handler();
	}

	clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_HSE;
	clk_init.AHBCLKDivider = RCC_SYSCLK_DIV2;
	clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
	clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

	if (HAL_RCC_ClockConfig(&clk_init, FLASH_ACR_LATENCY_0WS) != HAL_OK){
		Error_Handler();
	}

	__HAL_RCC_HSI_DISABLE();

	// Reconfigure SYSTICK
	HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);
	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);

	UART2_Init();

	// Print results of various clocks
	memset(msg, 0, sizeof(msg));
	sprintf((char *)msg, "SYSCLK: %ldMHz\r\n", HAL_RCC_GetSysClockFreq());
	HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf((char *)msg, "HCLK: %ldMHz\r\n", HAL_RCC_GetHCLKFreq());
	HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf((char *)msg, "PCLK1: %ldMHz\r\n", HAL_RCC_GetPCLK1Freq());
	HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

	memset(msg, 0, sizeof(msg));
	sprintf((char *)msg, "PCLK2: %ldMz\r\n", HAL_RCC_GetPCLK2Freq());
	HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

    while (1){}

    return 0;
}


/*---------- HIGH LEVEL HARDWARE INITIALIZATION For UART PERIPHERAL ----------*/
void UART2_Init(){
	// LINKING: UART Base address linked with Handle variable
	huart2.Instance = USART2;

	/*************** PARAMETER INITIALIZATION: Using Init to do parameter settings *******************/
	// 1. Baud Rate
	huart2.Init.BaudRate = 115200;
	// 2. World length
	huart2.Init.WordLength = UART_WORDLENGTH_8B;
	// 3. Stop Bit
	huart2.Init.StopBits = UART_STOPBITS_1;
	// 4. Parity
	huart2.Init.Parity = UART_PARITY_NONE;
	// 5. Parity
	huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	// 6. Mode
	huart2.Init.Mode = UART_MODE_TX_RX;

	if (HAL_UART_Init(&huart2) != HAL_OK){
		// Error Handler
		Error_Handler();
	}
}



void Error_Handler(){
	while(1);
}
