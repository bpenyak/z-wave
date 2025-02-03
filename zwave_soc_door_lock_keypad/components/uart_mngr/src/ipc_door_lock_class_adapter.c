/*
 * ipc_door_lock_class_adapter.c
 *
 */


#include "ipc_door_lock_class_adapter.h"
#include "uart_handler.h"
#include  <stdio.h>
#include "CC_DoorLock.h"


static ipc_door_lock_data_t door_lock_data = {0};

static bool door_lock_data_validator(uart_command_data_t *data_from_s_to_z)
{
  bool status = true;

  //check door current mode
  if ((IPC_DOOR_LOCK_CLASS_SECURED != data_from_s_to_z->command_data[IPC_DOOR_LOCK_CLASS_REPORT_CURRENT_MODE_POS])
      && (IPC_DOOR_LOCK_CLASS_UNSECURED != data_from_s_to_z->command_data[IPC_DOOR_LOCK_CLASS_REPORT_CURRENT_MODE_POS]))
  {
    status = false;
  }

  //check door lock conditions
  if ((IPC_DOOR_LOCK_CLASS_CONDITIONS_SECURED != data_from_s_to_z->command_data[IPC_DOOR_LOCK_CLASS_REPORT_DOOR_CONDITION_POS])
      && (IPC_DOOR_LOCK_CLASS_CONDITIONS_UNSECURED != data_from_s_to_z->command_data[IPC_DOOR_LOCK_CLASS_REPORT_DOOR_CONDITION_POS]))
  {
    status = false;
  }
  
  return status;
}

uint8_t ipc_door_lock_get_current_mode(void)
{
  return door_lock_data.currentDoorLockMode;
}

void ipc_door_lock_set_current_mode(uint8_t current_mode)
{
  door_lock_data.currentDoorLockMode = current_mode;
}

uint8_t ipc_door_lock_get_condition(void)
{
  return door_lock_data.doorCondition;
}

void ipc_door_lock_set_condition(uint8_t condition)
{
  door_lock_data.doorCondition = condition;
}


bool class_door_lock_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;
  
  switch (data_from_z_wave.command)
  {
  case IPC_DOOR_LOCK_CLASS_COMMAND_GET:
    #ifdef DEBUGPRINT
    DebugPrintf("IPC Door lock GET \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_DOOR_LOCK_OPERATION_GET;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

    #ifdef DEBUGPRINT
    DebugPrintf("data Door Lock class get len: %d, payload %d\n", current_data_from_z_to_s->command_data_len, data_from_z_wave.command_data[0]);
    #endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
    status = true;

    break;

  case IPC_DOOR_LOCK_CLASS_COMMAND_SET:
    #ifdef DEBUGPRINT
    DebugPrintf("IPC Door lock SET \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_DOOR_LOCK_OPERATION_SET;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

    #ifdef DEBUGPRINT
    DebugPrintf("data Door Lock class set len: %d, payload %x\n", current_data_from_z_to_s->command_data_len, data_from_z_wave.command_data[0]);
    #endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
    status = true;

    break;
    
  default:
    break;
  }

  return status;
}


bool ipc_to_class_door_lock_parser(uart_command_data_t *data_from_s_to_z)
{
  bool status = false;

  if ((0 < data_from_s_to_z->command_data_len)
    && (IPC_DOOR_LOCK_CLASS_REPORT_LEN >= data_from_s_to_z->command_data_len))
  {
    if (true == door_lock_data_validator(data_from_s_to_z))
    {
      ipc_door_lock_set_current_mode(data_from_s_to_z->command_data[IPC_DOOR_LOCK_CLASS_REPORT_CURRENT_MODE_POS]);
      ipc_door_lock_set_condition(data_from_s_to_z->command_data[IPC_DOOR_LOCK_CLASS_REPORT_DOOR_CONDITION_POS]);
      status = true;
      
      CC_DoorLock_Operation_Report();

      #ifdef DEBUGPRINT
      DebugPrintf("Door Lock report data:");
      
      for (size_t i = 0; i < data_from_s_to_z->command_data_len; i++)
      {
        DebugPrintf(" %X,", data_from_s_to_z->command_data[i]);
      }
      DebugPrintf("\n");
      #endif
    }else
    {
      #ifdef DEBUGPRINT
      DebugPrintf("Door Lock report data not valid:");
      #endif
    }


  }else
  {
    #ifdef DEBUGPRINT
    DebugPrintf("Door Lock data len not valid");
    #endif
  }
  
  return status;
}
