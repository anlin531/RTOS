#include "tinyOS.h"



void tEventInit(tEvent * event, tEventType type)
{
	event->type = tEventTypeUnknow;
	tListInit(&event->waitList);
}


//事件等待接口
void tEventWait(tEvent * ecent, tTask * task, void * msg, uint32_t state, uint32_t timeout)
{
	uint32_t status = tTaskEnterCritical();
	
	task->state |= state;
	task->waitEvent = event;
	task->eventMsg = msg;
	task->waitEventResult = tErrorNoError;
	
	tTaskSchedUnRdy(task);
	
	tListAddLast(&event->waitList, &task->linkNode);
	
	if(timeout)
	{
		tTimeTaskWait(task,timeout);
		
	}
	
	tTaskExitCritical(status);
}

//从事件队列中唤醒任务
tTask * tEventWake(tEvent * event, void * msg, uint32_t result)
{
	tNode * node;
	tTask * task = (tTask *)0;
	
	uint32_t status = tTaskEnterCritical();
	
	if((node = tListRemoveFirst(&event->waitList)) != (tNode *)0)
	{
		task = (tTask*)tNodeParent(node, tTask, linkNode);
		task->waitEvent = (tEvent *)0;
		task->eventMsg = msg;
		task->waitEventResult = result;
		task->state &= ~TINYOS_TASK_WAIT_MASK;
		
		if(task->delayTicks != 0)
		{
			tTimeTaskWakeUp(task);
			
		}
		tTaskSchedRdy(task);
	}
	
	
	tTaskExitCritical(status);
}

//从事件队列中强制移除任务
void tEventRemoveTask(tTask * task, void * msg, uint32_t result)
{
	uint32_t status = tTaskEnterCritical();
	
	tListRemove(&task->waitEvent->waitList, &task->linkNode);
	
	task->waitEvent = (tEvent *)0;
	task->eventMsg = msg;
	task->waitEventResult = result;
	task->state &= ~TINYOS_TASK_WAIT_MASK;
	
	
	tTaskExitCritical(status);

}




























