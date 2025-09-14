/*****

	互斥信号量头文件
	
*****/

#ifndef TMUTEX_H
#define TMUTEX_H

#include "tEvent.h"

// 定义互斥信号量结构体
typedef struct _tMutex
{
    tEvent event;               // 事件对象，用于实现任务的等待和通知机制
    uint32_t lockedCount;       // 互斥信号量锁定次数，用于支持嵌套锁定
    tTask * owner;              // 指向当前拥有该互斥信号量的任务
    uint32_t ownerOriginalPrio; // 当前拥有该互斥信号量的任务原始优先级
} tMutex;

// 定义互斥信号量信息结构体
typedef struct _tMutexInfo
{
    uint32_t taskCount;         // 等待该互斥信号量的任务数
    uint32_t ownerPrio;         // 当前拥有该互斥信号量的任务优先级
    uint32_t inheritedPrio;     // 当前拥有该互斥信号量的任务继承的最高优先级
    tTask * owner;              // 指向当前拥有该互斥信号量的任务
    uint32_t lockedCount;       // 互斥信号量锁定次数，用于支持嵌套锁定
} tMutexInfo;

// 函数声明
void tMutexInit(tMutex * mutex);                                                // 初始化互斥信号量
uint32_t tMutexWait(tMutex * mutex, uint32_t waitTicks);                        // 等待互斥信号量
uint32_t tMutexNoWaitGet(tMutex * mutex);                                       // 非阻塞获取互斥信号量
uint32_t tMutexNotify(tMutex * mutex);                                          // 通知互斥信号量
uint32_t tMutexInfoDestroy(tMutex * mutex);                                     // 销毁互斥信号量
void tMutexGetInfo(tMutex * mutex, tMutexInfo * info);                          // 获取互斥信号量信息

#endif
