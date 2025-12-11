///* USER CODE BEGIN Header */
///**
//  ******************************************************************************
//  * @file           : main.c
//  * @brief          : Main program body
//  ******************************************************************************
//  * @attention
//  *
//  * Copyright (c) 2024 STMicroelectronics.
//  * All rights reserved.
//  *
//  * This software is licensed under terms that can be found in the LICENSE file
//  * in the root directory of this software component.
//  * If no LICENSE file comes with this software, it is provided AS-IS.
//  *
//  ******************************************************************************
//  */
///* USER CODE END Header */
///* Includes ------------------------------------------------------------------*/
//#include "main.h"
//#include "lcd.h"
//uint8_t can1RxData[8]={};
//uint8_t can2RxData[8] = {};
//CAN_HandleTypeDef hcan1;
//CAN_HandleTypeDef hcan2;
//
//
//
//
//CAN_TxHeaderTypeDef can1Tx;
//CAN_TxHeaderTypeDef can2Tx;
//
//CAN_RxHeaderTypeDef can1Rx;
//CAN_RxHeaderTypeDef can2Rx;
//
//CAN_FilterTypeDef can1Filter;
//CAN_FilterTypeDef can2Filter;
//
///* Private function prototypes -----------------------------------------------*/
//void SystemClock_Config(void);
//static void MX_GPIO_Init(void);
//static void MX_CAN1_Init(void);
//static void MX_CAN2_Init(void);
///* USER CODE BEGIN PFP */
//
//
//void can1TxFrame()
//{
//	can1Tx.IDE = CAN_ID_STD;
//	can1Tx.StdId = 0x01;
//	can1Tx.DLC = 8;
//	can1Tx.RTR = CAN_RTR_DATA;
//}
//
//void can2TxFrame()
//{
//	can2Tx.IDE = CAN_ID_STD;
//	can2Tx.StdId = 0x05;
//	can2Tx.DLC = 8;
//	can2Tx.RTR = CAN_RTR_DATA;
//}
//
//void can1RxFilter()
//{
//	can1Filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
//	can1Filter.FilterBank 			= 3;
//	can1Filter.FilterMode 			= CAN_FILTERMODE_IDLIST;
//	can1Filter.FilterScale 			= CAN_FILTERSCALE_32BIT;
//	can1Filter.FilterIdHigh 		= 0x05 << 5;
//	can1Filter.FilterIdLow 			= 0;
//	can1Filter.FilterActivation     = CAN_FILTER_ENABLE;
//	HAL_CAN_ConfigFilter(&hcan1,&can1Filter);
//}
//
//void can2RxFilter()
//{
//	can2Filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
//	can2Filter.FilterBank 			= 0;
//	can2Filter.FilterMode 			= CAN_FILTERMODE_IDLIST;
//	can2Filter.FilterScale 			= CAN_FILTERSCALE_32BIT;
//	can2Filter.FilterIdHigh 		= 0x01 << 5;
//	can2Filter.FilterIdLow 			= 0;
//	can2Filter.FilterActivation     = CAN_FILTER_ENABLE;
//	HAL_CAN_ConfigFilter(&hcan2,&can2Filter);
//}
//
//
//int main(void)
//{
//  HAL_Init();
// SystemClock_Config();
//  MX_GPIO_Init();
//  MX_CAN1_Init();
//  MX_CAN2_Init();
//  lcdInitialize();
//  can1TxFrame();
//  can1RxFilter();
//  can2TxFrame();
//  can2RxFilter();
//  uint32_t txMailBox = CAN_TX_MAILBOX0;
//  uint32_t rxFifo = CAN_RX_FIFO0;
//  HAL_CAN_Start(&hcan1);		//start CAN1
//  HAL_CAN_Start(&hcan2);		// start CAN2
//  uint8_t msg01[8] = {'I',' ','A','M',' ','0', '1', ' '};
//  uint8_t msg05[8] = {'I',' ','A','M',' ','0', '5', ' '};
//
//
//  while (1)
//  {
//	  for(uint32_t x = 0; x< 200000; x++);
//	  HAL_CAN_AddTxMessage(&hcan1,&can1Tx,msg01,&txMailBox);
//	  for(uint32_t x = 0; x< 200000; x++);
//	  HAL_CAN_GetRxMessage(&hcan2,rxFifo, &can2Rx,can2RxData);
//	  lcdSetCursor(1,0);
//	  lcdString("can2RX:");
//	  lcdString(can2RxData);
//	  for(uint32_t x = 0; x< 200000; x++);
//	  HAL_CAN_AddTxMessage(&hcan2,&can2Tx,msg05,&txMailBox);
//	  for(uint32_t x = 0; x< 200000; x++);
//	  HAL_CAN_GetRxMessage(&hcan1,rxFifo, &can1Rx,can1RxData);
//	  lcdSetCursor(2,0);
//	  lcdString("can1RX:");
//	  lcdString(can1RxData);
//
//  }
//
//}
//
///**
//  * @brief System Clock Configuration
//  * @retval None
//  */
//void SystemClock_Config(void)
//{
//  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
//  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
//
//  /** Configure the main internal regulator output voltage
//  */
//  __HAL_RCC_PWR_CLK_ENABLE();
//  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
//
//  /** Initializes the RCC Oscillators according to the specified parameters
//  * in the RCC_OscInitTypeDef structure.
//  */
//  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
//  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
//  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
//  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
//  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
//  {
//    Error_Handler();
//  }
//
//  /** Initializes the CPU, AHB and APB buses clocks
//  */
//  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
//                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
//  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
//  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
//  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
//  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
//
//  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
//  {
//    Error_Handler();
//  }
//}
//
///**
//  * @brief CAN1 Initialization Function
//  * @param None
//  * @retval None
//  */
//static void MX_CAN1_Init(void)
//{
//
//  /* USER CODE BEGIN CAN1_Init 0 */
//
//  /* USER CODE END CAN1_Init 0 */
//
//  /* USER CODE BEGIN CAN1_Init 1 */
//
//  /* USER CODE END CAN1_Init 1 */
//  hcan1.Instance = CAN1;
//  hcan1.Init.Prescaler = 8;
//  hcan1.Init.Mode = CAN_MODE_NORMAL;
//  hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
//  hcan1.Init.TimeSeg1 = CAN_BS1_2TQ;
//  hcan1.Init.TimeSeg2 = CAN_BS2_1TQ;
//  hcan1.Init.TimeTriggeredMode = DISABLE;
//  hcan1.Init.AutoBusOff = DISABLE;
//  hcan1.Init.AutoWakeUp = DISABLE;
//  hcan1.Init.AutoRetransmission = DISABLE;
//  hcan1.Init.ReceiveFifoLocked = DISABLE;
//  hcan1.Init.TransmitFifoPriority = DISABLE;
//  if (HAL_CAN_Init(&hcan1) != HAL_OK)
//  {
//    Error_Handler();
//  }
//  /* USER CODE BEGIN CAN1_Init 2 */
//
//  /* USER CODE END CAN1_Init 2 */
//
//}
//
///**
//  * @brief CAN2 Initialization Function
//  * @param None
//  * @retval None
//  */
//static void MX_CAN2_Init(void)
//{
//
//  /* USER CODE BEGIN CAN2_Init 0 */
//
//  /* USER CODE END CAN2_Init 0 */
//
//  /* USER CODE BEGIN CAN2_Init 1 */
//
//  /* USER CODE END CAN2_Init 1 */
//  hcan2.Instance = CAN2;
//  hcan2.Init.Prescaler = 8;
//  hcan2.Init.Mode = CAN_MODE_NORMAL;
//  hcan2.Init.SyncJumpWidth = CAN_SJW_1TQ;
//  hcan2.Init.TimeSeg1 = CAN_BS1_2TQ;
//  hcan2.Init.TimeSeg2 = CAN_BS2_1TQ;
//  hcan2.Init.TimeTriggeredMode = DISABLE;
//  hcan2.Init.AutoBusOff = DISABLE;
//  hcan2.Init.AutoWakeUp = DISABLE;
//  hcan2.Init.AutoRetransmission = DISABLE;
//  hcan2.Init.ReceiveFifoLocked = DISABLE;
//  hcan2.Init.TransmitFifoPriority = DISABLE;
//  if (HAL_CAN_Init(&hcan2) != HAL_OK)
//  {
//    Error_Handler();
//  }
//  /* USER CODE BEGIN CAN2_Init 2 */
//
//  /* USER CODE END CAN2_Init 2 */
//
//}
//
///**
//  * @brief GPIO Initialization Function
//  * @param None
//  * @retval None
//  */
//static void MX_GPIO_Init(void)
//{
//  GPIO_InitTypeDef GPIO_InitStruct = {0};
///* USER CODE BEGIN MX_GPIO_Init_1 */
///* USER CODE END MX_GPIO_Init_1 */
//
//  /* GPIO Ports Clock Enable */
//  __HAL_RCC_GPIOC_CLK_ENABLE();
//  __HAL_RCC_GPIOB_CLK_ENABLE();
//
//  /*Configure GPIO pin Output Level */
//  HAL_GPIO_WritePin(GPIOC, CAN1_STB_Pin|CAN2_STB_Pin, GPIO_PIN_RESET);
//
//  /*Configure GPIO pins : CAN1_STB_Pin CAN2_STB_Pin */
//  GPIO_InitStruct.Pin = CAN1_STB_Pin|CAN2_STB_Pin;
//  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
//  GPIO_InitStruct.Pull = GPIO_NOPULL;
//  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
//  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
//
///* USER CODE BEGIN MX_GPIO_Init_2 */
///* USER CODE END MX_GPIO_Init_2 */
//}
//
///* USER CODE BEGIN 4 */
//
///* USER CODE END 4 */
//
///**
//  * @brief  This function is executed in case of error occurrence.
//  * @retval None
//  */
//void Error_Handler(void)
//{
//  /* USER CODE BEGIN Error_Handler_Debug */
//  /* User can add his own implementation to report the HAL error return state */
//  __disable_irq();
//  while (1)
//  {
//  }
//  /* USER CODE END Error_Handler_Debug */
//}
//
//#ifdef  USE_FULL_ASSERT
///**
//  * @brief  Reports the name of the source file and the source line number
//  *         where the assert_param error has occurred.
//  * @param  file: pointer to the source file name
//  * @param  line: assert_param error line source number
//  * @retval None
//  */
//void assert_failed(uint8_t *file, uint32_t line)
//{
//  /* USER CODE BEGIN 6 */
//  /* User can add his own implementation to report the file name and line number,
//     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
//  /* USER CODE END 6 */
//}
//#endif /* USE_FULL_ASSERT */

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
#include "lcd.h"
//uint8_t can1RxData[8]={};
//uint8_t can2RxData[8] = {};
uint16_t adcrec=0;
uint16_t result=0;
CAN_HandleTypeDef hcan1;
CAN_HandleTypeDef hcan2;




CAN_TxHeaderTypeDef can1Tx;
CAN_TxHeaderTypeDef can2Tx;

CAN_RxHeaderTypeDef can1Rx;
CAN_RxHeaderTypeDef can2Rx;

CAN_FilterTypeDef can1Filter;
CAN_FilterTypeDef can2Filter;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_CAN1_Init(void);
static void MX_CAN2_Init(void);
/* USER CODE BEGIN PFP */


void can1TxFrame()
{
	can1Tx.IDE = CAN_ID_STD;
	can1Tx.StdId = 0x01;
	can1Tx.DLC = 2;
	can1Tx.RTR = CAN_RTR_DATA;
}

void can2TxFrame()
{
	can2Tx.IDE = CAN_ID_STD;
	can2Tx.StdId = 0x05;
	can2Tx.DLC = 8;
	can2Tx.RTR = CAN_RTR_DATA;
}

void can1RxFilter()
{
	can1Filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
	can1Filter.FilterBank 			= 3;
	can1Filter.FilterMode 			= CAN_FILTERMODE_IDLIST;
	can1Filter.FilterScale 			= CAN_FILTERSCALE_32BIT;
	can1Filter.FilterIdHigh 		= 0x05 << 5;
	can1Filter.FilterIdLow 			= 0;
	can1Filter.FilterActivation     = CAN_FILTER_ENABLE;
	HAL_CAN_ConfigFilter(&hcan1,&can1Filter);
}

void can2RxFilter()
{
	can2Filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
	can2Filter.FilterBank 			= 0;
	can2Filter.FilterMode 			= CAN_FILTERMODE_IDLIST;
	can2Filter.FilterScale 			= CAN_FILTERSCALE_32BIT;
	can2Filter.FilterIdHigh 		= 0x01 << 5;
	can2Filter.FilterIdLow 			= 0;
	can2Filter.FilterActivation     = CAN_FILTER_ENABLE;
	HAL_CAN_ConfigFilter(&hcan2,&can2Filter);
}
void adc_init(){
	RCC->AHB1ENR |=(1<<2);//ENABLE GPIOC CLK
	GPIOC->MODER &=~(3<<12);//CLEAR PIN MODE FOR PC6 LED
	GPIOC->MODER |=(1<<12);//SET PIN TO OP MODE -01 SET BIT 12

	//SET UP PIN PC2 FOR ANALOG INPUT
	RCC->AHB1ENR |=(1<<2);//ENABLE GPIOC CLK
	GPIOC->MODER &=~(3<<4);//CLEAR PIN MODE FOR PC2 POT
	GPIOC->MODER |=(3<<4);// SET PIN TO ANALOG MODE -11

	//SETUP ADC1
	RCC->APB2ENR|=(1<<8);//ENABLE ADC1 CLK -ADC1 IS CNCTED TO APB2 BUS
	ADC1->CR2=0;//0:DISABLE ADC CONV AND GO TO POWER DOWN MODE

	//ADC REG SEQUENCE REGISTER 3
	//SQR3 -ITS 4:0 SQ1[4:0]: 1ST COV IN REG SEQ
	ADC1->SQR3|=(0xC<<00);//CONV SEQ STARTS AT CH 1

	//SQR1 IS 0000:1 CONVERSION
	ADC1->SQR1=0;//CONV SEQ LENGTH IS 1
	ADC1->CR2|=1;//ENABLE ADC1
}

int main(void)
{
  HAL_Init();
SystemClock_Config();
  MX_GPIO_Init();
  MX_CAN1_Init();
  MX_CAN2_Init();
  lcdInitialize();
  can1TxFrame();
  can1RxFilter();
  can2TxFrame();
  can2RxFilter();
  adc_init();
  uint32_t txMailBox = CAN_TX_MAILBOX0;
  uint32_t rxFifo = CAN_RX_FIFO0;
  HAL_CAN_Start(&hcan1);		//start CAN1
  HAL_CAN_Start(&hcan2);		// start CAN2
//  uint8_t msg01[8] = {'I',' ','A','M',' ','0', '1', ' '};
//  uint8_t msg05[8] = {'I',' ','A','M',' ','0', '5', ' '};


  while (1)
  {
	  ADC1->CR2|=(1<<30);//START A CONV AT REG CHANNEL
	  while(!(ADC1->SR&2)){}//WAIT FOR CONV CMPLT
	  result=ADC1->DR;//READ CONV RESULT
	  for(uint32_t x = 0; x< 200000; x++);
	  HAL_CAN_AddTxMessage(&hcan1,&can1Tx,&result,&txMailBox);
	  for(uint32_t x = 0; x< 200000; x++);
	  HAL_CAN_GetRxMessage(&hcan2,rxFifo, &can2Rx,&adcrec);
	  lcdSetCursor(1,0);
	  lcdString("can2RX:");
	  lcdString(adcrec);
//	  for(uint32_t x = 0; x< 200000; x++);
//	  HAL_CAN_AddTxMessage(&hcan2,&can2Tx,msg05,&txMailBox);
//	  for(uint32_t x = 0; x< 200000; x++);
//	  HAL_CAN_GetRxMessage(&hcan1,rxFifo, &can1Rx,can1RxData);
//	  lcdSetCursor(2,0);
//	  lcdString("can1RX:");
//	  lcdString(can1RxData);

  }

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
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief CAN1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_CAN1_Init(void)
{

  /* USER CODE BEGIN CAN1_Init 0 */

  /* USER CODE END CAN1_Init 0 */

  /* USER CODE BEGIN CAN1_Init 1 */

  /* USER CODE END CAN1_Init 1 */
  hcan1.Instance = CAN1;
  hcan1.Init.Prescaler = 8;
  hcan1.Init.Mode = CAN_MODE_NORMAL;
  hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan1.Init.TimeSeg1 = CAN_BS1_2TQ;
  hcan1.Init.TimeSeg2 = CAN_BS2_1TQ;
  hcan1.Init.TimeTriggeredMode = DISABLE;
  hcan1.Init.AutoBusOff = DISABLE;
  hcan1.Init.AutoWakeUp = DISABLE;
  hcan1.Init.AutoRetransmission = DISABLE;
  hcan1.Init.ReceiveFifoLocked = DISABLE;
  hcan1.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN1_Init 2 */

  /* USER CODE END CAN1_Init 2 */

}

/**
  * @brief CAN2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_CAN2_Init(void)
{

  /* USER CODE BEGIN CAN2_Init 0 */

  /* USER CODE END CAN2_Init 0 */

  /* USER CODE BEGIN CAN2_Init 1 */

  /* USER CODE END CAN2_Init 1 */
  hcan2.Instance = CAN2;
  hcan2.Init.Prescaler = 8;
  hcan2.Init.Mode = CAN_MODE_NORMAL;
  hcan2.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan2.Init.TimeSeg1 = CAN_BS1_2TQ;
  hcan2.Init.TimeSeg2 = CAN_BS2_1TQ;
  hcan2.Init.TimeTriggeredMode = DISABLE;
  hcan2.Init.AutoBusOff = DISABLE;
  hcan2.Init.AutoWakeUp = DISABLE;
  hcan2.Init.AutoRetransmission = DISABLE;
  hcan2.Init.ReceiveFifoLocked = DISABLE;
  hcan2.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN2_Init 2 */

  /* USER CODE END CAN2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, CAN1_STB_Pin|CAN2_STB_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : CAN1_STB_Pin CAN2_STB_Pin */
  GPIO_InitStruct.Pin = CAN1_STB_Pin|CAN2_STB_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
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

#ifdef  USE_FULL_ASSERT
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
