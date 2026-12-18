#ifndef __DEFINES_H
#define __DEFINES_H

#include "stm32f4xx.h"
#include <stdint.h>
#include <stdbool.h>

/* 系统时钟 */
#define SYSTEM_CLOCK_HZ     168000000U

/* 系统基础配置 */
#define SYSTEM_VERSION      "0.1.0"

/* FreeRTOS任务配置 */
//START_TASK
#define START_TASK_PRIO         8
#define START_TASK_STACK_SIZE   512

//TASK_MANAGER
#define TASK_MANAGER_PRIO         7
#define TASK_MANAGER_STACK_SIZE   512

//Music task 
#define MUSIC_PRIO         6
#define MUSIC_STACK_SIZE   1024



//...define for Rtos Task Settings...//
#define Task_N_Basic     0
#define Task_N_LVGL      1
#define Task_N_USB       2
#define Task_N_Music     3
#define Task_N_Media     4
#define Task_N_Game      5
#define Task_N_Font      6
#define Task_N_FileOp    7


//...define for task manager : task status...// (T-temporary  P-presistent)
#define Task_P_Null      0 //0-Null (Inital Value and Auto set after 5)
#define Task_T_Creat     1 //1-Creat the task 
#define Task_P_Running   2 //2-The task is running(Auto set after 1/5)
#define Task_T_Suspend   3 //3-Suspend the task
#define Task_P_Stop 	 4 //4-The task has suspended(Auto set after 3)
#define Task_T_Resume 	 5 //5-Resume the task when Task_T_Suspend
#define Task_T_Delete    6 //6-Delete the task


#endif