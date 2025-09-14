 #include "tinyOS.h"


tTask tTask1;
tTask tTask2;
tTask tTask3;
tTask tTask4;
tTaskStack task1Env[1024];
tTaskStack task2Env[1024];
tTaskStack task3Env[1024];
tTaskStack task4Env[1024];

tMbox mbox1;
tMbox mbox2;
void * mbox1MsgBuffer[20];
void * mbox2MsgBuffer[20];

uint32_t msg[20];
typedef uint8_t (*tBlock)[100];
uint8_t mem1[20][100];
tMemBlock memBlock1;


void delay()
{
	int i=0;
	for(i=0;i<0xFF;i++){}
}

int task1Flag=0;
int shareCount;
int firstSet;


void task1DestroyFunc(void * param)
{
	task1Flag = 0;
}


//task1入口函数
void task1Entry(void * param)
{
	uint8_t i;
	tBlock block[20];
	tSetSysTickPeriod(10);
	tMemBlockInit(&memBlock1 , (uint8_t *)mem1, 100, 20);
	
	for(i=0;i<20;i++)
	{
		tMemBlockWait(&memBlock1, (uint8_t **)&block[i], 0);
	}
	tTaskDelay(2);
	for(i=0;i<20;i++)
	{
		memset(block[i], i, 100);
		tMemBlockNotify(&memBlock1, (uint8_t *)block[i]);
		tTaskDelay(2);
	}
	while(1)
	{
		task1Flag = 0;
		tTaskDelay(1);
		task1Flag = 1;
		tTaskDelay(1);
	}

	
}

//task2入口函数
int task2Flag=0;
void task2Entry(void * param)
{
	while(1)
	{
		tBlock block;
		tMemBlockWait(&memBlock1, (uint8_t **)&block,0);
		task2Flag = *(uint8_t *)block;
	}

	
//	while(1)
//	{		 
//	
//		
//		
//		task2Flag = 0;
//		tTaskDelay(1);
//		task2Flag = 1;
//		tTaskDelay(1);

//	}
}

//task3入口函数
int task3Flag=0;
void task3Entry(void * param)
{

	while(1)
	{		

		
		task3Flag = 0;
		tTaskDelay(1);
		task3Flag = 1;
		tTaskDelay(1);
	}
}


int task4Flag=0;
void task4Entry(void * param)
{

	while(1)
	{		

		
		task4Flag = 0;
		tTaskDelay(1);
		task4Flag = 1;
		tTaskDelay(1);

	}
}

void tInitApp(void)
{
	tTaskInit (&tTask1,task1Entry,(void *)0x11111111,0, &task1Env[1024]);
	tTaskInit (&tTask2,task2Entry,(void *)0x22222222,1, &task2Env[1024]);
	tTaskInit (&tTask3,task3Entry,(void *)0x22222222,1, &task3Env[1024]);
	tTaskInit (&tTask4,task4Entry,(void *)0x44444444,1, &task4Env[1024]);
}















