#include "ipc_ota_class_adapter.h"

static uint16_t fw_target_1 = 0;
static uint16_t fw_target_2 = 0;

static bool set_fw_evt[2] = {false};

static void set_target_fw_version(uint8_t target, uint8_t maj_data, uint8_t min_data)
{
  switch (target)
  {
  case IPC_OTA_TARGET_1:
    fw_target_1 = ((uint16_t)maj_data << 8) | min_data;
    set_fw_evt[TARGET_STM_VERSION_STAT_POS] = true;
    break;

  case IPC_OTA_TARGET_2:
    fw_target_2 = ((uint16_t)maj_data << 8) | min_data;
    set_fw_evt[TARGET_NXP_VERSION_STAT_POS] = true;
    break;

  default:
    break;
  }

}

bool get_target_fw_version_set_status(uint8_t target_num)
{
  return set_fw_evt[target_num];
}

uint16_t get_target_fw_version(uint8_t target_num)
{
  uint16_t result = 0;

  switch (target_num)
  {
  case IPC_OTA_TARGET_1:
    result = fw_target_1;
    break;

  case IPC_OTA_TARGET_2:
    result = fw_target_2;
    break;

  default:
    break;
  }
  
  return result;
}

bool class_ota_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;
  switch (data_from_z_wave.command)
  {
  case UART_CMD_FROM_Z_TO_S_FW_VERSION_GET:
    #ifdef DEBUGPRINT
    DebugPrintf("OTA fw version get \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_FW_VERSION_GET;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET; 
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

    #ifdef DEBUGPRINT
    DebugPrintf("OTA fw version_get len: %d\n",current_data_from_z_to_s->command_data_len);
    #endif
    
    if (UART_DATA_FRAME_LEN_MAX > data_from_z_wave.command_data_len)
    {
      memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, data_from_z_wave.command_data_len);
      status = true;
    }
    break;

  case UART_CMD_FROM_Z_TO_S_OTA_PACKET_SET:
    #ifdef DEBUGPRINT
    DebugPrintf("OTA fw packet set \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_OTA_PACKET_SET;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

    #ifdef DEBUGPRINT
    DebugPrintf("OTA fw packet len: %d\n",current_data_from_z_to_s->command_data_len);
    #endif

    if (UART_DATA_FRAME_LEN_MAX > data_from_z_wave.command_data_len)
    {
      memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, data_from_z_wave.command_data_len);
      status = true;
    }
    

    break;

  default:
    break;
  }

  return status;
}

bool class_ipc_to_ota_parser(uart_command_data_t *data_from_s_to_z)
{
  bool status = false;
  
  switch (data_from_s_to_z->command)
  {
  case UART_CMD_FROM_S_TO_Z_FW_VERSION_SET:
    #ifdef DEBUGPRINT
    DebugPrintf("OTA fw version set \n");
    #endif
    if (data_from_s_to_z->command_data_len > IPC_OTA_FW_VERSION_CMD_HEADER_LEN)
    {
      #ifdef DEBUGPRINT
      DebugPrintf("OTA target_%d \n",  data_from_s_to_z->command_data[IPC_OTA_FW_VERSION_TARGET_NAM_POS]);
      DebugPrintf("OTA FW_MAJ: %d \n", data_from_s_to_z->command_data[IPC_OTA_FW_VERSION_MAJ_POS]);
      DebugPrintf("OTA FW_MIN: %d \n", data_from_s_to_z->command_data[IPC_OTA_FW_VERSION_MIN_POS]);
      #endif
      set_target_fw_version(data_from_s_to_z->command_data[IPC_OTA_FW_VERSION_TARGET_NAM_POS], data_from_s_to_z->command_data[IPC_OTA_FW_VERSION_MAJ_POS], data_from_s_to_z->command_data[IPC_OTA_FW_VERSION_MIN_POS]);

    }

    status = true;
    break;

  default:
    break;
  }

  return status;
}

bool ipc_ota_request_fw_version(uint8_t ota_target_number)
{
  bool status = false;
  uart_z_data_t conf_data ={0};

  if (ota_target_number < IPC_OTA_MAX_TARGET_VAL)
  {
    conf_data.z_wave_module = Z_WAWE_OTA_MODULE;
    conf_data.command = IPC_OTA_FW_VERSION_CMD_GET;
    conf_data.command_data_len = IPC_OTA_FW_VERSION_CMD_GET_LEN;
    #ifdef DEBUGPRINT
    DebugPrintf("GET FW target_%d version \n", ota_target_number);
    #endif
    conf_data.command_data[IPC_OTA_FW_VERSION_TARGET_NAM_POS] = ota_target_number;

     uart_set_to_back_data_to_queue_from_z_to_s(conf_data);
    status = true;
  }
  
  return status;
}
