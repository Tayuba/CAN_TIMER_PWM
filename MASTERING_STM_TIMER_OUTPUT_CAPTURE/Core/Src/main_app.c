/*
 * main_app.c
 *
 *  Created On : Jun 1, 2025
 *  Author Name: Ayuba Tahiru
 *
 *  - Application to produce square wave forms of the following using output compare mode
 *  - 500Hz
 *  - 1KHz
 *  - 2KHz
 *  - 4KHz
 *  - Using four (4) different output channels
 */

#include <main_app.h>
#include <string.h>
#include <stdio.h>

void UART2_Init();
void Error_Handler();
void SystemClock_Config_HSI(uint8_t clock_freq);
void SystemClock_Config_HSE(uint8_t clock_freq);
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim);
void LSE_Config(void);
void TIMER2_Init();
void GPIO_Init();

// Handle variable
UART_HandleTypeDef huart2;
TIM_HandleTypeDef htimer2;

uint32_t IC_captures[2] = {0};
uint32_t count = 1;
uint8_t is_capture_done = FALSE;
uint32_t pulse_values[4] = {25000, 12500, 6250,3125}; // 500Hz, 1KHz, 2KHz and 4KHz
uint32_t ccr_current_value = 0;


int main(void){
	SystemClock_Config_HSI(SYS_CLOCK_FREQ_50_MHZ);

	UART2_Init();

	GPIO_Init();

	TIMER2_Init();


	if (HAL_TIM_OC_Start_IT(&htimer2, TIM_CHANNEL_1) != HAL_OK){
		Error_Handler();
	}

	if (HAL_TIM_OC_Start_IT(&htimer2, TIM_CHANNEL_2) != HAL_OK){
		Error_Handler();
	}

	if (HAL_TIM_OC_Start_IT(&htimer2, TIM_CHANNEL_3) != HAL_OK){
		Error_Handler();
	}

	if (HAL_TIM_OC_Start_IT(&htimer2, TIM_CHANNEL_4) != HAL_OK){
		Error_Handler();
	}

	while(1);


    return 0;
}

void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim){
	// 500Hz
	if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1) {
		HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
		ccr_current_value = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_1, ccr_current_value + pulse_values[0]);

	}

	// 1KHz
	if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2) {
		ccr_current_value = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_2, ccr_current_value + pulse_values[1]);
	}

	// 2KHz
	if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3) {
		ccr_current_value = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_3);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_3, ccr_current_value + pulse_values[2]);
	}

	// 4KHz
	if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_4) {
		ccr_current_value = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_4);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_4, ccr_current_value + pulse_values[3]);
	}
}



void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim){
	if (! is_capture_done) {

		if (count == 1) {
			IC_captures[0] = __HAL_TIM_GET_COMPARE(htim, TIM_CHANNEL_1);
			count ++;
		}
		else if (count == 2){
			IC_captures[1] = __HAL_TIM_GET_COMPARE(htim, TIM_CHANNEL_1);
			is_capture_done = TRUE;
			count = 1;
		}
	}
}

void LSE_Config(void){

#if 0
	RCC_OscInitTypeDef osc_init;
	osc_init.OscillatorType = RCC_OSCILLATORTYPE_LSE;
	osc_init.LSEState = RCC_LSE_ON;

	if (HAL_RCC_OscConfig(&osc_init) != HAL_OK){
		Error_Handler();
	}

#endif
	HAL_RCC_MCOConfig(RCC_MCO1, RCC_MCO1SOURCE_LSE, RCC_MCODIV_1);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
}

void TIMER2_Init(){
	TIM_OC_InitTypeDef tim2OC_Config;

	htimer2.Instance = TIM2;
	htimer2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htimer2.Init.Period = 0xFFFFFFFF;
	htimer2.Init.Prescaler = 1;

	if(HAL_TIM_OC_Init(&htimer2) != HAL_OK){
		Error_Handler();
	}

	tim2OC_Config.OCMode = TIM_OCMODE_TOGGLE;
	tim2OC_Config.OCPolarity = TIM_OCPOLARITY_HIGH;
	tim2OC_Config.Pulse = pulse_values[0];


	if(HAL_TIM_OC_ConfigChannel(&htimer2, &tim2OC_Config, TIM_CHANNEL_1)!= HAL_OK){
		Error_Handler();
	}

	tim2OC_Config.Pulse = pulse_values[1];
	if(HAL_TIM_OC_ConfigChannel(&htimer2, &tim2OC_Config, TIM_CHANNEL_2)!= HAL_OK){
		Error_Handler();
	}

	tim2OC_Config.Pulse = pulse_values[2];
	if(HAL_TIM_OC_ConfigChannel(&htimer2, &tim2OC_Config, TIM_CHANNEL_3)!= HAL_OK){
		Error_Handler();
	}

	tim2OC_Config.Pulse = pulse_values[3];
	if(HAL_TIM_OC_ConfigChannel(&htimer2, &tim2OC_Config, TIM_CHANNEL_4)!= HAL_OK){
		Error_Handler();
	}
}

void GPIO_Init(){
	__HAL_RCC_GPIOA_CLK_ENABLE();
	GPIO_InitTypeDef gpio_led;

	gpio_led.Pin = GPIO_PIN_5;
	gpio_led.Mode = GPIO_MODE_OUTPUT_PP;
	gpio_led.Pull = GPIO_NOPULL;

	HAL_GPIO_Init(GPIOA, &gpio_led);
}



void SystemClock_Config_HSE(uint8_t clock_freq){
	RCC_OscInitTypeDef osc_init;
	RCC_ClkInitTypeDef clk_init;

	osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	osc_init.HSEState = RCC_HSE_BYPASS;
	osc_init.PLL.PLLState = RCC_PLL_ON;
	osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSE;

	uint32_t Flatency = 0;

	switch(clock_freq){
		case SYS_CLOCK_FREQ_50_MHZ:{
			osc_init.PLL.PLLM = 8;
			osc_init.PLL.PLLN = 100;
			osc_init.PLL.PLLP = 2;
			osc_init.PLL.PLLQ = 2;
			osc_init.PLL.PLLR = 2;

			clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
			clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
			clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
			clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
			clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

			Flatency = FLASH_ACR_LATENCY_1WS;
			break;
		}
		case SYS_CLOCK_FREQ_84_MHZ:{
			osc_init.PLL.PLLM = 8;
			osc_init.PLL.PLLN = 168;
			osc_init.PLL.PLLP = 2;
			osc_init.PLL.PLLQ = 2;
			osc_init.PLL.PLLR = 2;

			clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
			clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
			clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
			clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
			clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

			Flatency = FLASH_ACR_LATENCY_2WS;
			break;
		}
		case SYS_CLOCK_FREQ_120_MHZ:{
			osc_init.PLL.PLLM = 8;
			osc_init.PLL.PLLN = 240;
			osc_init.PLL.PLLP = 2;
			osc_init.PLL.PLLQ = 2;
			osc_init.PLL.PLLR = 2;

			clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
			clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
			clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
			clk_init.APB1CLKDivider = RCC_HCLK_DIV4;
			clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

			Flatency = FLASH_ACR_LATENCY_3WS;
			break;
		}
		default:{
			return;
		}
	}

	if (HAL_RCC_OscConfig(&osc_init) != HAL_OK){
		Error_Handler();
	}

	if (HAL_RCC_ClockConfig(&clk_init, Flatency) != HAL_OK){
		Error_Handler();
	}

	HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);

	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
}

void SystemClock_Config_HSI(uint8_t clock_freq){
	RCC_OscInitTypeDef osc_init;
	RCC_ClkInitTypeDef clk_init;

	osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSI | RCC_OSCILLATORTYPE_LSE;
	osc_init.HSIState = RCC_HSI_ON;
	osc_init.LSEState = RCC_LSE_ON;
	osc_init.HSICalibrationValue = 16;
	osc_init.PLL.PLLState = RCC_PLL_ON;
	osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSI;

	uint32_t Flatency = 0;

	switch(clock_freq){
		case SYS_CLOCK_FREQ_50_MHZ:{
			osc_init.PLL.PLLM = 16;
			osc_init.PLL.PLLN = 100;
			osc_init.PLL.PLLP = 2;
			osc_init.PLL.PLLQ = 2;
			osc_init.PLL.PLLR = 2;

			clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
			clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
			clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
			clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
			clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

			Flatency = FLASH_ACR_LATENCY_1WS;
			break;
		}
		case SYS_CLOCK_FREQ_84_MHZ:{
			osc_init.PLL.PLLM = 16;
			osc_init.PLL.PLLN = 168;
			osc_init.PLL.PLLP = 2;
			osc_init.PLL.PLLQ = 2;
			osc_init.PLL.PLLR = 2;

			clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
			clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
			clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
			clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
			clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

			Flatency = FLASH_ACR_LATENCY_2WS;
			break;
		}
		case SYS_CLOCK_FREQ_120_MHZ:{
			osc_init.PLL.PLLM = 16;
			osc_init.PLL.PLLN = 240;
			osc_init.PLL.PLLP = 2;
			osc_init.PLL.PLLQ = 2;
			osc_init.PLL.PLLR = 2;

			clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
			clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
			clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
			clk_init.APB1CLKDivider = RCC_HCLK_DIV4;
			clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

			Flatency = FLASH_ACR_LATENCY_3WS;
			break;
		}
		default:{
			return;
		}
	}

	if (HAL_RCC_OscConfig(&osc_init) != HAL_OK){
		Error_Handler();
	}

	if (HAL_RCC_ClockConfig(&clk_init, Flatency) != HAL_OK){
		Error_Handler();
	}

	HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);

	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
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
