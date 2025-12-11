#include "main.h"
#include "lcd.h"
#include <stdbool.h>

CAN_HandleTypeDef hcan1;
CAN_HandleTypeDef hcan2;


CAN_TxHeaderTypeDef can1Tx;
CAN_TxHeaderTypeDef can2Tx;

CAN_RxHeaderTypeDef can1Rx;
CAN_RxHeaderTypeDef can2Rx;

CAN_FilterTypeDef can1Filter;
CAN_FilterTypeDef can2Filter;

uint8_t can1RxData[8]={};
uint8_t can2RxData[8] = {};
uint8_t RxData[8]={};
uint8_t rpm[8]={};
uint8_t txdata[8]={};
uint8_t dummy[8]={};


uint8_t data;
uint8_t count =0;
bool msg_received = 0;
uint8_t flag = 0;
uint8_t time =0;
uint8_t x = 10;
uint8_t flag2 = 4;

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_CAN1_Init(void);
static void MX_CAN2_Init(void);

void can1TxFrame()
{
	can1Tx.IDE = CAN_ID_STD;
	can1Tx.StdId = 0x01;
	//can1Tx.StdId = 0x03;
	can1Tx.DLC = 1;
	can1Tx.RTR = CAN_RTR_REMOTE;
}

void can2TxFrame()
{
	can2Tx.IDE = CAN_ID_STD;
	can2Tx.StdId = 0x045;
	can2Tx.DLC = 1;
	can2Tx.RTR = CAN_RTR_DATA;
}




void can1RxFilter()
{
	can1Filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
	can1Filter.FilterBank 			= 0;
	can1Filter.FilterMode 			= CAN_FILTERMODE_IDMASK;
	can1Filter.FilterScale 			= CAN_FILTERSCALE_32BIT;
	//can1Filter.FilterIdHigh 		= 0x01 << 5;
	can1Filter.FilterIdHigh 		= 0x045 << 5;//dummy
	can1Filter.FilterIdHigh 		= 0x132 << 5;//if abs is online send rpm
	can1Filter.FilterIdHigh 		= 0x165 << 5;// if sw1 pressed send 1; else 0
	can1Filter.FilterIdLow 			= 0;
	can1Filter.FilterMaskIdHigh 	= 0xFFF;
	can1Filter.FilterMaskIdLow 		= 0;
	can1Filter.FilterActivation     = CAN_FILTER_ENABLE;
	HAL_CAN_ConfigFilter(&hcan1,&can1Filter);
}

void can2RxFilter()
{
	can2Filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
	can2Filter.FilterBank 			= 0;
	can2Filter.FilterMode 			= CAN_FILTERMODE_IDMASK;
	can2Filter.FilterScale 			= CAN_FILTERSCALE_32BIT;
	can2Filter.FilterIdHigh 		= 0x01 << 5;
	can2Filter.FilterIdLow 			= 0;
	can2Filter.FilterMaskIdHigh 	= 0;
	can2Filter.FilterMaskIdLow 		= 0;
	can2Filter.FilterActivation     = CAN_FILTER_ENABLE;
	HAL_CAN_ConfigFilter(&hcan2,&can2Filter);
}

void delay(uint32_t n){
	RCC->APB1ENR |=(1<<0);//CLOCK ENABLE FOR TIM2
	TIM2->PSC = 16000;//PRESCALAR SET TO 16K
	TIM2->ARR = 1000;//AUTO RELOAD SET TO 1000;
	TIM2->CR1 |=(1<<0);//ENABLE THE COUNTER REGISTER
	// n REPRESENT THE DELAY I.E 1 FOR 1SEC DEALY AND 5 FOR 5 SECONDS DELAY ETC..
	for(uint32_t i =0;i<n;i++){
		while(!(TIM2->SR & (1<<0)));//WAIT UNTIL UIF(UPDATE INTERRUPT FLAG) IS SET
		TIM2->SR &=~(1<<0);//CLEAR THE FLAG
	}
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
	  uint32_t txMailBox = CAN_TX_MAILBOX0;
	  uint32_t rxFifo = CAN_RX_FIFO0;
	  HAL_CAN_Start(&hcan1);		//start CAN1
	  HAL_CAN_Start(&hcan2);		// start CAN2
	  //uint8_t msg05[] = "ABS";//CAN2
	  //uint8_t abs[]= "100";


	  RCC->AHB1ENR |=(1<<1);
	  GPIOB->MODER &=~(3<<14);
	  GPIOB->MODER &=~(3<<6);

	  HAL_CAN_Start(&hcan1);		//start CAN1
	  HAL_CAN_Start(&hcan2);

	  while (1)
	  {
		  time++;
		  count++;
		  txdata[0] = count;
		  delay(1);
		  HAL_CAN_AddTxMessage(&hcan1,&can1Tx,NULL,&txMailBox);
		  //delay(1);
		  HAL_CAN_GetRxMessage(&hcan2,rxFifo, &can2Rx,can2RxData);
		  //CAN_RTR_REMOTE
		  if(can2Rx.RTR == CAN_RTR_REMOTE){
			  while(time<3){
				  can2Tx.StdId = 0x045;
				  HAL_CAN_AddTxMessage(&hcan2,&can2Tx,txdata,&txMailBox);
				  if(HAL_CAN_GetRxMessage(&hcan1,rxFifo, &can1Rx,can1RxData)== HAL_OK){
					  msg_received = 1;
					  break;

				  }

			  }

			  if(msg_received){
				  HAL_CAN_AddTxMessage(&hcan2,&can2Tx,txdata,&txMailBox);
				  HAL_CAN_GetRxMessage(&hcan1,rxFifo, &can1Rx,dummy);
				  lcdSetCursor(1,0);
				  lcdString("ABS Onli->");
				  lcdPrintNumber(dummy[0],3);
				  //lcdString(can1RxData);
				  can1Tx.StdId = 0x132;
//				  HAL_CAN_Stop(&hcan2);
//				  HAL_CAN_Start(&hcan2);
				  HAL_CAN_AddTxMessage(&hcan2,&can2Tx,txdata,&txMailBox);
				  HAL_CAN_GetRxMessage(&hcan1,rxFifo, &can1Rx,rpm);
				  lcdSetCursor(2,0);
				  lcdString("RPM->");
				  lcdPrintNumber(rpm[0],3);
			  }
			  else if(!msg_received)
			  {
				  flag=2;
				  lcdSetCursor(1,0);
				  lcdString("ABS was Discon");
			  }



//			  lcdSetCursor(1,0);
//			  lcdString("Dummy:");
//			  //lcdString(can1RxData);
//			  lcdPrintNumber(can1RxData[0],3);
			  if(!(GPIOB->IDR &(1<<7))){
				  can2Tx.StdId = 0x165;
				  HAL_CAN_AddTxMessage(&hcan2,&can2Tx,&flag2,&txMailBox);
				  delay(1);
				  HAL_CAN_GetRxMessage(&hcan1,rxFifo, &can1Rx,RxData);
				  lcdString(" ");
				  lcdSetCursor(2,0);
				  lcdString("                   ");
				  lcdSetCursor(1,0);
				  				  lcdString("ONE                   ");


			  }
			  if(!(GPIOB->IDR &(1<<3))){
				  can2Tx.StdId = 0x165;
				  HAL_CAN_AddTxMessage(&hcan2,&can2Tx,&flag2,&txMailBox);
				  delay(1);
				  HAL_CAN_GetRxMessage(&hcan1,rxFifo, &can1Rx,RxData);
				  lcdSetCursor(2,0);
				  lcdString("Zero");
			  }
		  }

	  }


}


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


}


static void MX_CAN2_Init(void)
{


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
  HAL_GPIO_WritePin(GPIOC, STB1_Pin|STB2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : STB1_Pin STB2_Pin */
  GPIO_InitStruct.Pin = STB1_Pin|STB2_Pin;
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

