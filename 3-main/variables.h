#ifndef __VARIABLES_H
#define __VARIABLES_H

#include "defines.h"

//freertos所有任务句柄
TaskHandle_t Start_Task_handler;
TaskHandle_t Task_Manager_handler;
TaskHandle_t Music_Task_handler;

//freertos 互斥锁/信号量 统一定义,各自初始化
SemaphoreHandle_t xTaskManagerSemaphore;

volatile uint8_t Music_Task_Status;

#endif