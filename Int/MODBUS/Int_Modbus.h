#ifndef __INT_MODBUS_H__
#define __INT_MODBUS_H__

#include "usart.h"
#include "Com_Delay.h"
#include "stdio.h"
#include "Com_Debug.h"
#include "mbcrc.h"
#include "FreeRTOS.h"


// 1. 网关主设备通过串口2发送命令
void Int_Modbus_SendCMD(uint8_t *cmd, uint16_t len);  


// 下方八个函数:主设备发送八个命令函数

//读取线圈方法
void Int_Modbus_ReadCoil(uint8_t dev_id, uint16_t start_addr, uint16_t num);

/**
?* @brief ?读离散输入
?*/
void Int_Modbus_ReadInputStatus(uint8_t dev_id, uint16_t start_addr, uint16_t num);

/**
?* @brief ?读保持寄存器
?*/
void Int_Modbus_ReadHoldingReg(uint8_t dev_id, uint16_t start_addr, uint16_t num);

/**
?* @brief ?读输入寄存器
?*/
void Int_Modbus_ReadInputReg(uint8_t dev_id,uint16_t start_addr, uint16_t num);

/**
?* @brief ?写单个线圈
?*/
void Int_Modbus_WriteCoil(uint8_t dev_id,uint16_t start_addr, uint8_t value);

/**
?* @brief ?写单个保持寄存器
?*/
void Int_Modbus_WriteHoldingReg(uint8_t dev_id,uint16_t start_addr, uint16_t value);

/**
?* @brief ?写多个线圈
?*/
void Int_Modbus_WriteCoils(uint8_t dev_id,uint16_t start_addr, uint16_t num, uint8_t *value);

/**
?* @brief ?写多个保持寄存器 ? 按寄存器数组写入
?*/
void Int_Modbus_WriteHoldingRegs16(uint8_t dev_id,uint16_t start_addr, uint16_t *reg_data, uint16_t reg_len);

#endif /* __INT_MODBUS_H__ */
