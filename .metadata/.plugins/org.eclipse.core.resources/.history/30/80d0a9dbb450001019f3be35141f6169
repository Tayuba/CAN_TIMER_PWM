/*
 * main_app.c
 *
 *  Created On : Jun 1, 2025
 *  Author Name: Ayuba Tahiru
 *
 *  Description : Write a program to send characters over UART to MCU.
 *  MCU convert all lower case letter to upper case and return it
 *  --------- PARAMETER SETTINGS ---------
 *  - Baud rate		  		= 11520
 *  - No of data bits 		= 8
 *  - Stop bit		  		= 1
 *  - Parity	      		= None
 *  - Hardware Flow Control = None
 *  - UART Mode				= Tx and Rx
 */

#include "stm32f4xx_hal.h"
#include "uart_app_IT.h"
#include <string.h>

void SystemClockConfig();
void UART2_Init();
void Error_Handler();
uint8_t convert_upperCase(uint8_t r_data);
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);

// Handle variable of UART defined as global
UART_HandleTypeDef huart2;

// Testing USART Protocol
char *data = "Testing if USART Configured works well!\r\n";
uint8_t data_buffer[100];
uint8_t rcv_data;
uint32_t count = 0;
uint8_t reception_complete = FALSE;

int main(void){

	HAL_Init();
	SystemClockConfig();
	UART2_Init();

//	HAL_UART_Transmit(&huart2, (uint8_t*)data, strlen(data), HAL_MAX_DELAY);
	if (HAL_UART_Transmit(&huart2, (uint8_t*)data, strlen(data), HAL_MAX_DELAY) != HAL_OK){
		Error_Handler();
	}

	while(reception_complete != TRUE){
		HAL_UART_Receive_IT(&huart2, &rcv_data, 1);
	}

    while (1){}

    return 0;
}


void SystemClockConfig(){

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


uint8_t convert_upperCase(uint8_t r_data){
	if (r_data >= 'a' && r_data <= 'z'){
		r_data = r_data - ('a' - 'A');
	}
	return r_data;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
	if (rcv_data == '\r') {
		reception_complete = TRUE;
		data_buffer[count++] = '\r';
		HAL_UART_Transmit(huart, data_buffer, count, HAL_MAX_DELAY);
	}
	else{
		data_buffer[count++] = convert_upperCase(rcv_data);
	}

}


void Error_Handler(){
	while(1);
}
