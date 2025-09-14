#include "tinyOS.h"
#include "ARMCM3.h"

tTask *currentTask;
tTask *nextTask;

tTask *idleTask;

tBitmap taskPrioBitmap;
tList  taskTable[TINYOS_PRO_COUNT];
tList tTaskDelayList;
uint8_t schedLockCount=0;



//²éÕÒ×î¸ßÓÅÏÈ¼¶ÈÎÎñ
tTask * tTaskHighestReady(void)
{
	uint32_t highestPrio = tBitmapGetFirstSet(&taskPrioBitmap);
	tNode * node = tListFirst(&taskTable[highestPrio]);
	return tNodeParent(node, tTask, linkNode);
}


//µ÷¶È´¦Àíº¯Êý
void tTaskSched()
{
	
	tTask * tempTask;
	uint32_t status = tTaskEnterCritical();
	
	if(schedLockCount >0)
	{
		tTaskExitCritical(status);
		return;
	}
	
	tempTask = tTaskHighestReady();
	if(tempTask != currentTask)
	{
		nextTask = tempTask;
		tTaskSwitch();
	}
	
	
	tTaskExitCritical(status);
}



//µ÷¶ÈËø³õÊ¼»¯
void tTaskSchedInit(void)
{
	int i=0;
	schedLockCount = 0;
	tBitmapInit(&taskPrioBitmap);
	for(i=0;i<TINYOS_PRO_COUNT;i++)
	{
		tListInit(&taskTable[i]);
	}
}


//¿ªµ÷¶ÈËø
void tTaskSchedDisable(void)
{
	uint32_t status=tTaskEnterCritical();
	
	if(schedLockCount < 255)
	{
		schedLockCount++;
	}
	tTaskExitCritical(status);
}

//¹Øµ÷¶ÈËø
void tTaskSchedEnable(void)
{
	uint32_t status = tTaskEnterCritical();
	
	if(schedLockCount>0)
	{
		if(--schedLockCount == 0)
		{
			tTaskSched();
		}
	}
	

}


//¾ÍÐ÷¶ÓÁÐµÄ²åÈë
void tTaskSchedRdy(tTask * task)
{
	tListAddFirst(&(taskTable[task->prio]), &(task->linkNode));
	tBitmapSet(&taskPrioBitmap, task->prio);
}

//¾ÍÐ÷¶ÓÁÐµÄÒÆ³ý
void tTaskSchedUnRdy(tTask * task)
{
	tListRemove(&(taskTable[task->prio]), &(task->linkNode));
	if(tListCount(&taskTable[task->prio]) == 0)
	{
		tBitmapClear(&taskPrioBitmap, task->prio);
	}

}


void tTaskScheRemove(tTask * task)
{
	tListRemove(&(taskTable[task->prio]), &(task->linkNode));
	if(tListCount(&taskTable[task->prio]) == 0)
	{
		tBitmapClear(&taskPrioBitmap, task->prio);
	}

}

//´ÓÑÓÊ±¶ÓÁÐÖÐÒÆ³ý
void tTimeTaskRemove(tTask * task)
{
	tListRemove(&tTaskDelayList, &(task->delayNode));
}



//void delay(int count)
//{
//	while(--count >0);
//}

tTask tTaskIdle;
//¿ÕÏÐÈÎÎñ
void idleTaskEntry(void * param)
{
	while(1)
	{
		
	}
}


//ÑÓÊ±¶ÓÁÐ³õÊ¼»¯
void tTaskDelayInit(void)
{
	tListInit(&tTaskDelayList);
}

//ÑÓÊ±¶ÓÁÐ²åÈë
void tTimeTaskWait(tTask * task, uint32_t ticks)
{
		task->delayTicks = ticks;
	  tListAddLast(&tTaskDelayList, &(task->delayNode));
	  task->state |= TINYOS_TASK_STATE_DELAYED;
}


//ÑÓÊ±¶ÓÁÐµÄÒÆ³ý
void tTimeTaskWakeUp(tTask * task)
{
	tListRemove(&tTaskDelayList, &(task->delayNode));
	task->state &= ~TINYOS_TASK_STATE_DELAYED;
}





void tTaskSystemTickHandler()
{
	tNode * node;
	uint32_t status = tTaskEnterCritical();
	for(node = tTaskDelayList.headNode.nextNode; node!=&(tTaskDelayList.headNode); node=node->nextNode)
	{
		tTask * task = tNodeParent(node, tTask, delayNode);
		if(--task->delayTicks == 0)
		{
			tTimeTaskWakeUp(task);
			tTaskSchedRdy(task);
		}

	}
	
	if(--currentTask->slice == 0)
	{
		if(tListCount(&taskTable[currentTask->prio]) > 0)
		{
			tListRemoveFirst(&taskTable[currentTask->prio]);
			tListAddLast(&taskTable[currentTask->prio], &(currentTask->linkNode));
			currentTask->slice = TINYOS_SLICE_MAX;
		}
	}
	
	tTaskExitCritical(status);
	tTaskSched();
	
}





tTaskStack idleTaskEnv[TINYOS_IDLETASK_STACK_SIZE];

int main()
{
	tTaskSchedInit();  //µ÷¶ÈÆ÷³õÊ¼»¯
	tTaskDelayInit();  //ÑÓÊ±ÁÐ±í³õÊ¼»
	tInitApp();
	tTaskInit (&tTaskIdle,idleTaskEntry,(void *)0,TINYOS_PRO_COUNT-1, &idleTaskEnv[TINYOS_IDLETASK_STACK_SIZE]);
	idleTask = &tTaskIdle;
	nextTask = tTaskHighestReady ();
	
	tTaskRunFirst();
	
	return 0;
	
	
}
