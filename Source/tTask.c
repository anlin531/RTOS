#include "tinyOS.h"

// 初始化任务的函数
void tTaskInit(tTask * task, void (*entry)(void *), void *param, uint32_t prio, tTaskStack *stack)
{
	//硬件自动保存的内核寄存器
	*(--stack) = (unsigned long)(1 << 24);
	*(--stack) = (unsigned long)entry;
	*(--stack) = (unsigned long)0x14;
	*(--stack) = (unsigned long)0x12;
	*(--stack) = (unsigned long)0x3;
	*(--stack) = (unsigned long)0x2;
	*(--stack) = (unsigned long)0x1;
	*(--stack) = (unsigned long)param;

	//手动保存的寄存器
	*(--stack) = (unsigned long)0x11;
	*(--stack) = (unsigned long)0x10;
	*(--stack) = (unsigned long)0x9;
	*(--stack) = (unsigned long)0x8;
	*(--stack) = (unsigned long)0x7;
	*(--stack) = (unsigned long)0x6;
	*(--stack) = (unsigned long)0x5;
	*(--stack) = (unsigned long)0x4;


	task->stack = stack;
	task->slice = TINYOS_SLICE_MAX;
	task->delayTicks = 0;
	task->prio=prio;
	task->state = TINYOS_TASK_STATE_RDY;
	task->suspendCount = 0;
	task->clean = (void (*)(void *))0;
	task->cleanParam = (void *)0;
	task->requestDeleteFlag = 0;
	
	tNodeInit(&task->delayNode);
	tNodeInit(&(task->linkNode));
	
	tTaskSchedRdy(task);
}


void tTaskSuspend(tTask * task)
{
	uint32_t status = tTaskEnterCritical();
	if(!(task->state & TINYOS_TASK_STATE_DELAYED))
	{
		if(++task->suspendCount <= 1)  //第一次挂起
		{
			task->state |= TINYOS_TASK_STATE_SUSPEND;
			tTaskSchedUnRdy(task);   //从就绪队列移除
			if(task == currentTask)
			{
				tTaskSched();
			}
		}
	}
	tTaskExitCritical(status);
}
 
void tTaskWakeUp(tTask * task)
{
	uint32_t status = tTaskEnterCritical();
	
	if(task->state & TINYOS_TASK_STATE_SUSPEND)
	{
		if(--task->suspendCount == 0)
		{
			task->state &= ~TINYOS_TASK_STATE_SUSPEND;
			tTaskSchedRdy(task);
			tTaskSched();

		}
		
	}
	tTaskExitCritical(status);
}
//设置清除回调函数
void tTaskSetCleanCallFunc(tTask * task, void (*clean)(void * param), void * param)
{
	task->clean = clean;
	task->cleanParam = param;
	
}

//强制删除函数
void tTaskForceDelete(tTask * task)
{
	uint32_t status = tTaskEnterCritical();
	if(task->state & TINYOS_TASK_STATE_DELAYED)       //处于延时状态
	{
		tTimeTaskRemove(task);
	}
	else if(task->state & TINYOS_TASK_STATE_SUSPEND)  //处于运行或就绪状态
	{
		tTaskScheRemove(task);
	}
	if(task->clean)
	{
		task->clean(task->cleanParam);
	}
	if(currentTask == task)
	{
		tTaskSched();
	}
	tTaskExitCritical(status);
}

//请求删除标记函数
void tTaskRequestDelete(tTask * task)
{
	uint32_t status = tTaskEnterCritical();
	
	task->requestDeleteFlag = 1;     //设置标记，表示任务需要被删除
	
	tTaskExitCritical(status);
}

//检查是否删除
uint8_t tTaskIsRequestedDeleted(void)
{
	uint8_t delete;
	uint32_t status = tTaskEnterCritical();
	delete = currentTask->requestDeleteFlag;
	tTaskExitCritical(status);
	
	return delete;
}


//删除自己
void tTaskDeleteSelf(void)
{
	uint32_t status = tTaskEnterCritical();
	tTaskScheRemove(currentTask);
	if(currentTask->clean)
	{
		currentTask->clean(currentTask->cleanParam);
	}
	tTaskSched();
	tTaskExitCritical(status);
}



















