/*
 * ipc_door_lock_class_adapter.c
 *
 *  Created on: 5 лип. 2024 р.
 *      Author: Bohdan.Peniak
 */


#include "ipc_door_lock_class_adapter.h"
#include "uart_handler.h"
#include  <stdio.h>


bool class_door_lock_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  UNUSED(current_data_from_z_to_s);
  UNUSED(data_from_z_wave);

  bool status = false;
  
  switch (data_from_z_wave.command)
  {
  case IPC_DOOR_LOCK_CLASS_COMMAND_GET:
    DebugPrintf("IPC Door lock GET \n");

    status = true;
    break;

  case IPC_DOOR_LOCK_CLASS_COMMAND_SET:
    DebugPrintf("IPC Door lock SET \n");

    status = true;
    break;
    
  default:
    break;
  }

  return status;
}
