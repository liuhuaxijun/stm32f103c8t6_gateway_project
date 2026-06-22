#ifndef __INT_MQTTCLIENT_H__
#define __INT_MQTTCLIENT_H__

#include "Int_W5500.h"
#include "MQTTClient.h"
#include "socket.h"
#include "Com_Debug.h"

// 1. MQTT客户端初始化方法
void Int_MQTTClient_Init(void);

// 2. MQTT客户端接收消息，需要持续MQTTYield
void Int_MQTT_Refsh(void);

// 3. MQTT客户端发送消息方法
void Int_MQTTClient_Publish(uint8_t *msg);

// 4. MQTT客户端封装一个函数，用于别人注册回调
typedef void (*CallBack)(char *message);
void Int_MQTT_RegisterCallBack(CallBack cb);

#endif /* __INT_MQTTCLIENT_H__ */
