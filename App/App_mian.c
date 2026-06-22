#include "App_mian.h"

// 任务1参数
TaskHandle_t task1_handle = NULL;
// 任务2参数
TaskHandle_t task2_handle = NULL;

void App_Main_Start(void)
{
    // 1. 任务1
    xTaskCreate(task1, "task1", 1024, NULL, 5, &task1_handle);
    // 2. 任务2 
    // xTaskCreate(task2, "task2", 1024, NULL, 5, &task2_handle);

    // 2. 开启调度器
    vTaskStartScheduler();
}
