/*
 * uart_handler.c
 */
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "Assert.h"
#include "MfgTokens.h"
#include "DebugPrint.h"
#include "DebugPrintConfig.h"
#include "AppTimer.h"
#include "SwTimer.h"
#include "events.h"
#include "app_hw.h"

#include "ZAF_Common_helper.h"
#include "ZAF_Common_interface.h"

#include "sl_iostream.h"
#include "sl_iostream_handles.h"
#include "sl_iostream_usart_exp_config.h"
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "SwTimer.h"
#include "CC_Battery.h"


#include "zw_config_rf.h"
#include "Assert.h"
#include "ZW_system_startup_api.h"
#include "CC_DoorLock.h"
#include "zaf_config_security.h"
#include "ZAF_Common_helper.h"
#include "ZAF_Common_interface.h"
#include "ZAF_network_learn.h"
#include "events.h"
#include "ZAF_ApplicationEvents.h"
#include "zaf_event_distributor_soc.h"
#include "zpal_misc.h"
#include "zw_build_no.h"
#include "zaf_protocol_config.h"
#include "string.h"
#include "stdio.h"
#include "CC_Notification.h"
#include "cc_notification_config_api.h"
#include "notification_class_hndlr.h"
#include "battery_class_hndlr.h"
#include "settings_hndlr.h"

sl_iostream_t * exp_iostream = NULL;
uint8_t rbuffer[SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE] = {0};
static uint8_t rx_data[SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE] = {0};
static size_t data_tail = 0;
static bool timer_flag = false;


static SSwTimer UARTCommTimer;

QueueHandle_t UARTTxQueue;

static bool uart_init_queue(void)
{
  bool status = false;
  UARTTxQueue = xQueueCreate(UART_RX_QUEUE_SIZE, UART_RX_DATA_LEN);
  if (NULL != UARTTxQueue)
  {
    status = true;
  }
  else
  {
    status = false;
  }
  
  return status;
}

void UARTTimerCallback(SSwTimer *pTimer)
{
  UNUSED(pTimer);
  set_timer_flag(true);

  //DebugPrintf("\r\nTemperatureTimerCallback!");
}

void set_timer_flag(bool state)
{
  timer_flag = state;
}

bool get_timer_flag(void)
{
  return timer_flag;
}


void UART_timer_init(void)
{
  AppTimerRegister(&UARTCommTimer, false, UARTTimerCallback);
}


void CC_WakeUp_stayAwake3s(void)
{
  zpal_pm_stay_awake(ZAF_getPowerLock(), 3000);
}


void UARTRxTask(void)
{
  size_t bread;
  BaseType_t ret;

  //test
  char test_msg[15] = "USART 1 RX task start \r\n";
  sl_iostream_write(exp_iostream, test_msg, strlen(test_msg));
  //test

  for(;;)
    {
      sl_iostream_read(exp_iostream, rbuffer, SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE, &bread);
      CC_WakeUp_stayAwake3s();

      if (bread > 0)
      {
        for (size_t i = 0; i < bread; i++)
        {
          ret = xQueueSend(UARTTxQueue, &rbuffer[i], 1);
          if (ret == pdFAIL) 
          {
            DPRINT("Failed to send RX data to queue\n");
          }
        }
      }
      vTaskDelay(UART_RX_TASK_DELAY_MS);
    }
}

void UARTDataHndlTask(void)
{
  uint8_t rx_symbol = 0x00;
  BaseType_t ret;

  //test
  char test_msg[15] = "USART 1 HNDL task start \r\n";
  sl_iostream_write(exp_iostream, test_msg, strlen(test_msg));
  //test

  for(;;)
    {
      ret = xQueueReceive(UARTTxQueue, &rx_symbol, 1);
      
      if (ret == pdPASS)
      {
        rx_data[data_tail] = rx_symbol;
        data_tail ++;
      }
      
      //TODO: IPC data processing
      //test
      if (true == setting_hndrl_test(rx_data))
      {
        data_tail = 0;
        memset(rx_data, 0, sizeof(rx_data));
      } else if (true == battery_class_send_status(rx_data, 0) )
      {
        data_tail = 0;
        memset(rx_data, 0, sizeof(rx_data));
      } else if (true == notification_class_uart_data_proc(rx_data, strlen(rx_data)) )
      {
        data_tail = 0;
        memset(rx_data, 0, sizeof(rx_data));
      }
      
            
      //test
      if (data_tail > (SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE - 1))
      {
        data_tail = 0;
        memset(rx_data, 0, sizeof(rx_data));
      }
            // if(bread > 0)
            // {
            //   CC_WakeUp_stayAwake3s();

            //   if ( false == TimerIsActive(&UARTCommTimer))
            //   {
            //     TimerStart(&UARTCommTimer, UART_TIMER_RX_WAIT_MS);
            //   }
            //   else
            //   {
            //     TimerRestart(&UARTCommTimer);
            //   }

            //   // Echo for test
            //   sl_iostream_write(exp_iostream, rbuffer, bread);
            //   // end test
            //   bread = 0;
            // }

            // if(get_timer_flag() == true)
            // {
            //   DebugPrintf("timer is trig \r\n");
            //   set_timer_flag(false);
            //   //TimerStop(&UARTCommTimer);
            // }
      vTaskDelay(UART__DATA_HNDL_TASK_DELAY_MS);
    }
}

void uart_handler_init(void)
{
  exp_iostream = sl_iostream_get_handle("exp");
  BaseType_t xReturned;
  bool status = false;

  xReturned = xTaskCreate((TaskFunction_t)UARTDataHndlTask, "UART_data_proc_task", 1024, NULL, 11, NULL);
  if( xReturned == pdPASS )
  {
    DebugPrintf("UART handler task created \n");
  }
  else
  {
    DebugPrintf("task not created \n");
  }

  xReturned = xTaskCreate((TaskFunction_t)UARTRxTask, "uart_rx_task", 1024, NULL, 12, NULL);
  if( xReturned == pdPASS )
  {
    DebugPrintf("UART handler task created \n");
  }
  else
  {
    DebugPrintf("task not created \n");
  }

  status = uart_init_queue();
  if (true == status)
  {
    DebugPrintf("UART RX queue created \n");
    status = true;
  }
  else
  {
    DebugPrintf("UART RX queue not created \n");
    status = false;
  }

}


void uart_send_command_class_data(uint16_t parameter_number, uint8_t *msg)
{
  char command_set_buf[32] = {0};
  sprintf(command_set_buf, "p_n:%d, p_d:%s \r\n", parameter_number, msg);
  sl_iostream_write(exp_iostream, command_set_buf, strlen(command_set_buf));
}
