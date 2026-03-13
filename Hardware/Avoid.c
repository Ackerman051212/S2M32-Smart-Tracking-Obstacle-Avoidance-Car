#include "stm32f10x.h"                  // Device header


void Avoid_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14 | GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOC,&GPIO_InitStructure);
	
	
}

void Avoid_Read(uint8_t *left, uint8_t *right)
{
	*left = GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_15);
	
	*right = GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_14);


}

