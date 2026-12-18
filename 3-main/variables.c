#include "variables.h"

volatile system_state_t g_system_state = SYSTEM_INIT;

static uint8_t init_res = 0; //init result

//freertos所有任务句柄
TaskHandle_t Start_Task_handler   = NULL;
TaskHandle_t Task_Manager_handler = NULL;
TaskHandle_t Music_Task_handler   = NULL;



//freertos 互斥锁/信号量 统一定义,各自初始化
SemaphoreHandle_t xTaskManagerSemaphore = NULL;//taskmanager信号量

//task manager.c
volatile uint8_t Music_Task_Status = Task_P_Null;