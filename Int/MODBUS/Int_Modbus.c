#include "Int_Modbus.h"

// 网关主设备通过串口2发送命令
void Int_Modbus_SendCMD(uint8_t *cmd, uint16_t len)
{
    HAL_UART_Transmit(&huart2, cmd, len, 1000);

    // 发送 modbus 命令，至少每隔100ms发送一次
    Com_Delay_ms(100);

    // 测试代码：网关发送命令
    printf("gateway send cmd:");
    for (uint16_t i = 0; i < len; i++)
    {
        printf("%02X ", cmd[i]);
    }
    printf("\r\n");
}

// 读取线圈方法
// 参数1:地址码   参数2:起始地址   参数3:线圈数量
void Int_Modbus_ReadCoil(uint8_t dev_id, uint16_t start_addr, uint16_t num)
{
    // 1. 准备拼凑出读取线圈命令数组 -- 长度为8字节
    uint8_t cmd[8] = {0};
    cmd[0] = dev_id;                   // 地址码
    cmd[1] = 0x01;                     // 功能码 - 读取线圈
    cmd[2] = (start_addr >> 8) & 0xFF; // 起始地址高字节
    cmd[3] = start_addr & 0xFF;        // 起始地址低字节
    cmd[4] = (num >> 8) & 0xFF;        // 线圈数量高字节
    cmd[5] = num & 0xFF;               // 线圈数量低字节

    // 准备CRC校验两个字节
    uint16_t crc = usMBCRC16(cmd, 6); // 计算前6个字节的CRC校验值，并将结果存储在cmd数组的第6个字节和第7个字节
    cmd[6] = crc & 0xFF;              // CRC校验值低字节
    cmd[7] = (crc >> 8) & 0xFF;       // CRC校验值高字节

    // 发送读取线圈命令
    Int_Modbus_SendCMD(cmd, 8);
}

// 读取离散数据
void Int_Modbus_ReadInputStatus(uint8_t dev_id, uint16_t start_addr, uint16_t num)
{
    uint8_t cmd[8] = {0};
    cmd[0] = dev_id;                   // 地址码
    cmd[1] = 0x02;                     // 功能码 - 读取离散输入
    cmd[2] = (start_addr >> 8) & 0xFF; // 起始地址高字节
    cmd[3] = start_addr & 0xFF;        // 起始地址低字节
    cmd[4] = (num >> 8) & 0xFF;        // 离散输入数量高字节
    cmd[5] = num & 0xFF;               // 离散输入数量低字节

    // 计算出CRC校验数值位
    uint16_t crc = usMBCRC16(cmd, 6); // 计算前六个字节的CRC校验值，并将结果存储在cmd数组的第六个字节和第七个字节
    cmd[6] = crc & 0xFF;              // CRC校验值低字节
    cmd[7] = (crc >> 8) & 0xFF;       // CRC校验值高字节

    // 发送读取离散输入命令
    Int_Modbus_SendCMD(cmd, 8);
}

// 读保持寄存器
void Int_Modbus_ReadHoldingReg(uint8_t dev_id, uint16_t start_addr, uint16_t num)
{
    uint8_t cmd[8] = {0};
    cmd[0] = dev_id;                   // 地址码
    cmd[1] = 0x03;                     // 功能码 - 读取保持寄存器
    cmd[2] = (start_addr >> 8) & 0xFF; // 起始地址高字节
    cmd[3] = start_addr & 0xFF;        // 起始地址低字节
    cmd[4] = (num >> 8) & 0xFF;        // 保持寄存器数量高字节
    cmd[5] = num & 0xFF;               // 保持寄存器数量低字节

    // 计算出CRC校验数值位
    uint16_t crc = usMBCRC16(cmd, 6); // 计算前六个字节的CRC校验值，并将结果存储在cmd数组的第六个字节和第七个字节
    cmd[6] = crc & 0xFF;              // CRC校验值低字节
    cmd[7] = (crc >> 8) & 0xFF;       // CRC校验值高字节

    // 发送读取保持寄存器命令
    Int_Modbus_SendCMD(cmd, 8);
}

// 读输入寄存器
void Int_Modbus_ReadInputReg(uint8_t dev_id, uint16_t start_addr, uint16_t num)
{
    uint8_t cmd[8] = {0};
    cmd[0] = dev_id;                   // 地址码
    cmd[1] = 0x04;                     // 功能码 - 读取输入寄存器
    cmd[2] = (start_addr >> 8) & 0xFF; // 起始地址高字节
    cmd[3] = start_addr & 0xFF;        // 起始地址低字节
    cmd[4] = (num >> 8) & 0xFF;        // 输入寄存器数量高字节
    cmd[5] = num & 0xFF;               // 输入寄存器数量低字节

    // CRC 校验
    uint16_t crc = usMBCRC16(cmd, 6);
    cmd[6] = crc & 0xFF;        // CRC校验值低字节
    cmd[7] = (crc >> 8) & 0xFF; // CRC校验值高字节

    // 发送读取输入寄存器命令
    Int_Modbus_SendCMD(cmd, 8);
}

// 写单个线圈
// dev_id:05   start_addr:0001   value:1
void Int_Modbus_WriteCoil(uint8_t dev_id, uint16_t start_addr, uint8_t value)
{
    uint8_t cmd[8] = {0};
    cmd[0] = dev_id;                   // 地址码
    cmd[1] = 0x05;                     // 功能码 - 写线圈
    cmd[2] = (start_addr >> 8) & 0xFF; // 起始地址高字节
    cmd[3] = start_addr & 0xFF;        // 起始地址低字节
    if (value)
    {
        cmd[4] = 0xFF; // 线圈状态-ON
    }
    else
    {
        cmd[4] = 0x00; // 线圈状态-OFF
    }
    cmd[5] = 0x00; // 0x00 保留字节

    // CRC 校验
    uint16_t crc = usMBCRC16(cmd, 6);
    cmd[6] = crc & 0xFF;        // CRC校验值低字节
    cmd[7] = (crc >> 8) & 0xFF; // CRC校验值高字节

    // 发送命令
    Int_Modbus_SendCMD(cmd, 8);
}

// 写单个保持寄存器
//  dev_id:05   start_addr:0002   value:1234
void Int_Modbus_WriteHoldingReg(uint8_t dev_id, uint16_t start_addr, uint16_t value)
{
    // 写入保持寄存器单个元素 -> uint16_t 两个字节的数据
    uint8_t cmd[8] = {0};
    cmd[0] = dev_id;                   // 地址码
    cmd[1] = 0x06;                     // 功能码 - 写保持寄存器
    cmd[2] = (start_addr >> 8) & 0xFF; // 起始地址高字节
    cmd[3] = start_addr & 0xFF;        // 起始地址低字节
    cmd[4] = (value >> 8) & 0xFF;      // 保持寄存器值高字节
    cmd[5] = value & 0xFF;             // 保持寄存器值低字节

    uint16_t crc = usMBCRC16(cmd, 6);
    cmd[6] = crc & 0xFF;        // CRC校验值低字节
    cmd[7] = (crc >> 8) & 0xFF; // CRC校验值高字节

    // 发送命令
    Int_Modbus_SendCMD(cmd, 8);
}

// 写多个线圈
// dev_id=05   start_addr=0001   num=10   value = "1011,1100,11"
void Int_Modbus_WriteCoils(uint8_t dev_id, uint16_t start_addr, uint16_t num, uint8_t *value)
{
    // 先计算出写入线圈的数据需要几个字节
    uint8_t data_len = num % 8 == 0 ? num / 8 : num / 8 + 1;
    // 计算出发送命令总长度
    uint8_t total_len = data_len + 9;
    // 定义数组存储写入线圈命令
    uint8_t *cmd = pvPortMalloc(total_len);
    cmd[0] = dev_id;                   // 地址码
    cmd[1] = 0x0F;                     // 功能码 - 写多个线圈
    cmd[2] = (start_addr >> 8) & 0xFF; // 起始地址高字节
    cmd[3] = start_addr & 0xFF;        // 起始地址低字节
    cmd[4] = (num >> 8) & 0xFF;        // 线圈数量高字节
    cmd[5] = num & 0xFF;               // 线圈数量低字节
    cmd[6] = data_len;                 // 数据长度

    // 计算数据
    // 外层准备多个字节
    for (uint8_t i = 0; i < data_len; i++)
    {
        uint8_t byte = 0;
        // 内层每一个字节一位
        for (uint8_t j = 0; j < 8; j++)
        {
            if (value[i * 8 + j])
            {
                byte |= (1 << j);
            }
        }

        cmd[7 + i] = byte;
    }

    // 计算出CRC
    uint16_t crc = usMBCRC16(cmd, 7 + data_len);
    cmd[7 + data_len] = crc & 0xFF;        // CRC校验值低字节
    cmd[8 + data_len] = (crc >> 8) & 0xFF; // CRC校验值高字节

    // 发送命令
    Int_Modbus_SendCMD(cmd, total_len);
    // 释放内存
    vPortFree(cmd);
}

// 写多个保持寄存器 ? 按寄存器数组写入
// dev_id:5 start_addr:0002   reg_data = {0x1234,0x5678,0x1124}  reg_len = 3
void Int_Modbus_WriteHoldingRegs16(uint8_t dev_id, uint16_t start_addr, uint16_t *reg_data, uint16_t reg_len)
{
    // 计算出发送命令总长度
    uint8_t data_length = reg_len * 2;
    // 总共的字节数据长度
    uint8_t total_length = data_length + 9;
    uint8_t *cmd = pvPortMalloc(total_length);
    // 地址码
    cmd[0] = dev_id;
    cmd[1] = 0x10;
    cmd[2] = (start_addr >> 8) & 0xFF; // 起始地址高字节
    cmd[3] = start_addr & 0xFF;        // 起始地址低字节
    cmd[4] = (reg_len >> 8) & 0xFF;    // 保持寄存器数量高字节
    cmd[5] = reg_len & 0xFF;           // 保持寄存器数量低字节
    // 传输数据需要的字节数量
    cmd[6] = data_length;              // 数据长度

    // 传输数据
    for (uint8_t i = 0; i < reg_len; i++)
    {
        cmd[7 + i * 2] = (reg_data[i] >> 8) & 0xFF;
        cmd[8 + i * 2] = reg_data[i] & 0xFF;
    }
    
    // CRC校验
    uint16_t crc = usMBCRC16(cmd, total_length - 2);
    cmd[total_length - 2] = crc & 0xFF;        // CRC校验值低字节
    cmd[total_length - 1] = (crc >> 8) & 0xFF; // CRC校验值高字节
    
    // 发送数据
    Int_Modbus_SendCMD(cmd, total_length);
    // 释放内存
    vPortFree(cmd);
}
