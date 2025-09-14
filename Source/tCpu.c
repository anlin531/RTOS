#include "tinyOS.h"
#include "ARMCM3.h"


void tSetSysTickPeriod(uint32_t ms)
{
	SysTick->LOAD = ms * SystemCoreClock / 1000 -1;
	NVIC_SetPriority(SysTick_IRQn, (1 << __NVIC_PRIO_BITS) - 1); //设置为最低优先级
	SysTick->VAL=0; //当前值寄存器，存储当前的计数
	SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
	                SysTick_CTRL_TICKINT_Msk |
	                SysTick_CTRL_ENABLE_Msk;
}



void SysTick_Handler()
{
	tTaskSystemTickHandler();
}



