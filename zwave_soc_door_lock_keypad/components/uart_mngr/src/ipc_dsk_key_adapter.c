/*
 * ipc_dsk_key_adapter.c
 *
 */

#include "ipc_dsk_key_adapter.h"
#include "AppTimer.h"
#include "SwTimer.h"
#include "ZAF_Common_helper.h"
#include "ZAF_Common_interface.h"
#include "DebugPrint.h"
#include "DebugPrintConfig.h"
#include "events.h"
#include "dsk_hndlr.h"

bool class_dsk_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;

  switch (data_from_z_wave.command)
  {

  case UART_CMD_FROM_Z_TO_S_DSK_SET_DATA:
#ifdef DEBUGPRINT
    DebugPrintf("DSK/FW key set \n");
#endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_DSK_SET_DATA;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len + 2;

#ifdef DEBUGPRINT
    DebugPrintf("DSK_FW key len: %d\n", current_data_from_z_to_s->command_data_len);
#endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
    status = true;
    break;

  default:
    break;
  }

  return status;
}

bool class_ipc_to_dsk_parser(uart_command_data_t *data_from_s_to_z)
{
  bool status = false;
  uart_z_data_t conf_data = {0};
  uint8_t dsk_key[IPC_DSK_KEY_LEN] = {0};
  uint8_t fw_data[IPC_FW_VER_LEN] = {0};

  switch (data_from_s_to_z->command)
  {
  case UART_CMD_FROM_S_TO_Z_DSK_GET_DATA:

    if (IPC_DSK_GET_TYPE_VAL == data_from_s_to_z->command_data[IPC_DSK_GET_TYPE_POS])
    {
      dsk_hndlr_get_key(dsk_key);
      memset(&conf_data, 0, sizeof(uart_z_data_t));
      conf_data.z_wave_module = Z_WAVE_DSK_KEY_MODULE;
      conf_data.command = UART_CMD_FROM_Z_TO_S_DSK_SET_DATA;
      conf_data.command_data_len = IPC_DSK_KEY_LEN;
#ifdef DEBUGPRINT
      DebugPrintf("DSK key get is triggered \n");
#endif

      conf_data.command_data[IPC_DSK_DATA_LEN_POS] = IPC_DSK_KEY_LEN;
      conf_data.command_data[IPC_DSK_DATA_TYPE_POS] = IPC_DSK_GET_TYPE_VAL;

      memcpy(&conf_data.command_data[IPC_DSK_DATA_TYPE_POS + 1], dsk_key, IPC_DSK_KEY_LEN);
      uart_set_data_to_queue_from_z_to_s(conf_data);
      status = true;
    }
    else if (IPC_FW_VERSION_GET_TYPE_VAL == data_from_s_to_z->command_data[IPC_DSK_GET_TYPE_POS])
    {
      dsk_hndlr_get_fw_ver(fw_data);
      memset(&conf_data, 0, sizeof(uart_z_data_t));
      conf_data.z_wave_module = Z_WAVE_DSK_KEY_MODULE;
      conf_data.command = UART_CMD_FROM_Z_TO_S_DSK_SET_DATA;
      conf_data.command_data_len = IPC_FW_VER_LEN;
#ifdef DEBUGPRINT
      DebugPrintf("FW get is triggered \n");
#endif

      conf_data.command_data[IPC_DSK_DATA_LEN_POS] = IPC_FW_VER_LEN;
      conf_data.command_data[IPC_DSK_DATA_TYPE_POS] = IPC_FW_VERSION_GET_TYPE_VAL;

      memcpy(&conf_data.command_data[IPC_DSK_DATA_TYPE_POS + 1], fw_data, IPC_FW_VER_LEN);
      uart_set_data_to_queue_from_z_to_s(conf_data);
      status = true;
    }

    break;

  default:
    break;
  }
  return status;
}
