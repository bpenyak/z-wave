/*
 * battery_class_hndlr.c
 *
 */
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
#include "sl_iostream_leuart_exp_config.h"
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
#include "stdlib.h"

#include "battery_class_hndlr.h"

static uint16_t get_start_index_substr_in_str(uint8_t *str, uint8_t *substr);
static bool isNumeric(const char* s);

bool uart_zwave_batt_voltage_proc_send(uint8_t bat_level_proc)
{
  return CC_Battery_LevelReport_transmite(NULL, ENDPOINT_ROOT, NULL, bat_level_proc);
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


// bool battery_class_send_status(uint8_t * data, uint8_t data_len)
// {
//   //test functions
//   UNUSED(data_len);
//   bool status = false;

//   if (strstr((const char*)data, "\r\n"))
//   {
//     if (strstr((const char*)data, "bat:"))
//     {
//       uint8_t data_idx = 0;
//       uint8_t data_str[4] = {0};
//       uint8_t i = 0;
//       uint8_t bat_lvl = 0;

//       data_idx = get_start_index_substr_in_str(data, "bat:");
//       data_idx += strlen("bat:");

//         for (; data[data_idx] != '\r'; data_idx++)
//         {
//           data_str[i++] = data[data_idx];
//         }

//         if (isNumeric(data_str))
//         {
//           bat_lvl = atoi(data_str);

//           if (bat_lvl > 100)
//           {
//             bat_lvl = 100;
//           }
//           DebugPrintf("Bat_lvl: %d", bat_lvl);
//           uart_zwave_batt_voltage_mv_send(bat_lvl);
//         }
//         status = true;
//     }
//   }
//   return status;
// }
