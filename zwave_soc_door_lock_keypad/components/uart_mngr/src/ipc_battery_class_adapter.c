/*
 * ipc_battery_class_adapter.c
 *
 */

#include "ipc_battery_class_adapter.h"
#include "battery_class_hndlr.h"

bool class_battery_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;
  switch (data_from_z_wave.command)
  {
  case IPC_BATTERY_COMMAND_GET:
    #ifdef DEBUGPRINT
    DebugPrintf("data battery class is GET \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_BATT_LVL_GET;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET; 
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

    #ifdef DEBUGPRINT
    DebugPrintf("data battery class get len: %d\n", strlen(data_from_z_wave.command_data));
    #endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, strlen(data_from_z_wave.command_data));
    status = true;
    break;
  
  default:
    break;
  }

  return status;
}

bool ipc_to_class_battery_parser(uart_command_data_t *data_from_s_to_z)
{
  bool status = false;
    
  if (0 < strlen(data_from_s_to_z->command_data))
  {
    uart_zwave_batt_voltage_proc_send(data_from_s_to_z->command_data[IPC_BATTERY_COMMAND_DATA_PROC_POS]);
  }

  status = true;

  #ifdef DEBUGPRINT
  DebugPrintf("data battery class battery in proc: %X \n", data_from_s_to_z->command_data[IPC_BATTERY_COMMAND_DATA_PROC_POS]);
  #endif
  
  return status;
}