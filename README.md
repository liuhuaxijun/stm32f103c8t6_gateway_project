# test01_gateway_project

STM32F103C8 网关示例工程，基于 `Keil MDK-ARM` 构建，集成了 `FreeRTOS`、`W5500` 以太网、`MQTT` 通信和 `Modbus RTU` 指令下发能力。该工程的核心目标是接收上位机或控制台下发的 MQTT JSON 指令，并通过串口 `USART2` 将控制命令转换为 Modbus 指令发送给下位机设备，例如电机控制器。

## 项目定位

这是一个典型的协议桥接型嵌入式网关：

- 上行链路：通过 `W5500 + MQTT` 接入局域网 Broker
- 下行链路：通过 `RS485/USART2 + Modbus RTU` 控制从设备
- 调度模型：通过 `FreeRTOS` 组织应用任务
- 启动入口：`main.c -> App_Main_Start() -> task1`

从当前代码看，这个工程已经能跑通一条基础控制链路，但它仍然偏“教学/演示型实现”，距离工程化量产还有明显差距，尤其是在异常恢复、参数配置、输入校验和内存安全方面。

## 配置表

| **配置项** | **选项** |
| - | - |
| 😊 使用子 | 禁用 |
| 🧠 编程范式 | 过程式 + 事件驱动 + 混合 |
| 🌐 语言 | C |
| 📚 项目类型 | 嵌入式网关 / 工业通信 |
| 📖 评论风格 | 描述性 + 内联 |
| 🛠️ 代码结构 | 分层 + 模块化 |
| 🚫 错误处理策略 | 基本 |
| 性能优化级别 | 中 |

## 硬件与软件环境

### 目标硬件

- MCU: `STM32F103C8`
- 以太网芯片: `W5500`
- 下载调试: `ST-Link`
- 下位机接口: `USART2`，用于 Modbus RTU 通信

### 开发环境

- IDE: `Keil uVision V5.24.2`
- Toolchain: `MDK-ARM Plus 5.24.1`
- Compiler: `ARMCC 5.06 update 5`
- Device Pack: `Keil.STM32F1xx_DFP.2.4.1`

## 功能概览

### 已实现主流程

1. MCU 上电后完成时钟与外设初始化
2. 初始化 `USART1`、`USART2`、`SPI2`、GPIO
3. 启动 `FreeRTOS` 调度器
4. `task1` 中初始化 `W5500` 网络
5. 连接 MQTT Broker
6. 订阅 `console_to_gateway` 主题
7. 接收到 JSON 控制消息后解析参数
8. 将目标角度、最大速度等参数封装成 Modbus 写寄存器命令
9. 通过 `USART2` 下发到从设备

### 当前消息主题

- 订阅主题：`console_to_gateway`
- 发布主题：`gateway_to_console`

### 当前 MQTT Broker 配置

定义位置：`..\Int\MQTT\Int_MQTTClient.c`

- Broker IP: `192.168.51.60`
- Broker Port: `1883`

### 当前 W5500 静态网络配置

定义位置：`..\Int\ETH\Int_W5500.c`

- 本机 IP: `192.168.51.222`
- 子网掩码: `255.255.255.0`
- 网关: `192.168.51.1`
- MAC: `00:08:dc:12:22:12`

## 控制消息格式

当前代码按如下 JSON 结构解析 MQTT 消息：

```json
{
  "connection_type": "rs485",
  "device_id": 5,
  "motor_status": "run",
  "target_angle": 90.0,
  "max_speed": 20.0
}
```

### 字段说明

- `connection_type`: 当前代码仅在值为 `rs485` 时继续执行 Modbus 下发
- `device_id`: Modbus 从站地址
- `motor_status`: 已解析，但当前版本未实际参与控制逻辑
- `target_angle`: 目标角度，按 `float` 拆分后写入保持寄存器
- `max_speed`: 最大速度，按 `float` 拆分后写入保持寄存器

## 目录结构

当前 `MDK-ARM` 目录主要保存 Keil 工程文件与编译产物，真实源码位于上一级目录。

```text
test01_gateway_project/
├─ App/                     # 应用层任务与启动逻辑
│  ├─ App_mian.c
│  ├─ App_Task1.c
│  └─ App_Task2.c
├─ Com/                     # 通用组件
│  ├─ Com_Debug.c
│  ├─ Com_Delay.c
│  └─ cJSON.c
├─ Core/
│  ├─ Inc/
│  └─ Src/                  # main/gpio/spi/usart/irq/system
├─ Drivers/
│  ├─ CMSIS/
│  └─ STM32F1xx_HAL_Driver/
├─ Int/                     # 协议与外设接口层
│  ├─ ETH/                  # W5500/socket/wizchip
│  ├─ MODBUS/               # Modbus RTU 封装
│  └─ MQTT/                 # MQTT 客户端与适配层
├─ Mid/
│  └─ FreeRTOS/
├─ MDK-ARM/                 # Keil 工程目录
│  ├─ test01_gateway_project.uvprojx
│  ├─ test01_gateway_project.uvoptx
│  ├─ test01_gateway_project/
│  └─ RTE/
└─ test01_gateway_project.ioc
```

## 核心模块说明

### 1. 启动入口

- `..\Core\Src\main.c`
- 完成 HAL 初始化、时钟配置、外设初始化
- 调用 `App_Main_Start()` 启动系统

### 2. 应用层

- `..\App\App_mian.c`
- 创建 `task1`
- 启动 `FreeRTOS` 调度器

### 3. MQTT 接入层

- `..\Int\MQTT\Int_MQTTClient.c`
- 完成 W5500 初始化、Broker Socket 连接、MQTT Client 初始化、主题订阅与消息回调

### 4. Modbus 指令层

- `..\Int\MODBUS\Int_Modbus.c`
- 封装了常见 Modbus RTU 功能码
- 包括读线圈、读输入、读保持寄存器、写单线圈、写单寄存器、写多寄存器等

### 5. 任务逻辑

- `..\App\App_Task1.c`
- 注册 MQTT 回调
- 周期执行 `Int_MQTT_Refsh()`
- 收到消息后使用 `cJSON` 解析，并通过 `Int_Modbus_WriteHoldingRegs16()` 下发控制参数

## 编译方式

### 在 Keil 中编译

1. 打开 `MDK-ARM\test01_gateway_project.uvprojx`
2. 选择目标 `test01_gateway_project`
3. 执行 `Rebuild`
4. 生成文件位于 `MDK-ARM\test01_gateway_project\`

### 当前已知构建结果

根据现有构建日志：

- 编译结果：`0 Error(s), 0 Warning(s)`
- 代码大小：`Code=28788`
- RO-data：`1064`
- RW-data：`256`
- ZI-data：`12024`

生成物包括：

- `test01_gateway_project.axf`
- `test01_gateway_project.hex`
- `test01_gateway_project.map`

## 烧录与运行

### 运行前建议检查

- `STM32F103C8` 最小系统供电正常
- `W5500` SPI 与复位引脚连接正确
- `USART2` 已连接到 RS485 收发器
- MQTT Broker 地址与本地局域网网段一致
- 下位机 Modbus 从站地址与 `device_id` 配置一致

### 调试观察点

可通过串口日志重点观察以下输出：

- `gateway start`
- `socket连接broker成功`
- `MQTT客户端连接broker成功`
- `收到消息:...`
- `gateway send cmd: ...`

## 已知问题与风险

这个工程能演示链路，但如果你打算继续投入，下面这些问题必须正视：

- `App_mian` 文件名存在拼写错误，后续维护容易混乱
- MQTT 接收回调未判断 `g_callBack` 是否为空，存在空指针风险
- `cJSON_Parse()` 和字段读取几乎没有做失败校验，消息格式异常时容易崩溃
- `motor_status` 字段被解析但未实际使用，说明协议设计与执行逻辑尚未闭环
- Modbus 写寄存器时直接按内存布局拷贝 `float`，字节序和寄存器映射未做严格定义
- 网络参数和 Broker 地址全部硬编码，现场部署成本高且容易出错
- 重连策略偏弱，MQTT/W5500 异常后的自恢复能力不足
- `Int_Modbus.c` 中存在注释乱码，说明文件编码管理不规范
- 当前任务模型非常轻，随着功能增加，后续很容易出现阻塞、竞争和超时问题

## 建议的下一步优化

如果这个项目要继续走，不要只盯着“能跑”，应该优先做这几件事：

1. 增加 MQTT 和 JSON 输入校验，先把系统做稳
2. 将网络参数、Broker 参数、设备地址做成集中配置
3. 给 Modbus 数据映射写清楚寄存器协议文档
4. 增加断线重连与超时恢复机制
5. 把串口收发、协议解析、上报逻辑拆成更清晰的任务与队列模型
6. 增加从设备响应解析与上行状态回传，而不是只做单向下发

## 适用场景

该工程适合作为以下方向的起点：

- 工业设备协议网关原型
- 电机控制上位机转发节点
- MQTT 到 RS485/Modbus 的边缘桥接节点
- 基于 STM32 + W5500 的嵌入式联网实验平台

不适合作为未经改造的正式量产版本直接投入现场。

## 文件说明

本文档放置于当前目录：

- `MDK-ARM\README.md`

如果后续你希望把 README 提升为仓库级文档，更合理的位置其实是上一级项目根目录，而不是仅放在 `MDK-ARM` 工程目录里。
