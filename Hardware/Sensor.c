#include "stm32f10x.h"                  // Device header


/*
传感器位置		STM32引脚
左1 (最左)	 =	  PB11
左2			 =	  PB10
右1			 =	  PB12
右2 (最右)	 =	  PB13
*/


void Sensor_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	
	

}

void Sensor_Read(uint8_t *L1, uint8_t *L2, uint8_t *R1, uint8_t *R2)
{
	*L1 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11);
	*L2 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_10);
	*R1 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12);
	*R2 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13);


}


