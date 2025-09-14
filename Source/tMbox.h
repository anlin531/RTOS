#ifndef __TMBOX_H
#define  __TMBOX_H

#include  "tEvent.h"

#define tMBOXSendNormal     0x00
#define tMBOXSendFront      0x01
typedef struct _tMbox
{
	tEvent event;
	uint32_t count;       //消息数
	uint32_t read;        //读索引
	uint32_t write;				//写索引
	uint32_t maxCount;    //最大可容纳消息数量
	void ** msgBuffer;    //消息缓冲区
}tMbox;

typedef struct _tMboxInfo{
	uint32_t count;
	uint32_t maxCount;
	uint32_t taskCount;
}tMboxInfo;



void tMboxInit(tMbox * mbox, void **msgBuffer, uint32_t maxCount);
void tEventWait (tEvent * event, tTask * task, void * msg, uint32_t state, uint32_t timeout);
tTask * tEventWakeUp (tEvent * event, void * msg, uint32_t result);

void tEventRemoveTask (tTask * task, void * msg, uint32_t result);
//事件控制块清空
uint32_t tEventRemoveAll(tEvent * event, void * msg, uint32_t result);
//获取任务控制块中等待的任务数量
uint32_t tEventWaitCount(tEvent * event);

//清空邮箱
void tMboxFlush(tMbox * mbox);
//删除邮箱
uint32_t tMboxDestory(tMbox * mbox);

//邮箱状态查询
void tMboxGetInfo(tMbox * mbox, tMboxInfo * info);











#endif
