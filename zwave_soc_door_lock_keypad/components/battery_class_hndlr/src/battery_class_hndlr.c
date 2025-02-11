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
#include "stdlib.h"

#include "battery_class_hndlr.h"

bool uart_zwave_batt_voltage_proc_send(uint8_t bat_level_proc)
{
  return CC_Battery_LevelReport_transmite(NULL, ENDPOINT_ROOT, NULL, bat_level_proc);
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
#ifdef DEBUGPRINT
  DebugPrintf("UART bat voltage mv: %d \n", bat_voltage);
#endif
  return bat_voltage;
}