#include task_manager.h
#include "variables.h"


/* 任务控制块结构体 */
typedef struct {
    TaskFunction_t      task_func;      // 任务主函数
    const char *        task_name;      // 任务名称
    uint16_t            stack_size;     // 堆栈大小
    UBaseType_t         priority;       // 任务优先级
    TaskHandle_t *      handle_ptr;     // 任务句柄指针
    volatile uint8_t *  status_ptr;     // 任务状态变量指针 (连接 variables.c)
} Task_Registry_t;

static const Task_Registry_t Task_List[] = {
	[Task_N_Basic] = {Music_Task, "Music_Task",MUSIC_STACK_SIZE,MUSIC_PRIO,&Music_Task_handler,&Music_Task_Status}
};

#define TASK_NUM_MAX (sizeof(Task_List) / sizeof(Task_List[0]))

void Start_Task( void * pvParameters )
{
    /* 1. 初始化硬件 */
    BSP_Init();

	if(init_res) while(1){} //error loop
		
	//creat task manager
    xTaskCreate(Task_Manager,"Task_Manager",TASK_MANAGER_STACK_SIZE,NULL,TASK_MANAGER_PRIO,&Task_Manager_handler );
	xTaskManagerSemaphore = xSemaphoreCreateBinary();

	// Taskmanager_Ctrl(Task_N_Basic, Task_T_Creat, 0);    //basic task
	// Taskmanager_Ctrl(Task_N_LVGL, Task_T_Creat, 0);     //LVGL task
	Taskmanager_Ctrl(Task_N_Music, Task_T_Creat, 0);     //MUSIC task
	// Taskmanager_Ctrl(Task_N_USB, Task_T_Creat, 0);      //usb task
	// Taskmanager_Ctrl(Task_N_Font, Task_T_Creat, 0);     //font task
	// Taskmanager_Ctrl(Task_N_FileOp, Task_T_Creat, 0);   //file operation worker

	vTaskDelete(NULL);   //参数为NULL时，表示删除任务自身
}

/**
 * @brief 任务管理主线程
 */
void Task_Manager(void *pvParameters)
{
    while (1)
    {
		// 阻塞等待外部使能指令
        xSemaphoreTake(xTaskManagerSemaphore, portMAX_DELAY);

		for (uint8_t i = 0; i < TASK_NUM_MAX; i++)
		{
			uint8_t task_status = *(Task_List[i].status_ptr);
			TaskHandle_t *task_handle_ptr = Task_List[i].handle_ptr;

			switch (task_status)
			{
				case Task_T_Creat:
					if(*task_handle_ptr == NULL){
						xTaskCreate(Task_List[i].task_func, Task_List[i].task_name, Task_List[i].stack_size, NULL, Task_List[i].priority, task_handle_ptr);
					}
					*(Task_List[i].status_ptr) = Task_P_Running;
					break;
				case Task_T_Suspend:
					if(*task_handle_ptr != NULL){
						vTaskSuspend(*task_handle_ptr);
					}
					*(Task_List[i].status_ptr) = Task_P_Suspend;
					break;
				case Task_T_Resume:
					if(*task_handle_ptr != NULL){
						vTaskResume(*task_handle_ptr);
					}
					*(Task_List[i].status_ptr) = Task_P_Running;
					break;
				case Task_T_Delete:
					if(*task_handle_ptr != NULL){
						vTaskDelete(*task_handle_ptr);
						*task_handle_ptr = NULL;
					}
					*(Task_List[i].status_ptr) = Task_P_Null;
					break;
				default:
					break;
			}			
		}
    }    	
}


/**
 * @brief 触发任务管理器，更改任务状态
 */
void Taskmanager_Ctrl(uint8_t task_num, uint8_t task_action, uint8_t IsFromISR)
{
	if(task_num >= TASK_NUM_MAX){
		return;
	}
	*(Task_List[task_num].status_ptr) = task_action;
	if(IsFromISR){
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xSemaphoreGiveFromISR(xTaskManagerSemaphore, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}else{
		xSemaphoreGive(xTaskManagerSemaphore);
	}
}

void BSP_Init(void)
{
    // //此处只初始化上电后不再deinit的硬件
	// Wakeup_Key_Init();
	// Stick_Middle_Init();
	// Pin_Ctrl_Init();
	// RNG_Init();
	// ADC1_DMA_Init();

	// init_res = RTC_Clock_Init();
	
	// //w25q128
	// init_res = W25QXX_Init();

	// // FlashDB KVDB Init
    // fdb_kvdb_control(&kvdb, FDB_KVDB_CTRL_SET_LOCK, (void *)fdb_lock);
    // fdb_kvdb_control(&kvdb, FDB_KVDB_CTRL_SET_UNLOCK, (void *)fdb_unlock);
    // init_res = fdb_kvdb_init(&kvdb, "env", "fdb_kvdb1", NULL, NULL);
    // kvdb_persist_load();
    // I2S_Exchange_Ctrl(kv_hdp0_or_spk1);
    // ES9018_Set_Config((const ES9018_Config_t *)&kv_es9018_cfg);

    // // FlashDB TSDB Init
    // fdb_tsdb_control(&tsdb, FDB_TSDB_CTRL_SET_LOCK, (void *)fdb_lock);
    // fdb_tsdb_control(&tsdb, FDB_TSDB_CTRL_SET_UNLOCK, (void *)fdb_unlock);
    // init_res = fdb_tsdb_init(&tsdb, "log", "fdb_tsdb1", get_fdb_time, 128, NULL); 
	
	// //font
	// g_font_need_update = font_init();
	
}