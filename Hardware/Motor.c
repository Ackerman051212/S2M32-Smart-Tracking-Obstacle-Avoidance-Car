#include "stm32f10x.h"                  // Device header
#include "PWM.h"



void Motor_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	GPIO_ResetBits(GPIOA, GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7);
	

	

}

/* A电机：AIN1 = PA5 AIN2 = PA4 
	   AIN1 = 0, AIN2 = 1  → 正转
       AIN1 = 1, AIN2 = 0  → 反转
       AIN1 = 0, AIN2 = 0  → 停止
       AIN1 = 1, AIN2 = 1  → 刹车
*/

void Motor_SetSpeed(int left_speed, int right_speed)
{
	if(left_speed > 0)
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_5);
		GPIO_SetBits(GPIOA, GPIO_Pin_4);
	}
	else if(left_speed < 0)
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_4);
		GPIO_SetBits(GPIOA, GPIO_Pin_5);
	}
	else
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_4 | GPIO_Pin_5);
	}
/*B电机：BIN1 = PA6 BIN2 = PA7
		 BIN1 = 1, BIN2 = 0  → 正转
         BIN1 = 0, BIN2 = 1  → 反转
         BIN1 = 0, BIN2 = 0  → 停止
         BIN1 = 1, BIN2 = 1  → 刹车
*/
	
	
	if(right_speed > 0)
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_7);
		GPIO_SetBits(GPIOA, GPIO_Pin_6);
	}
	else if(left_speed < 0)
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_6);
		GPIO_SetBits(GPIOA, GPIO_Pin_7);
	}
	else
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_6 | GPIO_Pin_7);
	}
	
	int left_crr;
	if(left_speed >= 0)
	{
		left_crr = left_speed ;	
	}
	else
	{
		left_crr = -left_speed ;
	}
	TIM_SetCompare2(TIM2, left_crr);
	
	int right_crr;
	if(right_speed >= 0)
	{
		right_crr = right_speed ;
	}
	else
	{
		right_crr = -right_speed ;
	}
	TIM_SetCompare3(TIM2, right_crr);
}


