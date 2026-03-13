#include "stm32f10x.h"                  // Device header
#include "Sensor.h"
#include "Motor.h"

void Tracker_Init(void)
{
	

}


/* L1 L2 R1 R2
   0  1  1  0   直行
   1  1  0  0	小车偏右 左轮减速/右轮加速
   0  0  1  1	小车偏左 左轮加速/右轮减速
   1  1  1  1   直行
   0  0  0  0   停车

*/
void Tracker_Control(void)
{
	uint8_t L1, L2, R1, R2;
	
	Sensor_Read(&L1, &L2, &R1, &R2);
	
	int left_speed = 0;
	int right_speed = 0;
	
	if(L1 == 0 && L2 == 1 && R1 == 1 && R2 == 0)
	{
		left_speed = 20 ;
		right_speed = 20;
	}
	else if(L1 == 1 && L2 == 1 && R1 == 0 && R2 == 0)
	{
		left_speed = 20 ;
		right_speed = 30;
	
	}
	else if(L1 == 0 && L2 == 0 && R1 == 1 && R2 == 1)
	{
		left_speed = 30 ;
		right_speed = 20;
	
	}
	else if(L1 == 1 && L2 == 1 && R1 == 1 && R2 == 1)
	{
		left_speed = 20 ;
		right_speed = 20;
	
	}
	else if(L1 == 0 && L2 == 0 && R1 == 0 && R2 == 0)
	{
		left_speed = 0 ;
		right_speed = 0;
	
	}
	else if(L1 == 1 && L2 == 1 && R1 == 1 && R2 == 0)
	{
		left_speed = 20 ;
		right_speed = 30;
	
	}
	else if(L1 == 0 && L2 == 1 && R1 == 1 && R2 == 1)
	{
		left_speed = 30 ;
		right_speed = 20;
	
	}

	Motor_SetSpeed(left_speed, right_speed);
}

