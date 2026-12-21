/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32l0xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "stm32l0xx_it.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
#include "stdbool.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */
/*Structure for GPIO = register*/
typedef struct
{
	GPIO_TypeDef* port;
	uint16_t pin;
} GPIO_Pin_t;

/*Creating HOURS register*/
GPIO_Pin_t HOURS [4] = {
		{GPIOA, H_0_Pin}, //H_0
		{GPIOA, H_1_Pin}, //H_1
		{GPIOA, H_2_Pin}, //H_2
		{GPIOA, H_3_Pin}  //H_3
};

/*Creating MINUTES register*/
GPIO_Pin_t MINUTES [6] = {
		{GPIOA, M_0_Pin}, //M_0
		{GPIOA, M_1_Pin}, //M_1
		{GPIOA, M_2_Pin}, //M_2
		{GPIOB, M_3_Pin}, //M_3
		{GPIOA, M_4_Pin}, //M_4
		{GPIOA, M_5_Pin}, //M_5
};
/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
extern bool NVIC_BM; //Boolean variable for control BM (PA3) interrupt
extern bool H_SETTING; //Boolean variable for hours setting
extern bool M_SETTING; //Boolean variable for minutes setting
extern int h, m, s; //Variables of red hours, minutes and seconds
extern uint32_t Old_TR; //Red value from RTC_TR
extern uint32_t New_TR; //Write value to RTC_TR
extern volatile uint8_t Sleep; //Variable for sleep
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
extern void SystemClock_Config_WakeUp(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/
extern TIM_HandleTypeDef htim2;
/* USER CODE BEGIN EV */

/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M0+ Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */
   while (1)
  {
  }
  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
  /* USER CODE BEGIN SVC_IRQn 0 */

  /* USER CODE END SVC_IRQn 0 */
  /* USER CODE BEGIN SVC_IRQn 1 */

  /* USER CODE END SVC_IRQn 1 */
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
  /* USER CODE BEGIN PendSV_IRQn 0 */

  /* USER CODE END PendSV_IRQn 0 */
  /* USER CODE BEGIN PendSV_IRQn 1 */

  /* USER CODE END PendSV_IRQn 1 */
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */

  /* USER CODE END SysTick_IRQn 0 */
  HAL_IncTick();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32L0xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32l0xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles EXTI line 0 and line 1 interrupts.
  */
void EXTI0_1_IRQHandler(void)
{
  /* USER CODE BEGIN EXTI0_1_IRQn 0 */

  /* USER CODE END EXTI0_1_IRQn 0 */
  HAL_GPIO_EXTI_IRQHandler(B_H_Pin);
  /* USER CODE BEGIN EXTI0_1_IRQn 1 */

  /*Start timer to 5 seconds*/
  TIM2->CNT = 0; //Clear the counter
  HAL_TIM_Base_Start_IT(&htim2);

  if (H_SETTING == true && M_SETTING == false) //if user pressed H-button before (and it is increasing of hours)
  {
	  RTC->WPR = 0xCA;
	  RTC->WPR = 0x53;

	  RTC->ISR |= RTC_ISR_INIT;
	  while ((RTC->ISR & RTC_ISR_INITF) == 0)
	  			  {
	  			  }

	  Old_TR = RTC->TR; //Directly of reading RTC_TR
	  s = ((Old_TR & RTC_TR_ST) >> 4) * 10 + ((Old_TR & RTC_TR_SU) >> 0); //Definition of seconds from RTC_TR
	  h = (h < 12) ? h + 1 : 0; //Increasing of hours value
	  New_TR = (((h / 10) << 20) |
	           ((h % 10) << 16) |
	           ((m / 10) << 12) |
	           ((m % 10) << 8)  |
	           ((s / 10) << 4)  |
	           (s % 10)          |
	           (Old_TR & RTC_TR_PM)); //Writing to New_TR new value of hours
	  RTC->TR = New_TR; //Writing to RTC register new time value
	  RTC->ISR &= ~RTC_ISR_INIT;

	  RTC->WPR = 0xFE;
	  RTC->WPR = 0x64;

	  /*Output of RTC value to the LEDs*/
	  for (int i = 0; i < 4; i++)
	  {
	      HAL_GPIO_WritePin(HOURS[i].port, HOURS[i].pin, ((h >> i) & 1)); //Output of HOURS
	  }

	  for (int i = 0; i < 6; i++)
	  {
	      HAL_GPIO_WritePin(MINUTES[i].port, MINUTES[i].pin, ((m >> i) & 1)); //Output of Minutes
	  }
  }
  else if (M_SETTING == true && H_SETTING == false) //if user pressed M-button before (and it is increasing of minutes)
  {
	  RTC->WPR = 0xCA;
	  	  RTC->WPR = 0x53;

	  	  RTC->ISR |= RTC_ISR_INIT;
	  	  while ((RTC->ISR & RTC_ISR_INITF) == 0)
	  	  			  {
	  	  			  }
	  Old_TR = RTC->TR; //Directly of reading RTC_TR
	  s = ((Old_TR & RTC_TR_ST) >> 4) * 10 + ((Old_TR & RTC_TR_SU) >> 0); //Definition of seconds from RTC_TR
	  m = (m < 59) ? m + 1 : 0; //Increasing of minutes value
	  New_TR = (((h / 10) << 20) |
	           ((h % 10) << 16) |
	           ((m / 10) << 12) |
	           ((m % 10) << 8)  |
	           ((s / 10) << 4)  |
	           (s % 10)          |
	           (Old_TR & RTC_TR_PM)); //Writing to New_TR new value of minutes
	  RTC->TR = New_TR; //Writing to RTC register new time value
	  RTC->ISR &= ~RTC_ISR_INIT;

	  RTC->WPR = 0xFE;
	  RTC->WPR = 0x64;

	  /*Output of RTC value to the LEDs*/
	  for (int i = 0; i < 4; i++)
	  {
	      HAL_GPIO_WritePin(HOURS[i].port, HOURS[i].pin, ((h >> i) & 1)); //Output of HOURS
	  }

	  for (int i = 0; i < 6; i++)
	  {
		  HAL_GPIO_WritePin(MINUTES[i].port, MINUTES[i].pin, ((m >> i) & 1)); //Output of Minutes
	  }
  }
  else
  {
	  H_SETTING = true; //hours setting mode
  }
  /* USER CODE END EXTI0_1_IRQn 1 */
}

/**
  * @brief This function handles EXTI line 2 and line 3 interrupts.
  */
void EXTI2_3_IRQHandler(void)
{
  /* USER CODE BEGIN EXTI2_3_IRQn 0 */

  /* USER CODE END EXTI2_3_IRQn 0 */
  HAL_GPIO_EXTI_IRQHandler(B_SET_Pin);
  HAL_GPIO_EXTI_IRQHandler(B_M_Pin);
  /* USER CODE BEGIN EXTI2_3_IRQn 1 */
  if (HAL_GPIO_ReadPin (GPIOA, B_M_Pin) == GPIO_PIN_SET) //if the MINUTE BUTTON was pressed
  {
	  if (NVIC_BM == true) //if the interrupt from B_M is enable
	  {
		  /*Start timer to 5 seconds*/
		  TIM2->CNT = 0; //Clear the counter
		  HAL_TIM_Base_Start_IT(&htim2);

		  if (H_SETTING == true && M_SETTING == false) //if user pressed H-button before (and it is decreasing of hours)
		  {
			  RTC->WPR = 0xCA;
			  RTC->WPR = 0x53;

			  RTC->ISR |= RTC_ISR_INIT;

			  while ((RTC->ISR & RTC_ISR_INITF) == 0)
			  {
			  }
			  Old_TR = RTC->TR; //Directly of reading RTC_TR
			  s = ((Old_TR & RTC_TR_ST) >> 4) * 10 + ((Old_TR & RTC_TR_SU) >> 0); //Definition of seconds from RTC_TR
			  h = (h > 0) ? h - 1 : 0; //Decreasing of hours value
			  New_TR = (((h / 10) << 20) |
			           ((h % 10) << 16) |
			           ((m / 10) << 12) |
			           ((m % 10) << 8)  |
			           ((s / 10) << 4)  |
			           (s % 10)          |
			           (Old_TR & RTC_TR_PM)); //Writing to New_TR new value of hours
			  RTC->TR = New_TR; //Writing to RTC register new time value
			  RTC->ISR &= ~RTC_ISR_INIT;

			  RTC->WPR = 0xFE;
			  RTC->WPR = 0x64;

			  /*Output of RTC value to the LEDs*/
			  for (int i = 0; i < 4; i++)
			  {
			      HAL_GPIO_WritePin(HOURS[i].port, HOURS[i].pin, ((h >> i) & 1)); //Output of HOURS
			  }

			  for (int i = 0; i < 6; i++)
			  {
			      HAL_GPIO_WritePin(MINUTES[i].port, MINUTES[i].pin, ((m >> i) & 1)); //Output of Minutes
			  }
		  }
		  else if (M_SETTING == true && H_SETTING == false) //if user pressed M-button before (and it is decreasing of minutes)
		  {
			  RTC->WPR = 0xCA;
			  	  RTC->WPR = 0x53;

			  	  RTC->ISR |= RTC_ISR_INIT;
			  	  while ((RTC->ISR & RTC_ISR_INITF) == 0)
			  	  			  {
			  	  			  }
			  Old_TR = RTC->TR; //Directly of reading RTC_TR
			  s = ((Old_TR & RTC_TR_ST) >> 4) * 10 + ((Old_TR & RTC_TR_SU) >> 0); //Definition of seconds from RTC_TR
			  m = (m > 0) ? m - 1 : 0; //Decreasing of minutes value
			  New_TR = (((h / 10) << 20) |
			           ((h % 10) << 16) |
			           ((m / 10) << 12) |
			           ((m % 10) << 8)  |
			           ((s / 10) << 4)  |
			           (s % 10)          |
			           (Old_TR & RTC_TR_PM)); //Writing to New_TR new value of minutes
			  RTC->TR = New_TR; //Writing to RTC register new time value
			  RTC->ISR &= ~RTC_ISR_INIT;

			  RTC->WPR = 0xFE;
			  RTC->WPR = 0x64;

			  /*Output of RTC value to the LEDs*/
			  for (int i = 0; i < 4; i++)
			  {
			      HAL_GPIO_WritePin(HOURS[i].port, HOURS[i].pin, ((h >> i) & 1)); //Output of HOURS
			  }

			  for (int i = 0; i < 6; i++)
			  {
			      HAL_GPIO_WritePin(MINUTES[i].port, MINUTES[i].pin, ((m >> i) & 1)); //Output of Minutes
			  }
		  }
		  else
		  {
			  M_SETTING = true; //minutes setting mode
		  }
	  }
	  //else
	  //{
		  //HAL_PWR_EnterSLEEPMode(PWR_LOWPOWERREGULATOR_ON, PWR_SLEEPENTRY_WFI); //Enter SLEEP mode with WFI instruction
	  //}
  }
  else if (HAL_GPIO_ReadPin (GPIOA, B_SET_Pin) == GPIO_PIN_SET) //if the SETTING BUTTON was pressed
  {
	 if (Sleep == 1)
	  {
		 /*Entering to the normal mode*/
		 //FLASH->ACR |= FLASH_ACR_SLEEP_PD; //Switching Flash memory off
		 SystemClock_Config_WakeUp();
		 HAL_ResumeTick();
		 __HAL_RCC_TIM2_CLK_ENABLE(); //Enable TIM2 clock
		 //PWR -> CR |= PWR_CR_LPSDSR; //Regulator is forced in low-power mode
		  //MODIFY_REG(RCC->ICSCR, RCC_ICSCR_MSIRANGE | RCC_ICSCR_MSIOFSH, RCC_ICSCR_MSIRANGE_4 | RCC_ICSCR_MSIOFSH); //Get back 1048 kHz
		  //HAL_ResumeTick(); //Get back the SysTick
		 Sleep = 0;
	  }
	  M_SETTING = false; //minutes setting mode disable
	  H_SETTING = false; //hours setting mode disable
	  /*Making B_M and B_H enable*/
	  HAL_NVIC_EnableIRQ(EXTI0_1_IRQn); //Enable the B_H interrupt
	  NVIC_BM = true; //Enable the B_M interrupt

	  /*Start timer to 5 seconds*/
	  TIM2->CNT = 0; //Clear the counter
	  HAL_TIM_Base_Start_IT(&htim2);

	  /*Reading RTC_TR*/
	  Old_TR = RTC->TR; //Directly of reading RTC_TR
	  h = ((Old_TR & RTC_TR_HT) >> 20) * 10 + ((Old_TR & RTC_TR_HU) >> 16); //Definition of hours from RTC_TR
	  m = ((Old_TR & RTC_TR_MNT) >> 12) * 10 + ((Old_TR & RTC_TR_MNU) >> 8); //Definition of minutes from RTC_TR
	  s = ((Old_TR & RTC_TR_ST) >> 4) * 10 + ((Old_TR & RTC_TR_SU) >> 0); //Definition of seconds from RTC_TR

	  /*Output of RTC value to the LEDs*/
	  for (int i = 0; i < 4; i++)
	  {
	      HAL_GPIO_WritePin(HOURS[i].port, HOURS[i].pin, ((h >> i) & 1)); //Output of HOURS
	  }

	  for (int i = 0; i < 6; i++)
	  {
	      HAL_GPIO_WritePin(MINUTES[i].port, MINUTES[i].pin, ((m >> i) & 1)); //Output of Minutes
	  }

	  /*Configuration of RTC for write enable*/
	  //RTC->WPR = 0xCA; //Write access for RTC registers (1)
	  //RTC->WPR = 0x53; //Write access for RTC registers (2)
	  //RTC->ISR = RTC_ISR_INIT; //Enable init phase
  }
  /* USER CODE END EXTI2_3_IRQn 1 */
}

/**
  * @brief This function handles TIM2 global interrupt.
  */
void TIM2_IRQHandler(void)
{
  /* USER CODE BEGIN TIM2_IRQn 0 */

  /* USER CODE END TIM2_IRQn 0 */
  HAL_TIM_IRQHandler(&htim2);
  /* USER CODE BEGIN TIM2_IRQn 1 */
  /*Stop the timer*/
  HAL_TIM_Base_Stop_IT(&htim2); //Stop the timer
  TIM2->CNT = 0; //Clear the counter

  /*Quitting from H or M setting modes*/
  M_SETTING = false; //minutes setting mode disable
  H_SETTING = false; //hours setting mode disable

  /*Disable the B_H and B_M interrupts*/
  HAL_NVIC_DisableIRQ(EXTI0_1_IRQn); //Disable the B_H interrupt
  NVIC_BM = false; //Disable the B_M interrupt

  /*Reset the all of LED*/
  HAL_GPIO_WritePin(GPIOA, H_3_Pin|M_0_Pin|M_5_Pin|M_4_Pin
                            |H_2_Pin|M_2_Pin|H_1_Pin|M_1_Pin|H_0_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(M_3_GPIO_Port, M_3_Pin, GPIO_PIN_RESET);

  /*Protection of RTC registers*/
  //RTC->ISR =~ RTC_ISR_INIT; //Disable init phase
  //RTC->WPR = 0xFE; //Disable write access for RTC registers (1)
  //RTC->WPR = 0x64; //Disable write access for RTC registers (2)

  /*Preparing to enter to the Low Power Sleep mode*/
  FLASH->ACR |= FLASH_ACR_SLEEP_PD; //Switching Flash memory off
  RCC->APB1ENR &= ~RCC_APB1ENR_TIM2EN; //Disable TIM2 clock
  //PWR -> CR |= PWR_CR_LPSDSR; //Regulator is forced in low-power mode

  Sleep = 1; //Low power sleep mode Enable
  /* USER CODE END TIM2_IRQn 1 */
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
