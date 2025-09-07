/*
 * msp.c
 *
 *  Created On : Jun 1, 2025
 *  Author Name: Ayuba Tahiru
 */

#include "stm32f4xx_hal.h"

/*---------- LOW LEVEL HARDWARE INITIALIZATION For ARM CORTEX Mx ----------*/
 void HAL_MspInit(void){
	 // 1. Setup Priority Grouping of ARM Cortex Mx Processor
	 HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

	 // 2. Enable Required System Exceptions of ARM Cortex Mx Processor
	 SCB->SHCSR |= 0x7 << 16;  // ---> usage, bus, and system exception faults enabled

	 // 3. Configure Priority of System Exceptions
	 HAL_NVIC_SetPriority(MemoryManagement_IRQn, 0,0);
	 HAL_NVIC_SetPriority(BusFault_IRQn, 0,0);
	 HAL_NVIC_SetPriority(UsageFault_IRQn, 0,0);
}


/*---------- LOW LEVEL HARDWARE INITIALIZATION For UART PERIPHERAL ----------*/
void HAL_UART_MspInit(UART_HandleTypeDef *huart){
	// Fetch the GPIO responsible for UART
	GPIO_InitTypeDef gpio_uart;

	// 1. Enable clock for UART
	__HAL_RCC_USART2_CLK_ENABLE();
	// 1. Enable clock for GPIOA
	__HAL_RCC_GPIOA_CLK_ENABLE();

	// 2. Do Pin Muxing Configuration
	gpio_uart.Pin = GPIO_PIN_2; // Tx
	gpio_uart.Mode = GPIO_MODE_AF_PP;
	gpio_uart.Pull = GPIO_PULLUP;
	gpio_uart.Speed = GPIO_SPEED_FREQ_LOW;
	gpio_uart.Alternate = GPIO_AF7_USART2;

	HAL_GPIO_Init(GPIOA, &gpio_uart);

	gpio_uart.Pin = GPIO_PIN_3;  // Rx
	HAL_GPIO_Init(GPIOA, &gpio_uart);

	// 3. Enable IRQ and Set Priority "Optional"
	HAL_NVIC_EnableIRQ(USART2_IRQn);
	HAL_NVIC_SetPriority(USART2_IRQn, 15, 0);
}

/*---------- LOW LEVEL HARDWARE INITIALIZATION For TIMER6 PERIPHERAL ----------*/
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htimer){
	// 1. Enable clock for Timer6
	__HAL_RCC_TIM6_CLK_ENABLE();

	// 2. Enable IRQ for Timer6
	HAL_NVIC_EnableIRQ(TIM6_DAC_IRQn);

	// 3. Set Priority for Timer6
	HAL_NVIC_SetPriority(TIM6_DAC_IRQn, 15, 0);
}
