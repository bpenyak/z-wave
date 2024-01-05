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

sl_iostream_t * exp_iostream = NULL;
uint8_t rbuffer[SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE] = {0};
static uint8_t rx_data[SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE] = {0};
static bool timer_flag = false;

static bool uart_zwave_batt_voltage_mv_send(uint8_t bat_level_proc);
static uint16_t get_start_index_substr_in_str(uint8_t *str, uint8_t *substr);
static bool isNumeric(const char* s);

static SSwTimer UARTCommTimer;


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


void UARTHandlerTask(void)
{
  size_t bread;
  size_t cnt = 0;
  static size_t data_tail = 0;
  char test_msg[15] = "Hi USART 1 \r\n";

  sl_iostream_write(exp_iostream, test_msg, strlen(test_msg));

  for(;;)
    {
      sl_iostream_read(exp_iostream, rbuffer, SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE, &bread);

      if (data_tail > SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE)
      {
        data_tail = 0;
        memset(rx_data, 0, sizeof(rx_data));
      }

      if (bread > 0)
      {
        memcpy(&rx_data[data_tail], rbuffer, bread);
        data_tail += bread;
      }
      
      if (strstr((const char*)rx_data, "\r"))
      {
        DebugPrintf("%s", rx_data);
        //sl_iostream_write(exp_iostream, rx_data, strlen(rx_data));
        static uint8_t supportedEvents = NOTIFICATION_EVENT_HOME_SECURITY_MOTION_DETECTION_UNKNOWN_LOCATION;
        (void) CC_Notification_TriggerAndTransmit(0,
                                                  supportedEvents,
                                                  NULL,
                                                  0,
                                                  NULL,
                                                  false);

        if (strstr((const char*)rx_data, "bat:"))
        {
          uint8_t data_idx = 0;
          uint8_t data_str[4] = {0};
          uint8_t i = 0;
          uint8_t bat_lvl = 0;

          data_idx = get_start_index_substr_in_str(rx_data, "bat:");
          data_idx += strlen("bat:");

          for (; rx_data[data_idx] != '\r'; data_idx++)
          {
            data_str[i++] = rx_data[data_idx];
          }
          
          if (isNumeric(data_str))
          {
            bat_lvl = atoi(data_str);

            if (bat_lvl > 100)
            {
              bat_lvl = 100;
            }
            DebugPrintf("Bat_lvl: %d", bat_lvl);
            uart_zwave_batt_voltage_mv_send(bat_lvl);
          }
        }
        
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
      vTaskDelay(100);
    }
}


void uart_handler_init(void)
{
  exp_iostream = sl_iostream_get_handle("exp");
  BaseType_t xReturned;

  xReturned = xTaskCreate((TaskFunction_t)UARTHandlerTask, "uart_hndlr_task", 1024, NULL, 12, NULL);
  if( xReturned == pdPASS )
  {
    DebugPrintf("UART handler task created \n");
  }
  else
  {
    DebugPrintf("task not created \n");
  }

}


uint32_t uart_get_batt_voltage_mv(void)
{
  static uint32_t bat_voltage = 2300;

  if (bat_voltage <= 3000)
  {
    bat_voltage += 100;
  }
  else
  {
    bat_voltage = 2300;
  }
  
  DebugPrintf("UART bat voltage mv: %d \n", bat_voltage);

  return bat_voltage;
}

void uart_send_command_class_data(uint16_t parameter_number, uint8_t *msg)
{
  char command_set_buf[32] = {0};
  sprintf(command_set_buf, "p_n:%d, p_d:%s \r\n", parameter_number, msg);
  sl_iostream_write(exp_iostream, command_set_buf, strlen(command_set_buf));
}

static bool uart_zwave_batt_voltage_mv_send(uint8_t bat_level_proc)
{
  return CC_Battery_LevelReport_uart(NULL, ENDPOINT_ROOT, NULL, bat_level_proc);
}

static uint16_t get_start_index_substr_in_str(uint8_t *str, uint8_t *substr)
{
  uint32_t start_str_addr = 0;
  uint32_t start_sub_str_addr = 0;
  uint16_t index = 0;

  start_str_addr = (uint32_t)str;
  start_sub_str_addr = (uint32_t)strstr(str, substr);

  if (start_sub_str_addr >= start_str_addr)
  {
    index = start_sub_str_addr - start_str_addr;
  }

  return index;
}

static bool isNumeric(const char* s)
{
    while(*s){
        if(*s < '0' || *s > '9')
            return false;
        ++s;
    }
    return true;
}
