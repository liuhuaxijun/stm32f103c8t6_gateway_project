#include "Int_MQTTClient.h"

Network mqttNetwork;
#define SN 0 // socket 0

// MQTT服务器的IP地址和端口号
uint8_t MQTT_BROKER_IP[4] = {192, 168, 51, 60};
#define MQTT_BROKER_PORT 1883

// 订阅主题
#define CONSOLE_TO_GATEWAY "console_to_gateway"
#define GATEWAY_TO_CONSOLE "gateway_to_console"

CallBack g_callBack = NULL;

// 创建MQTT客户端需要的参数
MQTTClient client;
// 发送缓冲区
uint8_t mqtt_sendbuf[100];
// 接收缓冲区
uint8_t mqtt_readbuf[100];

// 创建通信通道，连接BROKER服务器
static void Int_MQTTClient_CreateSocketConnectBroker(void);

// 接收订阅消息回调
void recice_handler(MessageData *md);
// 创建MQTT客户端,连接到MQTT服务器
static void Int_MQTTClient_CreateMQTTClientConnectBroker(void);

// 1. MQTT客户端初始化方法
void Int_MQTTClient_Init(void)
{
    // 1.初始化以太网
    Int_W5500_Init();

    // 2. 通过W5500以太网,先连接到MQTT服务器
    Int_MQTTClient_CreateSocketConnectBroker();

    // 3. 创建MQTT客户端,连接到MQTT服务器
    Int_MQTTClient_CreateMQTTClientConnectBroker();
}

static void Int_MQTTClient_CreateSocketConnectBroker(void)
{
    // 1. 创建通道,w5500通信通道
    NewNetwork(&mqttNetwork, SN);

    // 2. 连接到MQTT服务器（broker）
    int connectResult = ConnectNetwork(&mqttNetwork, MQTT_BROKER_IP, MQTT_BROKER_PORT);
    if (connectResult == SOCK_OK)
    {
        // 连接成功
        COM_DEBUG_LN("socket连接broker成功");
    }
    else
    {
        // 连接失败
        COM_DEBUG_LN("socket连接broker失败");
    }
}

// 创建MQTT客户端,连接到MQTT服务器
static void Int_MQTTClient_CreateMQTTClientConnectBroker(void)
{
    // 1. 创建MQTT客户端
    MQTTClientInit(&client, &mqttNetwork, 1000, mqtt_sendbuf, sizeof(mqtt_sendbuf), mqtt_readbuf, sizeof(mqtt_readbuf));

    // 2. 连接到MQTT服务器
    MQTTPacket_connectData connData = MQTTPacket_connectData_initializer;
    int connect_result = MQTTConnect(&client, &connData);
    if (connect_result == SUCCESSS)
    {
        // 连接成功
        COM_DEBUG_LN("MQTT客户端连接broker成功");
    }
    else
    {
        // 连接失败
        COM_DEBUG_LN("MQTT客户端连接broker失败");
    }

    // 3. 订阅消息
    // 1. 客户端 2. 订阅主题 3. 通话质量 4. 消息处理回调函数
    MQTTSubscribe(&client, CONSOLE_TO_GATEWAY, QOS0, recice_handler);
}

// 只要别的客户端发布 CONSOLE_TO_GATEWAY主题的消息,就会调用这个函数
void recice_handler(MessageData *md)
{
    COM_DEBUG_LN("收到消息:%s", (char *)md->message->payload);

    g_callBack((char *)md->message->payload);
}

// 2. MQTT客户端接收消息，需要持续MQTTYield
void Int_MQTT_Refsh(void)
{
    // 在MQTT的发布/订阅模式中，客户端订阅主题后，服务器（broker）会向客户端推送匹配主题的消息，
    // MQTTYield通过轮询或事件触发机制，从网络接口中读取这些信息，并传递给应用程序处理
    MQTTYield(&client, 1000);
}

// 3. MQTT客户端发送消息方法
void Int_MQTTClient_Publish(uint8_t *msg)
{
    MQTTMessage message;

    message.qos = QOS0;                       // 消息质量等级
    message.payload = msg;                    // 消息内容
    message.payloadlen = strlen((char *)msg); // 消息内容长度
    MQTTPublish(&client, GATEWAY_TO_CONSOLE, &message);
}


void Int_MQTT_RegisterCallBack(CallBack cb)
{
    g_callBack = cb;        
}
