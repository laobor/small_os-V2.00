#include "gd32c10x.h"
#include "systick.h"
#include <stdio.h>
#include "systick.h"
#include <stdio.h>
#include "small_os_typedef.h"
#include "small_os_time.h" 
#include "small_os.h" 

void init_all(void);
void system_clock_init(void);
/////////////////////////////////////////////////////
 
typedef enum
{
  TASK_SYSTEM_ID=0,
  TASK_IDL_ID =1,
  TASK_ID1 =2,
  TASK_ID2 =3,
  TASK_ID3 =4,
  TASK_ID4 =5,
  TASK_ID5 =6,
  TASK_SET_MAX_ID
}Task_Levl_Id;
 
/* =========================== 全局变量 =========================== */
#define TASK_SIZES_ (512)
uint32  __attribute__((aligned(8)))   g_gpio_task_buf[TASK_SIZES_];
 uint32 __attribute__((aligned(8)))   g_can_task_buf[TASK_SIZES_]; 
uint32  __attribute__((aligned(8)))   g_uart_task_buf[TASK_SIZES_]; 
/* =========================== 函数声明 =========================== */
 
void init_all();
 

void task1_entry(uint8 *buf);
void task2_entry(uint8 *buf);
void task3_entry(uint8 *buf); 
 

void task1_entry(uint8 *buf) 
{
 
 
	 
}

void task2_entry(uint8 *buf) 
{
 
    
   
}

 void  task3_entry(uint8 *buf) 
{ 
 
 
} 

 
 
   
int main(void)
{
 
   small_os_init();//系统初始化
 
 
   init_all();
 
	////////////////////////////
 
	for(;;)
	{
 	
          samll_os_run();
          //samll_os_run_ex();
	 
	}
	 
}
 
void init_all()
{
	
 
 //注意目前任务数量必须小于32 ,31已被占用
	//task 
   samll_os_set_max_task(TASK_SET_MAX_ID);
  small_os_set(2,OS_SINGLE,TASK_ID1,task1_entry,NULL);
  small_os_set(1,OS_PERIODIC,TASK_ID2,task2_entry,NULL);	
  small_os_set(1,OS_SINGLE,TASK_ID3,task3_entry,NULL);
 
	
}
 
 
