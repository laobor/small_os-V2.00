 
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
 
void timer2_init(void);
void task1_entry(uint8 *buf);
void task2_entry(uint8 *buf);
void task3_entry(uint8 *buf); 
 

void task1_entry(uint8 *buf) 
{
 
     while (1) 
			 {
          	g_test_index1++;
    }
	 
}

void task2_entry(uint8 *buf) 
{
      while (1) 
			 {
     g_test_index1++;
    }
}

 void  task3_entry(uint8 *buf) 
{ 
 
	  uint32 temp =0;
  static  volatile  int  i =0; 
    while (1) 
			 {
            i++;
        // for (i = 0; i < 100000; i++){};
    }
} 

/* =========================== Timer2 初始化 =========================== */
void timer2_init(void) 
{
    uint32_t timer_clock;
    uint16_t prescaler;
    uint32_t period;
    timer_parameter_struct timer_initpara;
	  nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);
    rcu_periph_clock_enable(RCU_TIMER2);
    timer_clock = SystemCoreClock;
   
    prescaler = 59;
    period = 999;

    
    timer_deinit(TIMER2);
    timer_struct_para_init(&timer_initpara);
    timer_initpara.prescaler         = prescaler;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = period;
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER2, &timer_initpara);
 //   timer_disable(TIMER2);
    timer_interrupt_enable(TIMER2, TIMER_INT_UP);
    nvic_irq_enable(TIMER2_IRQn, 0, 0);
    timer_enable(TIMER2);
  nvic_irq_enable(PendSV_IRQn, 2, 2);
}

/* =========================== 中断服务函数（C 语言） =========================== */

void TIMER2_IRQHandler(void)

{
    /* 清除中断标志 */
    if (timer_interrupt_flag_get(TIMER2, TIMER_INT_FLAG_UP) != RESET) 
		{
 
				// if(samll_time_irq() ==0)
				 {
					 samll_time_irq();
			    SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
			  }
 

        timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);
    }
   
}

/* =========================== 主函数 =========================== */
 
int main(void)
{
 uint32 psp_val;
 extern void start_first_task();
 memset((uint8 *)g_uart_task_buf,0,4*TASK_SIZES_);
 small_os_init();//系统初始化
  
 //添加线程、栈缓冲

small_os_init_task(TASK_ID1, task1_entry, g_gpio_task_buf,TASK_SIZES_);
small_os_init_task(TASK_ID3, task2_entry,g_can_task_buf,TASK_SIZES_);
small_os_init_task(TASK_ID4, task3_entry,g_uart_task_buf,TASK_SIZES_);
 
   init_all();
__disable_irq();	
  timer2_init();	

  psp_val =small_os_get_val();
    __set_PSP(psp_val);
   __set_CONTROL(0x02);   /* 线程模式使用 PSP */
   __ISB();
  __DSB();
  
 timer_enable(TIMER2);
  __enable_irq();
 
	////////////////////////////
 psp_val =0;
	for(;;)
	{
		psp_val++;
 
 
	}
	 
}
 
 
 
