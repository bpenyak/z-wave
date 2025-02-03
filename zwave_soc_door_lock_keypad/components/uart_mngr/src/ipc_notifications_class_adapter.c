/*
 * ipc_notifications_class_adapter.c
 *
 */

#include "ipc_notifications_class_adapter.h"
#include "notification_class_hndlr.h"

bool class_notifications_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;
   switch (data_from_z_wave.command)
   {
   case IPC_NOTIFICATION_CLASS_COMMAND_GET:
     #ifdef DEBUGPRINT
     DebugPrintf("Notification class is GET \n");
     #endif
     current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_NOTIFICATION_GET;
     current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
     current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
     current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

     #ifdef DEBUGPRINT
     DebugPrintf("data notification class get len: %d\n", current_data_from_z_to_s->command_data_len);
     #endif
     memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
     status = true;
     break;
  
   default:
     break;
   }

  return status;
}

bool ipc_to_class_notifications_parser(uart_command_data_t *data_from_s_to_z)
{
  bool status = false;
    
  if (0 < data_from_s_to_z->command_data_len)
  {
    notification_class_set_notification(data_from_s_to_z->command_data);
  }

  status = true;

  #ifdef DEBUGPRINT
  DebugPrintf("data notifications class:");

  for (size_t i = 0; i < data_from_s_to_z->command_data_len; i++)
  {
    DebugPrintf(" %X,", data_from_s_to_z->command_data[i]);
  }
  DebugPrintf("\n");
  #endif
  
  return status;
}
