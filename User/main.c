#include "stm32f10x.h"                  // Device header
#include "PWM.h"
#include "Motor.h"
#include "USART.h"
#include "Delay.h"
#include "OLED.h"
#include "Sensor.h"
#include "Tracker.h"
#include "Avoid.h"
uint8_t L1, L2, R1, R2;
uint8_t avoid_left, avoid_right;
int main(void)
{
	
	PWM_Init();
	Motor_Init(); 
	Sensor_Init();
	Tracker_Init();
	OLED_Init();
	Avoid_Init();
	OLED_ShowString(1, 1, "L R");
	
	while(1)
	{
		Avoid_Read(&avoid_left,&avoid_right);
		
		OLED_ShowNum(2, 1, avoid_left, 1);
		OLED_ShowNum(2, 4, avoid_right, 1);
		
		if(avoid_left == 0 || avoid_right == 0)
		{
			if(avoid_left == 0 && avoid_right == 1)  //右边检测到障碍物，左转
			{
				Motor_SetSpeed(30, 20);
			
			}
			else if(avoid_left == 1 && avoid_right == 0) //左边检测到障碍物，右转
			{
				Motor_SetSpeed(20, 30);
			}
			else if(avoid_left == 0 && avoid_right == 0) //两边检测到障碍物，后退+转弯
			{
				Motor_SetSpeed(-20, -20);
				Delay_ms(500);
				Motor_SetSpeed(-20, 20);
				Delay_ms(500);
			}
					
		}
		else
		{
			Tracker_Control();

		}
												
		
		
		uint8_t L1, L2, R1, R2;
		Sensor_Read(&L1, &L2, &R1, &R2);
		
		OLED_ShowNum(3, 1, L1, 1);
		OLED_ShowNum(3, 4, L2, 1);
		OLED_ShowNum(3, 7, R1, 1);
		OLED_ShowNum(3, 10, R2, 1);
		
		
		Delay_ms(50);
	}
}

