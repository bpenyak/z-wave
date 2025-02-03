/*
 * ipc_user_code_class_adapter.c
 *
 */

#include "ipc_user_code_class_adapter.h"

/*
 * ipc_configuration_class_adapter.c
 *
 */


#include "ipc_configuration_class_adapter.h"
#include "ZW_typedefs.h"
#include "configuration_class_hndlr.h"

#include "CC_Configuration.h"
#include "zaf_transport_tx.h"

static RECEIVE_OPTIONS_TYPE_EX this_pRxOpt;

void set_user_code_rx_opt(RECEIVE_OPTIONS_TYPE_EX *pRxOpt)
{
  memcpy(&this_pRxOpt, pRxOpt, sizeof(RECEIVE_OPTIONS_TYPE_EX));
}

static bool user_code_class_set_user_number(uint8_t *command_data)
{
  bool status = false;
  ZW_APPLICATION_TX_BUFFER txBuf;
  zaf_tx_options_t tx_options;

  memset(&txBuf, 0, sizeof(ZW_APPLICATION_TX_BUFFER));

  txBuf.ZW_UsersNumberReportFrame.cmdClass        = COMMAND_CLASS_USER_CODE_V2;
  txBuf.ZW_UsersNumberReportFrame.cmd             = USERS_NUMBER_REPORT;
  txBuf.ZW_UsersNumberReportFrame.supportedUsers = (uint8_t)command_data[0];

  zaf_transport_rx_to_tx_options(&this_pRxOpt, &tx_options);

  zaf_transport_tx((uint8_t*) &txBuf, sizeof(txBuf.ZW_UsersNumberReportFrame), NULL, &tx_options);

  status = true;

  return status;
}

static bool user_code_class_set_user_code(uint8_t *command_data)
{
  bool status = false;
  ZW_APPLICATION_TX_BUFFER txBuf;
  zaf_tx_options_t tx_options;

  memset(&txBuf, 0, sizeof(ZW_APPLICATION_TX_BUFFER));

  txBuf.ZW_UserCodeReport4byteFrame.cmdClass        = COMMAND_CLASS_USER_CODE_V2;
  txBuf.ZW_UserCodeReport10byteFrame.cmd            = USER_CODE_REPORT;
  txBuf.ZW_UserCodeReport10byteFrame.userIdentifier = (uint8_t)command_data[0];

  txBuf.ZW_UserCodeReport10byteFrame.userIdStatus   = (uint8_t)command_data[1];
  
  
  memcpy(&txBuf.ZW_UserCodeReport10byteFrame.userCode1,
                                  command_data + 3,
                                  command_data[2]);

  zaf_transport_rx_to_tx_options(&this_pRxOpt, &tx_options);

  zaf_transport_tx((uint8_t*) &txBuf, sizeof(txBuf.ZW_UserCodeReport10byteFrame), NULL, &tx_options);

  status = true;

  return status;
}

static void class_user_code_revert_bytes(uart_command_data_t *current_data_from_z_to_s)
{
  uint8_t temp_data[IPC_USER_CODE_CLASS_DATA_LEN_MAX] = {0};
  uint8_t counter = 0;

  for (size_t i = current_data_from_z_to_s->command_data_len; i > 0; i--)
  {
    temp_data[counter++] = current_data_from_z_to_s->command_data[i-1];
  }
  
  memcpy(current_data_from_z_to_s->command_data, temp_data, current_data_from_z_to_s->command_data_len);

}


bool class_user_code_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;
  
  switch (data_from_z_wave.command)
  {
  case IPC_USER_CODE_CLASS_COMMAND_GET:
    #ifdef DEBUGPRINT
    DebugPrintf("User Code GET \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_USER_CODE_GET;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

    #ifdef DEBUGPRINT
    DebugPrintf("data user code GET len: %d\n", current_data_from_z_to_s->command_data_len);
    #endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
    status = true;
    break;

  case IPC_USER_CODE_CLASS_COMMAND_SET:
    #ifdef DEBUGPRINT
    DebugPrintf("User Code SET \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_USER_CODE_SET;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

    #ifdef DEBUGPRINT
    DebugPrintf("data user code SET len: %d\n", current_data_from_z_to_s->command_data_len);
    #endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
    //class_user_code_revert_bytes(current_data_from_z_to_s);
    status = true;
    break;

  case IPC_USER_NUMBER_COMMAND_GET:
    #ifdef DEBUGPRINT
    DebugPrintf("User Number Get \n");
    #endif
    current_data_from_z_to_s->command = UART_CMD_FROM_Z_TO_S_USER_NUMBER_GET;
    current_data_from_z_to_s->packet_type = UART_REQUEST_PACKET;
    current_data_from_z_to_s->err_code = UART_FRAME_NO_ERROR;
    current_data_from_z_to_s->command_data_len = data_from_z_wave.command_data_len;

    #ifdef DEBUGPRINT
    DebugPrintf("data user number GET len: %d\n", current_data_from_z_to_s->command_data_len);
    #endif
    memcpy(current_data_from_z_to_s->command_data, data_from_z_wave.command_data, current_data_from_z_to_s->command_data_len);
    status = true;
    break;

  default:
    break;
  }

  return status;
}

bool class_ipc_to_user_code_parser(uart_command_data_t *data_from_s_to_z)
{
  bool status = false;
    
  switch (data_from_s_to_z->command)
  {
  case UART_CMD_FROM_S_TO_Z_USER_CODE_REPORT:
    if (0 < data_from_s_to_z->command_data_len)
    {
      user_code_class_set_user_code(data_from_s_to_z->command_data);
      status = true;
    }
    break;

  case UART_CMD_FROM_S_TO_Z_USER_NUMBER_REPORT:
    if (0 < data_from_s_to_z->command_data_len)
    {
      user_code_class_set_user_number(data_from_s_to_z->command_data);
      status = true;
    }
    break;
  
  default:
    break;
  }

  #ifdef DEBUGPRINT
  DebugPrintf("data User Code class set:");
  for (size_t i = 0; i < data_from_s_to_z->command_data_len; i++)
  {
    DebugPrintf(" %X,", data_from_s_to_z->command_data[i]);
  }
  DebugPrintf("\n");
  #endif
    
  return status;
}
