/*
 * ipc_configuration_class_adapter.c
 *
 */


#include "ipc_configuration_class_adapter.h"


bool class_configuration_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;
   switch (data_from_z_wave.command)
   {
   case IPC_CONFIGURATION_CLASS_COMMAND_GET:
     DebugPrintf("Configuration class is GET \n");
     current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_PARAMETER_GET;
     current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
     current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
     current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

     DebugPrintf("data configuration class get len: %d\n", current_data_from_z_to_s->command_data_len);
     memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
     status = true;
     break;

   case IPC_CONFIGURATION_CLASS_COMMAND_SET:

     break;

   default:
     break;
   }

  return status;
}

bool ipc_to_class_configuration_parser(uart_command_data_t *data_from_s_to_z)
{
  bool status = false;
  UNUSED(data_from_s_to_z);
    
  // if (0 < strlen(data_from_s_to_z->command_data))
  // {
  //   notification_class_set_notification(data_from_s_to_z->command_data);
  // }

  // status = true;

  // DebugPrintf("data notifications class:");
  // for (size_t i = 0; i < strlen(data_from_s_to_z->command_data); i++)
  // {
  //   DebugPrintf(" %X,", data_from_s_to_z->command_data[i]);
  // }
  // DebugPrintf("\n");
    
  return status;
}