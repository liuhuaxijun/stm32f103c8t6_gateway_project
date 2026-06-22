#ifndef __APP_TASK1_H__
#define __APP_TASK1_H__

#include "FreeRTOS.h"
#include "task.h"
#include "Int_MQTTClient.h"
#include "cJSON.h"
#include "Int_Modbus.h"


// 任务1的回调函数
void task1(void *params);



#endif /* __APP_TASK1_H__ */
