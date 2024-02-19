/*
 * configuration_class_hndlr.c
 *
 */


#include "configuration_class_hndlr.h"

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "Assert.h"
#include "MfgTokens.h"
#include "DebugPrint.h"
#include "DebugPrintConfig.h"
#include "AppTimer.h"
#include "SwTimer.h"
#include "events.h"
#include "app_hw.h"

#include "ZAF_Common_helper.h"
#include "ZAF_Common_interface.h"

#include "sl_iostream.h"
#include "sl_iostream_handles.h"
#include "sl_iostream_leuart_exp_config.h"
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "SwTimer.h"
#include "CC_Battery.h"


#include "zw_config_rf.h"
#include "Assert.h"
#include "ZW_system_startup_api.h"
#include "CC_DoorLock.h"
#include "zaf_config_security.h"
#include "ZAF_Common_helper.h"
#include "ZAF_Common_interface.h"
#include "ZAF_network_learn.h"
#include "events.h"
#include "ZAF_ApplicationEvents.h"
#include "zaf_event_distributor_soc.h"
#include "zpal_misc.h"
#include "zw_build_no.h"
#include "zaf_protocol_config.h"
#include "string.h"
#include "stdio.h"
#include "stdlib.h"
#include "ipc_configuration_class_adapter.h"
#include "CC_Configuration.h"
#include "zaf_transport_tx.h"

static RECEIVE_OPTIONS_TYPE_EX this_pRxOpt;

void set_rx_opt(RECEIVE_OPTIONS_TYPE_EX *pRxOpt)
{
  memcpy(&this_pRxOpt, pRxOpt, sizeof(RECEIVE_OPTIONS_TYPE_EX));
}

bool configuration_class_set_configuration(uint8_t *command_data)
{
  bool status = false;
  ZW_APPLICATION_TX_BUFFER txBuf;
  zaf_tx_options_t tx_options;

  memset(&txBuf, 0, sizeof(ZW_APPLICATION_TX_BUFFER));

  txBuf.ZW_ConfigurationReport4byteV4Frame.cmdClass        = COMMAND_CLASS_CONFIGURATION_V4;
  txBuf.ZW_ConfigurationReport4byteV4Frame.cmd             = CONFIGURATION_REPORT_V4;
  txBuf.ZW_ConfigurationReport4byteV4Frame.parameterNumber = (uint8_t)command_data[IPC_CONFIGURATION_CLASS_COMMAND_SET_CMD_NUMBER_POS_REPORT];

  txBuf.ZW_ConfigurationReport4byteV4Frame.level         = (uint8_t)command_data[IPC_CONFIGURATION_CLASS_COMMAND_SET_CMD_DATA_LEN_POS_REPORT];
  
  
  memcpy(&txBuf.ZW_ConfigurationReport4byteV4Frame.configurationValue1,
                                  command_data + IPC_CONFIGURATION_CLASS_COMMAND_GET_DATA_HEADER_LEN,
                                  command_data[IPC_CONFIGURATION_CLASS_COMMAND_SET_CMD_DATA_LEN_POS_REPORT]);

  zaf_transport_rx_to_tx_options(&this_pRxOpt, &tx_options);

  zaf_transport_tx((uint8_t*) &txBuf, sizeof(txBuf.ZW_ConfigurationReport4byteV4Frame), NULL, &tx_options);

  status = true;

  return status;
}
