/**
 * @file
 * @brief Handler for Command Class User Code.
 * @copyright 2018 Silicon Laboratories Inc.
 */

/****************************************************************************/
/*                              INCLUDE FILES                               */
/****************************************************************************/
#include <ZW_TransportLayer.h>

#include <CC_UserCode.h>
#include <cc_user_code_config.h>
#include <cc_user_code_io.h>
#include <string.h>
#include "zaf_event_distributor_soc.h"

//#define DEBUGPRINT
#include "DebugPrint.h"
#include "ZW_typedefs.h"
#include <ZAF_TSE.h>
#include "zaf_transport_tx.h"
#include "uart_handler_common_types.h"
#include "ipc_user_code_class_adapter.h"
#include <stdio.h>

/****************************************************************************/
/*                      PRIVATE TYPES and DEFINITIONS                       */
/****************************************************************************/

typedef struct
{
  uint8_t userIdentifier;
  uint8_t userIdStatus;
  uint8_t userCode[USERCODE_MAX_LEN];
}
user_code_report_t;

/****************************************************************************/
/*                              PRIVATE DATA                                */
/****************************************************************************/

static s_CC_userCode_data_t userCodeData;
static uart_z_data_t conf_data ={0};

/****************************************************************************/
/*                              EXPORTED DATA                               */
/****************************************************************************/

/****************************************************************************/
/*                            PRIVATE FUNCTIONS                             */
/****************************************************************************/
static void CC_UserCode_report_stx(zaf_tx_options_t *tx_options, void* pData);


static received_frame_status_t
CC_UserCode_handler(
  RECEIVE_OPTIONS_TYPE_EX *rxOpt,
  ZW_APPLICATION_TX_BUFFER *pCmd,
  uint8_t cmdLength,
  ZW_APPLICATION_TX_BUFFER *pFrameOut,
  uint8_t * pFrameOutLength)
{
  UNUSED(pFrameOutLength);
  UNUSED(pFrameOut);

  switch (pCmd->ZW_Common.cmd)
  {
    case USER_CODE_GET:
      if(true == Check_not_legal_response_job(rxOpt))
      {
        /*Get/Report do not support endpoint bit-addressing */
        return RECEIVED_FRAME_STATUS_FAIL;
      }

      size_t len = 0;
      uint8_t maxNumberOfUsers = CC_UserCode_UsersNumberReport_handler(rxOpt->destNode.endpoint);

      pFrameOut->ZW_UserCodeReport1byteFrame.cmdClass = COMMAND_CLASS_USER_CODE;
      pFrameOut->ZW_UserCodeReport1byteFrame.cmd = USER_CODE_REPORT;
      pFrameOut->ZW_UserCodeReport1byteFrame.userIdentifier = pCmd->ZW_UserCodeGetFrame.userIdentifier;

      if(pCmd->ZW_UserCodeGetFrame.userIdentifier > maxNumberOfUsers)
      {
        pFrameOut->ZW_UserCodeReport1byteFrame.userIdStatus = USER_ID_NO_STATUS;
      }
      else
      {
        set_user_code_rx_opt(rxOpt);
        memset(&conf_data, 0, sizeof(uart_z_data_t));
        conf_data.z_wave_module = Z_WAWE_USER_CODE_MODULE;
        conf_data.command = IPC_USER_CODE_CLASS_COMMAND_GET;
        conf_data.command_data_len = IPC_USER_CODE_GET_COMMAND_LEN;
        #ifdef DEBUGPRINT
        DebugPrintf("USER_CODE_GET is triggered \n");
        #endif
        conf_data.command_data[IPC_USER_CODE_ID_POS] = pCmd->ZW_UserCodeGetFrame.userIdentifier;
        uart_set_data_to_queue_from_z_to_s(conf_data);
      }
      
      return RECEIVED_FRAME_STATUS_SUCCESS;

    case USER_CODE_SET:
      {
        bool status = true;
        uint16_t i;
        uint8_t user_code_length = cmdLength - 4;

        switch (pCmd->ZW_UserCodeSet1byteFrame.userIdStatus)
        {
          case USER_ID_AVAILABLE:
            // for (i = 0; i < user_code_length; i++)
            // {
            //   *(&pCmd->ZW_UserCodeSet1byteFrame.userCode1 + i) = 0x00;
            // }
            //user_code_length = 4;
            break;

          case USER_ID_OCCUPIED:
          case USER_ID_DISABLE:
          case USER_ID_GRANT_ACESS_ASCII_WALLET:
          case USER_ID_GRANT_ACESS_GOOGLE_WALLET:
          case USER_ID_GRANT_ACESS_SAMSUNG_WALLET:
          case USER_ID_GRANT_ACESS_BLE:
          case USER_ID__ONE_TIME_PIN:
          case USER_ID_EXPIRING_PIN:
          case USER_ID_RFID:

            if (!((pCmd->ZW_UserCodeSet1byteFrame.userIdentifier <= CC_UserCode_UsersNumberReport_handler(rxOpt->destNode.endpoint)) &&
            ((USERCODE_MIN_LEN <= user_code_length) && (USERCODE_MAX_LEN >= user_code_length)))
            )
            {
              return RECEIVED_FRAME_STATUS_FAIL;
              status = false;
            }
            // Validate user code are digits
            // for(i = 0; i < user_code_length; i++)
            // {
            //   // if( ((0x30 > (uint8_t)*(&pCmd->ZW_UserCodeSet1byteFrame.userCode1 + i)) || (0x39 < (uint8_t)*(&pCmd->ZW_UserCodeSet1byteFrame.userCode1 + i))))
            //   // {
            //   //   status = false;
            //   //   break;
            //   // }
            //   if (0 == isxdigit((uint8_t)*(&pCmd->ZW_UserCodeSet1byteFrame.userCode1 + i)))
            //   {
            //     status = false;
            //     break;
            //   }
            // }
            break;

          default:
            return RECEIVED_FRAME_STATUS_FAIL;
            status = false;
            break;
        }

        if (true == status)
        {
          memset(&conf_data, 0, sizeof(uart_z_data_t));
          conf_data.z_wave_module = Z_WAWE_USER_CODE_MODULE;
          conf_data.command = IPC_USER_CODE_CLASS_COMMAND_SET;
          conf_data.command_data_len = user_code_length + IPC_USER_CODE_GET_HEADER_LEN;
          conf_data.command_data[IPC_USER_CODE_ID_POS] = pCmd->ZW_UserCodeSet1byteFrame.userIdentifier;
          conf_data.command_data[IPC_USER_CODE_STATUS_POS] = pCmd->ZW_UserCodeSet1byteFrame.userIdStatus;
          conf_data.command_data[IPC_USER_CODE_SIZE_POS] = user_code_length;
          
          for (size_t i = 0; i < user_code_length; i++)
          {
            conf_data.command_data[IPC_USER_CODE_DATA_POS + i] = (uint8_t)*(&pCmd->ZW_UserCodeSet1byteFrame.userCode1 + i);
          }
          
          #ifdef DEBUGPRINT
          DebugPrintf("USER_CODE_SET is triggered \n");
          #endif
          uart_set_data_to_queue_from_z_to_s(conf_data);

          return RECEIVED_FRAME_STATUS_SUCCESS;
        }      
      }
      break;

    case USERS_NUMBER_GET:
     if(false == Check_not_legal_response_job(rxOpt))
     {
        set_user_code_rx_opt(rxOpt);
        memset(&conf_data, 0, sizeof(uart_z_data_t));
        conf_data.z_wave_module = Z_WAWE_USER_CODE_MODULE;
        conf_data.command = IPC_USER_NUMBER_COMMAND_GET;
        conf_data.command_data_len = IPC_USER_NUMBER_GET_COMMAND_LEN;
        conf_data.command_data[IPC_USER_NUMBER_COMMAND_GET_POS] = IPC_USER_NUMBER_COMMAND_GET_VAL;
          
        #ifdef DEBUGPRINT  
        DebugPrintf("USER_NUMBER_GET is triggered \n");
        #endif
        uart_set_data_to_queue_from_z_to_s(conf_data);

      return RECEIVED_FRAME_STATUS_SUCCESS;
     }
     return RECEIVED_FRAME_STATUS_FAIL;
      break;
  }
  return RECEIVED_FRAME_STATUS_NO_SUPPORT;
}

JOB_STATUS CC_UserCode_SupportReport(
  AGI_PROFILE* pProfile,
  uint8_t sourceEndpoint,
  uint8_t userIdentifier,
  uint8_t userIdStatus,
  uint8_t* pUserCode,
  uint8_t userCodeLen,
  VOID_CALLBACKFUNC(pCallback)(TRANSMISSION_RESULT * pTransmissionResult))
{
  CMD_CLASS_GRP cmdGrp = {COMMAND_CLASS_USER_CODE, USER_CODE_REPORT};
  user_code_report_t user_code_report;

  if ((0 == userIdentifier) || IS_NULL(pUserCode) ||
      (userCodeLen > USERCODE_MAX_LEN) || (userCodeLen < USERCODE_MIN_LEN) ||
      (2 < userIdStatus))
  {
    return JOB_STATUS_BUSY;
  }

  user_code_report.userIdentifier = userIdentifier;
  user_code_report.userIdStatus = userIdStatus;
  memcpy(user_code_report.userCode, pUserCode, userCodeLen);

  return cc_engine_multicast_request(
      pProfile,
      sourceEndpoint,
      &cmdGrp,
      (uint8_t*)&user_code_report,
      sizeof(user_code_report_t) + userCodeLen - USERCODE_MAX_LEN,
      false,
      pCallback);
}

static void 
CC_UserCode_report_stx(zaf_tx_options_t *tx_options, void* pData)
{
  DPRINTF("* %s() *\n"
      "\ttxOpt.src = %d\n"
      "\ttxOpt.options %#02x\n",
      __func__, tx_options->source_endpoint, tx_options->tx_options);

  /* Prepare payload for report */
  size_t len;
  ZW_APPLICATION_TX_BUFFER txBuf;
  memset((uint8_t*)&txBuf, 0, sizeof(ZW_APPLICATION_TX_BUFFER) );
  s_CC_userCode_data_t *pUserCodeData = (s_CC_userCode_data_t*)pData;

  txBuf.ZW_UserCodeReport1byteFrame.cmdClass = COMMAND_CLASS_USER_CODE;
  txBuf.ZW_UserCodeReport1byteFrame.cmd = USER_CODE_REPORT;
  txBuf.ZW_UserCodeReport1byteFrame.userIdentifier = pUserCodeData->userIdentifier;

  if(false == CC_UserCode_getId_handler(
      pUserCodeData->userIdentifier,
      (user_id_status_t*)&(txBuf.ZW_UserCodeReport1byteFrame.userIdStatus),
      pUserCodeData->rxOptions.destNode.endpoint))
  {
    DPRINTF("%s(): CC_UserCode_getId_handler() failed. \n", __func__);
    return;

  }

  if(false == CC_UserCode_Report_handler(
      pUserCodeData->userIdentifier,
      &(txBuf.ZW_UserCodeReport1byteFrame.userCode1),
      &len,
      pUserCodeData->rxOptions.destNode.endpoint))
  {
    /*Job failed */
    DPRINTF("%s(): CC_UserCode_Report_handler() failed. \n", __func__);
    return;
  }

  (void) zaf_transport_tx((uint8_t *)&txBuf, 
                          sizeof(ZW_USER_CODE_REPORT_1BYTE_FRAME) + len - 1, 
                          ZAF_TSE_TXCallback, tx_options);
}

e_cmd_handler_return_code_t
CC_UserCode_Set_handler(
  uint8_t identifier,
  USER_ID_STATUS id,
  uint8_t* pUserCode,
  uint8_t len,
  uint8_t endpoint)
{
  UNUSED(endpoint);
  uint8_t i;
  bool status;
  SUserCode userCodeData;

  // Make sure identifier is valid
  if (identifier > CC_USER_CODE_MAX_IDS) {
    return E_CMD_HANDLER_RETURN_CODE_HANDLED;
  }

  memset(&userCodeData, 0, sizeof(userCodeData));
  // it is possible to remove all user codes at once when identifier == 0
  if (identifier == 0) {
    if (id == USER_ID_AVAILABLE) {
      userCodeData.user_id_status = id;
      memset(userCodeData.userCode, 0xFF, len);
      userCodeData.userCodeLen = len;

      for (i = 0; i < CC_USER_CODE_MAX_IDS; i++) {
        status = CC_UserCode_Write(i + 1, &userCodeData);
        ASSERT(status);
      }
    }
  } else {
    userCodeData.user_id_status = id;
    memcpy(userCodeData.userCode, pUserCode, len);
    userCodeData.userCodeLen = len;

    status = CC_UserCode_Write(identifier, &userCodeData);
    ASSERT(status);
  }

  for (i = 0; i < len; i++) {
    DPRINTF("%d", *(pUserCode + i));
  }
  DPRINT("\r\n");
  return E_CMD_HANDLER_RETURN_CODE_HANDLED;
}

bool
CC_UserCode_getId_handler(
  uint8_t identifier,
  USER_ID_STATUS* pId,
  uint8_t endpoint)
{
  UNUSED(endpoint);
  bool status;
  SUserCode userCodeData;

  status = CC_UserCode_Read(identifier, &userCodeData);
  ASSERT(status);

  *pId = userCodeData.user_id_status;
  return true;
}

bool
CC_UserCode_Report_handler(
  uint8_t identifier,
  uint8_t* pUserCode,
  size_t * pLen,
  uint8_t endpoint)
{
  UNUSED(endpoint);
  bool status;
  SUserCode userCodeData;

  status = CC_UserCode_Read(identifier, &userCodeData);
  ASSERT(status);

  *pLen = userCodeData.userCodeLen;
  if (USERCODE_MAX_LEN >= *pLen) {
    memcpy(pUserCode, userCodeData.userCode, *pLen);

    DPRINT("hCmdUC_Report = ");
    for (size_t i = 0; i < *pLen; i++) {
      DPRINTF("%d", *(pUserCode + i));
    }
    DPRINT("\r\n");
    return true;
  }
  return false;
}

void
CC_UserCode_reset_data(void)
{
  uint8_t i;
  uint8_t defaultUserCode[] = CC_USER_CODE_DEFAULT;
  bool status;

  SUserCode userCodeDefaultData;
  userCodeDefaultData.user_id_status = USER_ID_OCCUPIED;
  userCodeDefaultData.userCodeLen = sizeof(defaultUserCode);
  memcpy(userCodeDefaultData.userCode, defaultUserCode, userCodeDefaultData.userCodeLen);

  //status = CC_UserCode_Write(1, &userCodeDefaultData);
  status = true;
  ASSERT(status);

  if (CC_USER_CODE_MAX_IDS > 1) {
  for (i = 1; i < CC_USER_CODE_MAX_IDS; i++) {
  userCodeDefaultData.user_id_status = USER_ID_AVAILABLE;
  userCodeDefaultData.userCodeLen = sizeof(defaultUserCode);
  memset(userCodeDefaultData.userCode, 0xFF, userCodeDefaultData.userCodeLen);
  //status = CC_UserCode_Write(i + 1, &userCodeDefaultData);
  status = true;
  ASSERT(status);
  }
  }
}

uint8_t
CC_UserCode_UsersNumberReport_handler(uint8_t endpoint)
{
  UNUSED(endpoint);

  return CC_USER_CODE_MAX_IDS;
}

static bool
CC_UserCode_Validate(uint8_t identifier, const uint8_t *pCode, uint8_t len)
{
  UNUSED(identifier);
  UNUSED(pCode);
  UNUSED(len);
  // bool status;
  // SUserCode userCodeData;

  // status = CC_UserCode_Read(identifier, &userCodeData);
  // ASSERT(status);

  // if ((len == userCodeData.userCodeLen)
  //     && ((USER_ID_OCCUPIED == userCodeData.user_id_status))) {
  //   if (0 == memcmp(pCode, userCodeData.userCode, len)) {
  //     return true;
  //   }
  // }
  // return false;
  return true;
}

ZW_WEAK void
CC_UserCode_Migrate()
{
}

ZW_WEAK bool
CC_UserCode_Write(uint8_t identifier, SUserCode *userCodeData)
{
  UNUSED(identifier);
  UNUSED(userCodeData);

  return true;
}

ZW_WEAK bool
CC_UserCode_Read(uint8_t identifier, SUserCode *userCodeData)
{
  UNUSED(identifier);
  UNUSED(userCodeData);

  return true;
}

static uint8_t lifeline_reporting(ccc_pair_t * p_ccc_pair)
{
  p_ccc_pair->cmdClass = COMMAND_CLASS_USER_CODE;
  p_ccc_pair->cmd      = USER_CODE_REPORT;
  return 1;
}

static void
init(void)
{
  CC_UserCode_Migrate();
}

static void
reset(void)
{
  CC_UserCode_reset_data();
}

REGISTER_CC_V4(COMMAND_CLASS_USER_CODE, USER_CODE_VERSION, CC_UserCode_handler, NULL, NULL, lifeline_reporting, 0, 0, reset);

static void
user_code_event_handler(const uint8_t event, const void *data)
{
  cc_user_code_event_validate_data_t* validate_data;

  switch (event) {
    case CC_USER_CODE_EVENT_VALIDATE:
      validate_data = (cc_user_code_event_validate_data_t*) data;
      if (CC_UserCode_Validate(validate_data->id, validate_data->data, validate_data->length)) {
        zaf_event_distributor_enqueue_cc_event(COMMAND_CLASS_USER_CODE, CC_USER_CODE_EVENT_VALIDATE_VALID, NULL);
      } else {
        zaf_event_distributor_enqueue_cc_event(COMMAND_CLASS_USER_CODE, CC_USER_CODE_EVENT_VALIDATE_INVALID, NULL);
      }
      break;
  }
}

ZAF_EVENT_DISTRIBUTOR_REGISTER_CC_EVENT_HANDLER(COMMAND_CLASS_USER_CODE, user_code_event_handler);
