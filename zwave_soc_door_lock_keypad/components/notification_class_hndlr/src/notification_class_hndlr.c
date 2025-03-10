#include "notification_class_hndlr.h"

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
#include "CC_Notification.h"
#include "cc_notification_config_api.h"

static void parsing_notification_arg(uint8_t * notifications_arg, uint8_t arg_len, uint8_t *command_data)
{
  uint8_t data_cnt = 0;
  uint8_t temp_command_data[NOTIFICATION_CLASS_HNDLR_COMMAND_ARG_LEN] = {0};

  for (size_t i = 0; i < NOTIFICATIO_DATA_POSITION_MAX; i++)
  {
    memset(temp_command_data, 0, sizeof(temp_command_data));
    for (size_t j = 0; j < NOTIFICATION_CLASS_HNDLR_COMMAND_ARG_LEN; j++)
    {
      temp_command_data[j] = notifications_arg[data_cnt++];
    }
    command_data [i] = strtol(temp_command_data, NULL, 16); 

    if (data_cnt >= arg_len)
    {
      break;
    }
  }
}

static int8_t get_notification_type_index(uint8_t *data)
{
  int8_t notification_type = -1;

  notification_type = cc_notification_get_index_by_type_and_endpoint(data[NOTIFICATION_TYPE_POS], NOTIFICATION_ENDPOINT);

  return notification_type;
}

static bool check_notification_type(uint8_t * data)
{
  bool status = false;
  int8_t notification_type = -1;

  do
  {
    notification_type = cc_notification_get_index_by_type_and_endpoint(data[NOTIFICATION_TYPE_POS], NOTIFICATION_ENDPOINT);
    if (notification_type < 0)
    {
      break;
    }
    status = true;

  } while (0);
  
  return status;
}

static bool check_notification_event(uint8_t * data)
{
  bool status = false;
  int8_t notification_event = -1;
  int8_t notification_index = -1;
  
  do
  {
    notification_index = get_notification_type_index(data);
    if (notification_index < 0)
    {
      break;
    }
    
    notification_event = cc_notification_find_event(data[NOTIFICATION_EVENT_POS], notification_index);
    if (notification_event < 0)
    {
      break;
    }
    status = true;

  } while (0);
  
  return status;
}

static bool check_alarm_type(uint8_t * data)
{
  bool status = false;

  if ((data[NOTIFICATION_ALARM_TYPE_POS] >= NOTIFICATION_CLASS_ALARM_TYPE_MIN)
      && (data[NOTIFICATION_ALARM_TYPE_POS] <= NOTIFICATION_CLASS_ALARM_TYPE_MAX))
  {
    status = true;
  }
  
  return status;
}

static bool check_alarm_level(uint8_t * data)
{
  bool status = false;

  if ((data[NOTIFICATION_ALARM_LEVEL_POS] >= NOTIFICATION_CLASS_ALARM_LEVEL_MIN)
      && (data[NOTIFICATION_ALARM_LEVEL_POS] <= NOTIFICATION_CLASS_ALARM_LEVEL_MAX))
  {
    status = true;
  }
  
  return status;
}

static bool check_alarm_type_param_len(uint8_t * data)
{
  bool status = false;

  if ((data[NOTIFICATION_EVENT_PARAM_LEN_POS] <= EVT_PARAM_MAX_LEN))
  {
    status = true;
  }
  
  return status;
}

static bool notification_data_validator(uint8_t *cmd_data)
{
  bool status = true;

  status &= check_notification_type(cmd_data);  
  status &= check_notification_event(cmd_data); 
  status &= check_alarm_type(cmd_data);
  status &= check_alarm_level(cmd_data);  
  status &= check_alarm_type_param_len(cmd_data);

  return status;
}

static bool check_notification_argument_len(uint8_t len)
{
  bool status = false;

  if (len > NOTIFICATION_CLASS_HNDLR_MAX_COMMAND_DATA_LEN_BYTES)
  {
    status = true;
  }
  
  return status;
}

void convert_command_char_to_hex(uint8_t * notifications, uint8_t notification_len, uint8_t *command_data)
{
  do
  {
    if (check_notification_argument_len(notification_len))
    {
      break;
    }
    parsing_notification_arg(notifications, notification_len, command_data);

  } while (0);
  
}

bool notification_class_set_notification(uint8_t *command_data)
{
  bool status = false;

  notification_class_hndlr_data_t notification_data = {0};

  do
  {
    if(true == notification_data_validator(command_data))
    {
      notification_data.alarm_type = command_data[NOTIFICATION_ALARM_TYPE_POS];
      notification_data.alarm_level = command_data[NOTIFICATION_ALARM_LEVEL_POS];
      notification_data.notification_type_index = cc_notification_get_index_by_type_and_endpoint(command_data[NOTIFICATION_TYPE_POS], NOTIFICATION_ENDPOINT);
      notification_data.notification_event = command_data[NOTIFICATION_EVENT_POS];
      notification_data.event_param_len = command_data[NOTIFICATION_EVENT_PARAM_LEN_POS];

      memcpy(&notification_data.event_param_data, &command_data[NOTIFICATION_EVENT_PARAM_DATA_POS], notification_data.event_param_len);
      CC_Notification_TriggerAndTransmit( notification_data.notification_type_index,
                                    notification_data.alarm_type,
                                    notification_data.alarm_level,
                                    notification_data.notification_event,
                                    notification_data.event_param_data,
                                    notification_data.event_param_len,
                                    NULL,
                                    false);
      //TODO: check result
      status = true; 
    }

  } while (0);

  return status;
}


bool notification_class_uart_data_proc(uint8_t * notifications, uint8_t notification_len)
{
  bool status = false;

      if (strstr((const char*)notifications, "\r\n"))
      {
        #ifdef DEBUGPRINT
        DebugPrintf("%s", notifications);
        #endif
        uint8_t data[4] = {0};

        //test
        convert_command_char_to_hex(notifications, notification_len, data);
        //test

        notification_class_set_notification(data);
        status = true;
      }
  return status;
}
