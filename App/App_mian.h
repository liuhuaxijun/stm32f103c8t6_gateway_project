#ifndef __APP_MIAN_H__
#define __APP_MIAN_H__

#include "FreeRTOS.h"
#include "task.h"
#include "App_Task1.h"
#include "App_Task2.h"

// 此方法用于创建任务，开启调度器   
void App_Main_Start(void);

#endif /* __APP_MIAN_H__ */
