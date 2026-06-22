#ifndef __INT_W5500_H__
#define __INT_W5500_H__


#include "wizchip_conf.h"
#include "gpio.h"
#include "Com_Delay.h"
#include "w5500.h"
#include "socket.h"
#include "Com_Debug.h"
#include "stdio.h"


// 1. 让w5500加入到局域网
void Int_W5500_Init(void);


//2.封装一个函数,用于持续判断通道状态!!!!!!
HAL_StatusTypeDef Int_W5500_GetSockectStatus(void);

//3.封装一个方法,用于发送数据
void Int_W5500_Send(uint8_t * buffers,uint16_t length);


#endif /* __INT_W5500_H__ */
