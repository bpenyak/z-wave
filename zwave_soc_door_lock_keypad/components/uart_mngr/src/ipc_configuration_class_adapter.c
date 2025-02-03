/*
 * ipc_configuration_class_adapter.c
 *
 */


#include "ipc_configuration_class_adapter.h"
#include "ZW_typedefs.h"
#include "configuration_class_hndlr.h"

static void class_configuration_revert_bytes(uart_command_data_t *current_data_from_z_to_s)
{
  uint8_t temp_data[IPC_CONFIGURATION_CLASS_DATA_LEN_MAX] = {0};
  uint8_t counter = 0;

  for (size_t i = current_data_from_z_to_s->command_data_len; i > 0; i--)
  {
    temp_data[counter++] = current_data_from_z_to_s->command_data[i-1];
  }
  
  memcpy(current_data_from_z_to_s->command_data, temp_data, current_data_from_z_to_s->command_data_len);

}

bool class_configuration_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;
   switch (data_from_z_wave.command)
   {
   case IPC_CONFIGURATION_CLASS_COMMAND_GET:
      #ifdef DEBUGPRINT
     DebugPrintf("Configuration class is GET \n");
     #endif
     current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_PARAMETER_GET;
     current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
     current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
     current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

     #ifdef DEBUGPRINT
     DebugPrintf("data configuration class get len: %d\n", current_data_from_z_to_s->command_data_len);
     #endif
     memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
     status = true;
     break;

   case IPC_CONFIGURATION_CLASS_COMMAND_SET:
    
     #ifdef DEBUGPRINT
     DebugPrintf("Configuration class is SET \n");
     #endif
     current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_PARAMETER_SET;
     current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
     current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
     current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;
    
     #ifdef DEBUGPRINT
     DebugPrintf("data configuration class SET len: %d\n", current_data_from_z_to_s->command_data_len);
     #endif
     memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
     class_configuration_revert_bytes(current_data_from_z_to_s);
     status = true;
     break;

   default:
     break;
   }

  return status;
}

bool ipc_to_class_configuration_parser(uart_command_data_t *data_from_s_to_z)
{
  bool status = false;

    
  if (0 < data_from_s_to_z->command_data_len)
  {
    configuration_class_set_configuration(data_from_s_to_z->command_data);
  }

  status = true;

  #ifdef DEBUGPRINT
  DebugPrintf("data configuration class set:");
  
  for (size_t i = 0; i < data_from_s_to_z->command_data_len; i++)
  {
    DebugPrintf(" %X,", data_from_s_to_z->command_data[i]);
  }
  DebugPrintf("\n");
  #endif
    
  return status;
}
