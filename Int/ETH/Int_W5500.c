#include "Int_W5500.h"

// 配置通道号
#define SOCKET_ID 0

uint8_t serveIP[4] = {8, 135, 10, 183};
#define PORT 31417

// 配置网络信息
wiz_NetInfo default_net_info = {
    .mac = {0x00, 0x08, 0xdc, 0x12, 0x22, 0x12},
    .ip = {192, 168, 51, 222},
    .sn = {255, 255, 255, 0},
    .gw = {192, 168, 51, 1}
};

static void print_network_info(void);

// w5500初始化
void Int_W5500_Init(void)
{
    // 1. 给结构体的变量赋值
    wizchip_set_CallBack();

    // 2. w5500芯片复位
    HAL_GPIO_WritePin(W5500_RST_GPIO_Port, W5500_RST_Pin, GPIO_PIN_RESET);
    Com_Delay_ms(10);
    HAL_GPIO_WritePin(W5500_RST_GPIO_Port, W5500_RST_Pin, GPIO_PIN_SET);
    Com_Delay_ms(10);

    // 3. 配置网络信息
    setSHAR(default_net_info.mac);
    setGAR(default_net_info.gw);
    setSUBR(default_net_info.sn);
    setSIPR(default_net_info.ip);

    // 4. 上面代码配置网络信息
    Com_Delay_s(8);
    // 测试代码：看一眼w5500的网络信息是否配置成功
    print_network_info();
}

static void print_network_info(void)
{
    uint8_t curip[4] = {0};
    uint8_t curgw[4] = {0};
    uint8_t curmask[4] = {0};
    uint8_t curmac[6] = {0};
    getGAR(curgw);
    getSUBR(curmask);
    getSHAR(curmac);
    getSIPR(curip);
    printf("w5500 ip:%d.%d.%d.%d\n", curip[0], curip[1], curip[2], curip[3]);
    printf("w5500 gw:%d.%d.%d.%d\n", curgw[0], curgw[1], curgw[2], curgw[3]);
    printf("w5500 mask:%d.%d.%d.%d\n", curmask[0], curmask[1], curmask[2], curmask[3]);
    // 打印当前mac
    printf("w5500 mac:%02x:%02x:%02x:%02x:%02x:%02x\n", curmac[0], curmac[1], curmac[2], curmac[3], curmac[4], curmac[5]);

}



// 2.封装一个函数,用于持续判断通道状态!!!!!!
HAL_StatusTypeDef Int_W5500_GetSockectStatus(void)
{
    int8_t resule = 0;

    uint8_t socketStatus = getSn_SR(SOCKET_ID);
    switch (socketStatus)
    {
        // 通道关闭
    case SOCK_CLOSED:
        // 关闭通道
        close(SOCKET_ID);
        // 创建一个通道(打开一个通道使用)
        resule = socket(SOCKET_ID, Sn_MR_TCP, 50000, 0x00);
        if (resule == SOCKET_ID)
        {
            COM_DEBUG_LN("w5500 socket success");
        }
        break;

    case SOCK_INIT:
        resule = connect(SOCKET_ID, serveIP, PORT);
        if (resule == SOCK_OK)
        {
            COM_DEBUG_LN("w5500 connect success");
        }
        else
        {
            COM_DEBUG_LN("w5500 connect failed:%d", resule);
        }
        break;

    case SOCK_ESTABLISHED:
        // 判断当前通道与远程服务器建立链接结果
        // if (getSn_IR(SOCKET_ID) & Sn_IR_CON)
        // {
        //     return HAL_OK;
        // }
        // else
        // {
        //     return HAL_ERROR;
        // }

        return HAL_OK;
    }

    return HAL_ERROR;
}

// 3.封装一个方法,用于发送数据
void Int_W5500_Send(uint8_t *buffers, uint16_t length)
{
    while (Int_W5500_GetSockectStatus() != HAL_OK)
        ;

    // w5500连接成功,开始发送数据
    send(SOCKET_ID, buffers, length);
}
