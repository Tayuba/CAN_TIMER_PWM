/*
 * interrupt.c
 *
 *  Created On : Jun 1, 2025
 *  Author Name: Ayuba Tahiru
 */

#include <main_app.h>

extern UART_HandleTypeDef huart2;
extern TIM_HandleTypeDef htimer6;

void SysTick_Handler(void){
	// Increament global Tick variable
	HAL_IncTick();

	// Process SYSTOCK interrupt
	HAL_SYSTICK_IRQHandler();
}

void USART2_IRQHandler(void){
	// Interrupt processing API
	HAL_UART_IRQHandler(&huart2);
}


void TIM6_DAC_IRQHandler(void){
	// Interrupt processing API
	HAL_TIM_IRQHandler(&htimer6);
}
