/*
 * ipc_inclusion_data_adapter.c
 *
 */

#include "ipc_inclusion_data_adapter.h"



bool class_inclusion_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;
  switch (data_from_z_wave.command)
  {
  case IPC_INCLUSION_SET_CMD:
    #ifdef DEBUGPRINT
    DebugPrintf("Inclusion data is set \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_INCLUSION_STATUS_SET;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET; 
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

    #ifdef DEBUGPRINT
    DebugPrintf("Inclusion data set len: %d\n",current_data_from_z_to_s->command_data_len);
    #endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, data_from_z_wave.command_data_len);
    status = true;
    break;
  
  default:
    break;
  }

  return status;
}
