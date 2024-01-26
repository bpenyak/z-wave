/*
 * ipc_notifications_class_adapter.c
 *
 */

#include "ipc_notifications_class_adapter.h"
#include "notification_class_hndlr.h"

bool class_notifications_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;
  UNUSED(current_data_from_z_to_s);
  UNUSED(data_from_z_wave);
  // switch (data_from_z_wave.command)
  // {
  // case IPC_BATTERY_COMMAND_GET:
  //   DebugPrintf("data battery class is GET \n");
  //   current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_BATT_LVL_GET;
  //   current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET; 
  //   current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;

  //   DebugPrintf("data battery class get len: %d\n", strlen(data_from_z_wave.command_data));
  //   memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, strlen(data_from_z_wave.command_data));
  //   status = true;
  //   break;
  
  // default:
  //   break;
  // }

  return status;
}

bool ipc_to_class_notifications_parser(uart_command_data_t *data_from_s_to_z)
{
  bool status = false;
    
  if (0 < strlen(data_from_s_to_z->command_data))
  {
    notification_class_set_notification(data_from_s_to_z->command_data);
  }

  status = true;

  DebugPrintf("data notifications class:");
  for (size_t i = 0; i < strlen(data_from_s_to_z->command_data); i++)
  {
    DebugPrintf(" %X,", data_from_s_to_z->command_data[i]);
  }
  DebugPrintf("\n");
    
  return status;
}
