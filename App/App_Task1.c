#include "App_Task1.h"

void App_Task1_ReceiveMQTTMessage(char *str)
{
    // JSON 数据解析
    // 底层用到pvmalloc函数，使用后需要释放内存
    cJSON *root = cJSON_Parse(str);

    // 解析connection_type消息
    char *connection_type = cJSON_GetObjectItem(root, "connection_type")->valuestring;
    // 解析modbus从设备ID
    uint8_t device_id = cJSON_GetObjectItem(root, "device_id")->valueint;
    // 解析电机状态
    char *motor_status = cJSON_GetObjectItem(root, "motor_status")->valuestring;
    // 解析电机目标角度
    float target_angle = cJSON_GetObjectItem(root, "target_angle")->valuedouble;
    // 解析电机最大速度
    float max_speed = cJSON_GetObjectItem(root, "max_speed")->valuedouble;

    // 说明网关和电机通过modbus通信
    if (strcmp(connection_type, "rs485") == 0)
    {
        // 向从设备电机发送命令，写入保持寄存器，目标角度和速度给电机
        // float 数据占四个字节,两个float数据需要八个字节
        uint16_t datas[4] = {0};

        // 拷贝：第一个参数：目的地,第二个参数：源,第三个参数：字节数
        memcpy(datas, (uint16_t *)&target_angle, 4);
        memcpy(datas + 2, (uint16_t *)&max_speed, 4);

        // 写入保持寄存器
        Int_Modbus_WriteHoldingRegs16(device_id, 0x0000, datas, 4);

        // 释放内存
        cJSON_Delete(root);
    }
}

void task1(void *params)
{
    // 0. 注册回调，为了任务1获取MQTT消息，需要注册回调函数，当有MQTT消息到达时，会调用该函数
    Int_MQTT_RegisterCallBack(App_Task1_ReceiveMQTTMessage);

    // 1. 初始化MQTT客户端
    Int_MQTTClient_Init();

    while (1)
    {
        // MQTT客户端刷新方法，获取其他客户端发布消息
        Int_MQTT_Refsh();
        vTaskDelay(50);
    }
}
