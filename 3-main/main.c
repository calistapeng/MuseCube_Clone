
#include "stm32f4xx.h"

#include "defines.h"
#include "variables.h"
#include "bsp.h"

#include "FreeRTOS.h"
#include "task.h"

/* 任务入口 */
extern void StartTask(void *argument);

/* 创建系统任务 */
static void SystemTaskCreate(void)
{
    xTaskCreate((TaskFunction_t         )   Start_Task,
                (char *                 )   "Start_Task",
                (configSTACK_DEPTH_TYPE )   START_TASK_STACK_SIZE,
                (void *                 )   NULL,
                (UBaseType_t            )   START_TASK_PRIO,
                (TaskHandle_t *         )   &Start_Task_handler);
}



int main(void)
{
	SCB->VTOR = 0x08010000; // 重定向中断向量表到 APP 起始地址
	__enable_irq();// 重新开启全局中断 (因为 Bootloader 跳转前把它关了)
	
	//Nvic_Init();    //NVIC
	Systick_init(); //systick
	//init_res = tlsf_init(); //mem
	
	if(init_res) while(1);
		
	/* 4. 创建系统启动任务 */
    SystemTaskCreate();

    /* 5. 启动RTOS */
    vTaskStartScheduler();
}