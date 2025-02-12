/*
 * ipc_time_class_adapter.c
 *
 */

#include "ipc_time_class_adapter.h"
#include "CC_Time.h"
#include "AppTimer.h"
#include "SwTimer.h"
#include "ZAF_Common_helper.h"
#include "ZAF_Common_interface.h"
#include "DebugPrint.h"
#include "DebugPrintConfig.h"
#include "events.h"

static SSwTimer DateTimeGetTimer;
void ZCB_GetDateTimeCallback(SSwTimer *pTimer);

void DateTimeTimerInit(void)
{
  AppTimerRegister(&DateTimeGetTimer, true, ZCB_GetDateTimeCallback);
}

void DateTimeTimerStart(void)
{
  if (EINCLUSIONSTATE_SECURE_INCLUDED == ZAF_GetInclusionState())
  {
    TimerStart(&DateTimeGetTimer, DATE_GET_ONCE_INTERVAL_SEC * 1000);
  }

}

void request_date_from_base_station(void)
{
  cc_time_request_date();
}

void request_time_from_base_station(void)
{
  cc_time_request_time();
}


void ZCB_GetDateTimeCallback(SSwTimer *pTimer)
{
  UNUSED(pTimer);

  static bool get_date = false;
  static bool get_time = false;
  /* Send a get date time to the lifeline  */
  if (false == get_ota_state())
  {
    if (false == get_date)
    {
      get_date = true;
      if (false == zaf_event_distributor_enqueue_app_event(EVENT_APP_GET_DATE))
      {
        DPRINT("\r\n** Get Date  command sent FAILED\r\n");
      }
      TimerStop(&DateTimeGetTimer);
      TimerStart(&DateTimeGetTimer, TIME_GET_ONCE_INTERVAL_SEC * 1000);

    }
    else if (false == get_time)
    {
      get_time = true;
      if (false == zaf_event_distributor_enqueue_app_event(EVENT_APP_GET_TIME))
      {
        DPRINT("\r\n** Get Time command sent FAILED\r\n");
      }
      TimerStop(&DateTimeGetTimer);
    }
  }
}

bool class_time_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;
  
  switch (data_from_z_wave.command)
  {

  case IPC_TIME_CLASS_TIME_REPORT:
    #ifdef DEBUGPRINT
    DebugPrintf("Time class Time report \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_TIME_SET_DATA;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;
  
    #ifdef DEBUGPRINT
    DebugPrintf("Time class Time len: %d\n", current_data_from_z_to_s->command_data_len);
    #endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
    status = true;
    break;

  case IPC_TIME_CLASS_DATE_REPORT:
    #ifdef DEBUGPRINT
    DebugPrintf("Time class Date report \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_TIME_SET_DATA;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;
  
    #ifdef DEBUGPRINT
    DebugPrintf("Time class Date len: %d\n", current_data_from_z_to_s->command_data_len);
    #endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
    status = true;
    break;

  case IPC_TIME_CLASS_DATE_GET:
    #ifdef DEBUGPRINT
    DebugPrintf("Time class Date GET \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_TIME_GET_DATA;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;
  
    #ifdef DEBUGPRINT
    DebugPrintf("Time class Date len: %d\n", current_data_from_z_to_s->command_data_len);
    #endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
    status = true;
    break;

  case IPC_TIME_CLASS_TIME_GET:
    #ifdef DEBUGPRINT
    DebugPrintf("Time class Time GET \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_TIME_GET_DATA;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

    #ifdef DEBUGPRINT
    DebugPrintf("Time class Time len: %d\n", current_data_from_z_to_s->command_data_len);
    #endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
    status = true;
    break;

  default:
    break;
  }

  return status;
}

bool class_ipc_to_time_parser(uart_command_data_t *data_from_s_to_z)
{
  bool status = false;

  switch (data_from_s_to_z->command)
  {
  case UART_CMD_FROM_S_TO_Z_TIME_SET_DATA:
    if (0 < data_from_s_to_z->command_data_len)
    {
      if (IPC_TIME_CLASS_TYPE_DATE == data_from_s_to_z->command_data[IPC_TIME_CLASS_DATE_TIME_TYPE_POS])
      {
        cc_time_report_date(data_from_s_to_z->command_data);
        status = true;
      }else if (IPC_TIME_CLASS_TYPE_TIME == data_from_s_to_z->command_data[IPC_TIME_CLASS_DATE_TIME_TYPE_POS])
      {
        cc_time_report_time(data_from_s_to_z->command_data);
        status = true;
      }

      #ifdef DEBUGPRINT
      DebugPrintf("data Time class get:");
      for (size_t i = 0; i < data_from_s_to_z->command_data_len; i++)
      {
        DebugPrintf(" %X,", data_from_s_to_z->command_data[i]);
      }
      DebugPrintf("\n");
      #endif
          
    }
    break;

  case UART_CMD_FROM_S_TO_Z_TIME_GET_DATA:
      if (IPC_TIME_CLASS_TYPE_DATE == data_from_s_to_z->command_data[IPC_TIME_CLASS_DATE_TIME_TYPE_POS])
      {
        if (false == zaf_event_distributor_enqueue_app_event(EVENT_APP_GET_DATE))
        {
          DPRINT("\r\n** Get Date  command sent FAILED\r\n");
        }else
        {
          status = true;
        }
        
      }else if (IPC_TIME_CLASS_TYPE_TIME == data_from_s_to_z->command_data[IPC_TIME_CLASS_DATE_TIME_TYPE_POS])
      {
        if (false == zaf_event_distributor_enqueue_app_event(EVENT_APP_GET_TIME))
        {
          DPRINT("\r\n** Get Time  command sent FAILED\r\n");
        }else
        {
          status = true;
        }
      }
    break;

  default:
    break;
  }
  

    
  return status;
}