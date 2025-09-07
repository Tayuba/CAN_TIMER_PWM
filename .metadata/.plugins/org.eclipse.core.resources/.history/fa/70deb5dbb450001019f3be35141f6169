/*
 * interrupt.c
 *
 *  Created On : Jun 1, 2025
 *  Author Name: Ayuba Tahiru
 */

#include "uart_app_IT.h"

extern UART_HandleTypeDef huart2;

void SysTick_Handler(void){
	// Increament global Tick variable
	HAL_IncTick();

	// Process SYSTOCK interrupt
	HAL_SYSTICK_IRQHandler();
}

void USART2_IRQHandler(void){
	HAL_UART_IRQHandler(&huart2);
}
