/***************************************************************************/ /**
                                                                               * @file CC_Configuration.c
                                                                               * @brief CC_Configuration.c
                                                                               * @copyright 2020 Silicon Laboratories Inc.
                                                                               *******************************************************************************
                                                                               * # License
                                                                               * <b>Copyright 2020 Silicon Laboratories Inc. www.silabs.com</b>
                                                                               *******************************************************************************
                                                                               *
                                                                               * The licensor of this software is Silicon Laboratories Inc. Your use of this
                                                                               * software is governed by the terms of Silicon Labs Master Software License
                                                                               * Agreement (MSLA) available at
                                                                               * www.silabs.com/about-us/legal/master-software-license-agreement. This
                                                                               * software is distributed to you in Source Code format and is governed by the
                                                                               * sections of the MSLA applicable to Source Code.
                                                                               *
                                                                               ******************************************************************************/
// -----------------------------------------------------------------------------
//                   Includes
// -----------------------------------------------------------------------------
#include <string.h>
#include <stddef.h>
#include <stdbool.h>
#include <CC_Configuration.h>
#include <ZW_TransportEndpoint.h>
#include <ZAF_Common_interface.h>
#include <stddef.h>
#include <cc_configuration_config_api.h>
#include <cc_configuration_io.h>
#include "zaf_transport_tx.h"
#include "uart_handler_common_types.h"
#include "ipc_configuration_class_adapter.h"
#include "configuration_class_hndlr.h"

// #define DEBUGPRINT
#include "DebugPrint.h"
#include "uart_handler.h"

// -----------------------------------------------------------------------------
//                Macros and Typedefs
// -----------------------------------------------------------------------------
#define SLI_CC_CONFIGURATION_MAX_STR_LENGTH (256)
#define DEFAULT_FLAG (0x80)
#define HANDSHAKE_FLAG (0x40)
// -----------------------------------------------------------------------------
//              Static Function Declarations
// -----------------------------------------------------------------------------

/**
 * Handler for Configuration CC set command
 * @param[in] pRxOpt Receive options.
 * @param[in] pCmd Payload including command class.
 * @param[in] cmdLength Length of the received command.
 * @return Result of command parsing.
 */
static received_frame_status_t
cc_configuration_command_set(RECEIVE_OPTIONS_TYPE_EX const *pRxOpt,
                             ZW_APPLICATION_TX_BUFFER const *pCmd,
                             const uint8_t cmdLength);

/**
 * Handler for Configuration CC get command
 * @param[in] pRxOpt Receive options.
 * @param[in] pCmd Payload including command class.
 * @param[in] cmdLength Length of the received command.
 * @return Result of command parsing.
 */
static received_frame_status_t
cc_configuration_command_get(RECEIVE_OPTIONS_TYPE_EX *pRxOpt,
                             ZW_APPLICATION_TX_BUFFER const *pCmd,
                             const uint8_t cmdLength);

/**
 * Resets a configuration value back to default value
 * @param[in] parameter_number configuration's number to reset
 * @return Result of the reset true in case of success, else false
 */
static bool
cc_configuration_reset_to_default_value(uint16_t parameter_number);

/**
 * Sets a configuration's value to a new one
 * @param[in] parameter_number configuration's number to change
 * @param[in] new_value pointer to a new configuration value
 * @param[in] size size of the new configuration value
 * @return Result of the setting, NOT_SUPPORTED, FAIL, or OK
 */
static cc_config_configuration_set_return_value
cc_configuration_set(uint16_t parameter_number,
                     cc_config_parameter_value_t *new_value,
                     cc_config_parameter_size_t size);

/**
 * Checks if a parameter is between the min and max values, it not it minimize or maximize.
 * This function is for signed integers
 * @param[in] parameter_buffer configuration's parameter which has the limits
 * @param[out] pNewValue the new value to be limited
 * @return Result of the limiting true in case of success, else false
 */
static bool
cc_configuration_limit_value_signed_int(cc_config_parameter_buffer_t const *parameter_buffer,
                                        cc_config_parameter_value_t *pNewValue);

/**
 * Checks if a parameter is between the min and max values, it not it minimize or maximize.
 * This function is for signed integers
 * @param[in] parameter_buffer configuration's parameter which has the limits
 * @param[out] pNewValue the new value to be limited
 * @return Result of the limiting true in case of success, else false
 */
static bool
cc_configuration_limit_value_signed_int_8bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                             cc_config_parameter_value_t *pNewValue);

/**
 * Checks if a parameter is between the min and max values, it not it minimize or maximize.
 * This function is for signed integers
 * @param[in] parameter_buffer configuration's parameter which has the limits
 * @param[out] pNewValue the new value to be limited
 * @return Result of the limiting true in case of success, else false
 */
static bool
cc_configuration_limit_value_signed_int_16bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                              cc_config_parameter_value_t *pNewValue);

/**
 * Checks if a parameter is between the min and max values, it not it minimize or maximize.
 * This function is for signed integers
 * @param[in] parameter_buffer configuration's parameter which has the limits
 * @param[out] pNewValue the new value to be limited
 * @return Result of the limiting true in case of success, else false
 */
static bool
cc_configuration_limit_value_signed_int_32bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                              cc_config_parameter_value_t *pNewValue);

/**
 * Checks if a parameter is between the min and max values, it not it minimize or maximize.
 * This function is for unsigned integers
 * @param[in] parameter_buffer configuration's parameter which has the limits
 * @param[out] pNewValue the new value to be limited
 * @return Result of the limiting true in case of success, else false
 */
static bool
cc_configuration_limit_value_unsigned_int(cc_config_parameter_buffer_t const *parameter_buffer,
                                          cc_config_parameter_value_t *pNewValue);

/**
 * Checks if a parameter is between the min and max values, it not it minimize or maximize.
 * This function is for unsigned integers
 * @param[in] parameter_buffer configuration's parameter which has the limits
 * @param[out] pNewValue the new value to be limited
 * @return Result of the limiting true in case of success, else false
 */
static bool
cc_configuration_limit_value_unsigned_int_8bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                               cc_config_parameter_value_t *pNewValue);

/**
 * Checks if a parameter is between the min and max values, it not it minimize or maximize.
 * This function is for unsigned integers
 * @param[in] parameter_buffer configuration's parameter which has the limits
 * @param[out] pNewValue the new value to be limited
 * @return Result of the limiting true in case of success, else false
 */
static bool
cc_configuration_limit_value_unsigned_int_16bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                                cc_config_parameter_value_t *pNewValue);

/**
 * Checks if a parameter is between the min and max values, it not it minimize or maximize.
 * This function is for unsigned integers
 * @param[in] parameter_buffer configuration's parameter which has the limits
 * @param[out] pNewValue the new value to be limited
 * @return Result of the limiting true in case of success, else false
 */
static bool
cc_configuration_limit_value_unsigned_int_32bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                                cc_config_parameter_value_t *pNewValue);

/**
 * Check, whether the size parameter is valid or not
 * @param[in] size_value the size value that needs to be checked
 * @return true if valid, false anyways
 */
static bool
cc_configuration_is_valid_size(cc_config_parameter_size_t size_value);
// -----------------------------------------------------------------------------
//                Global Variables
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
//                Static Variables
// -----------------------------------------------------------------------------
/**< cc_configuration_t pointer to the meta data of the parameters */
static cc_configuration_t const *configuration_pool;
// -----------------------------------------------------------------------------
//              Public Function Definitions
// -----------------------------------------------------------------------------
static void
init_and_reset()
{
  configuration_pool = cc_configuration_get_configuration();
}

static received_frame_status_t CC_Configuration_handler(RECEIVE_OPTIONS_TYPE_EX *pRxOpt,
                                                        ZW_APPLICATION_TX_BUFFER *pCmd,
                                                        uint8_t cmdLength,
                                                        ZW_APPLICATION_TX_BUFFER *pFrameOut,
                                                        uint8_t *pLengthOut)
{
  received_frame_status_t frame_status = RECEIVED_FRAME_STATUS_NO_SUPPORT;
  UNUSED(pFrameOut);
  UNUSED(pLengthOut);

  switch (pCmd->ZW_Common.cmd)
  {
  case CONFIGURATION_GET_V4:
    frame_status = cc_configuration_command_get(pRxOpt, pCmd, cmdLength);
    break;
  case CONFIGURATION_SET_V4:
    frame_status = cc_configuration_command_set(pRxOpt, pCmd, cmdLength);
    break;
  default:
    break;
  }
  return frame_status;
}

// -----------------------------------------------------------------------------
//              Static Function Definitions
// -----------------------------------------------------------------------------
static bool
cc_configuration_limit_value_signed_int_8bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                             cc_config_parameter_value_t *pNewValue)
{
  bool return_value = true;

  if (parameter_buffer->metadata->attributes.min_value.as_int8 > pNewValue->as_int8)
  {
    pNewValue->as_int8 = parameter_buffer->metadata->attributes.min_value.as_int8;
    return_value = false;
  }
  else if (parameter_buffer->metadata->attributes.max_value.as_int8 < pNewValue->as_int8)
  {
    pNewValue->as_int8 = parameter_buffer->metadata->attributes.max_value.as_int8;
    return_value = false;
  }

  return return_value;
}

static bool
cc_configuration_limit_value_signed_int_16bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                              cc_config_parameter_value_t *pNewValue)
{
  bool return_value = true;

  if (parameter_buffer->metadata->attributes.min_value.as_int16 > pNewValue->as_int16)
  {
    pNewValue->as_int16 = parameter_buffer->metadata->attributes.min_value.as_int16;
    return_value = false;
  }
  else if (parameter_buffer->metadata->attributes.max_value.as_int16 < pNewValue->as_int16)
  {
    pNewValue->as_int16 = parameter_buffer->metadata->attributes.max_value.as_int16;
    return_value = false;
  }

  return return_value;
}

static bool
cc_configuration_limit_value_signed_int_32bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                              cc_config_parameter_value_t *pNewValue)
{
  bool return_value = true;

  if (parameter_buffer->metadata->attributes.min_value.as_int32 > pNewValue->as_int32)
  {
    pNewValue->as_int32 = parameter_buffer->metadata->attributes.min_value.as_int32;
    return_value = false;
  }
  else if (parameter_buffer->metadata->attributes.max_value.as_int32 < pNewValue->as_int32)
  {
    pNewValue->as_int32 = parameter_buffer->metadata->attributes.max_value.as_int32;
    return_value = false;
  }

  return return_value;
}

static bool
cc_configuration_limit_value_signed_int(cc_config_parameter_buffer_t const *parameter_buffer,
                                        cc_config_parameter_value_t *pNewValue)
{
  bool return_value = true;

  switch (parameter_buffer->metadata->attributes.size)
  {
  case CC_CONFIG_PARAMETER_SIZE_8_BIT:
    return_value = cc_configuration_limit_value_signed_int_8bit(parameter_buffer, pNewValue);
    break;
  case CC_CONFIG_PARAMETER_SIZE_16_BIT:
    return_value = cc_configuration_limit_value_signed_int_16bit(parameter_buffer, pNewValue);
    break;
  case CC_CONFIG_PARAMETER_SIZE_32_BIT:
    return_value = cc_configuration_limit_value_signed_int_32bit(parameter_buffer, pNewValue);
    break;
  default:
    break;
  }

  return return_value;
}

static bool
cc_configuration_limit_value_unsigned_int_8bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                               cc_config_parameter_value_t *pNewValue)
{
  bool return_value = true;

  if (parameter_buffer->metadata->attributes.min_value.as_uint8 > pNewValue->as_uint8)
  {
    pNewValue->as_uint8 = parameter_buffer->metadata->attributes.min_value.as_uint8;
    return_value = false;
  }
  else if (parameter_buffer->metadata->attributes.max_value.as_uint8 < pNewValue->as_uint8)
  {
    pNewValue->as_uint8 = parameter_buffer->metadata->attributes.max_value.as_uint8;
    return_value = false;
  }

  return return_value;
}

static bool
cc_configuration_limit_value_unsigned_int_16bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                                cc_config_parameter_value_t *pNewValue)
{
  bool return_value = true;

  if (parameter_buffer->metadata->attributes.min_value.as_uint16 > pNewValue->as_uint16)
  {
    pNewValue->as_uint16 = parameter_buffer->metadata->attributes.min_value.as_uint16;
    return_value = false;
  }
  else if (parameter_buffer->metadata->attributes.max_value.as_uint16 < pNewValue->as_uint16)
  {
    pNewValue->as_uint16 = parameter_buffer->metadata->attributes.max_value.as_uint16;
    return_value = false;
  }

  return return_value;
}

static bool
cc_configuration_limit_value_unsigned_int_32bit(cc_config_parameter_buffer_t const *parameter_buffer,
                                                cc_config_parameter_value_t *pNewValue)
{
  bool return_value = true;

  if (parameter_buffer->metadata->attributes.min_value.as_uint32 > pNewValue->as_uint32)
  {
    pNewValue->as_uint32 = parameter_buffer->metadata->attributes.min_value.as_uint32;
    return_value = false;
  }
  else if (parameter_buffer->metadata->attributes.max_value.as_uint32 < pNewValue->as_uint32)
  {
    pNewValue->as_uint32 = parameter_buffer->metadata->attributes.max_value.as_uint32;
    return_value = false;
  }

  return return_value;
}

static bool
cc_configuration_limit_value_unsigned_int(cc_config_parameter_buffer_t const *parameter_buffer,
                                          cc_config_parameter_value_t *pNewValue)
{
  bool return_value = true;

  switch (parameter_buffer->metadata->attributes.size)
  {
  case CC_CONFIG_PARAMETER_SIZE_8_BIT:
    return_value = cc_configuration_limit_value_unsigned_int_8bit(parameter_buffer, pNewValue);
    break;
  case CC_CONFIG_PARAMETER_SIZE_16_BIT:
    return_value = cc_configuration_limit_value_unsigned_int_16bit(parameter_buffer, pNewValue);
    break;
  case CC_CONFIG_PARAMETER_SIZE_32_BIT:
    return_value = cc_configuration_limit_value_unsigned_int_32bit(parameter_buffer, pNewValue);
    break;
  default:
    break;
  }

  return return_value;
}

bool cc_configuration_limit_value(cc_config_parameter_buffer_t const *parameter_buffer,
                                  cc_config_parameter_value_t *pNewValue)
{
  bool return_value = true;

  switch (parameter_buffer->metadata->attributes.format)
  {
  case CC_CONFIG_PARAMETER_FORMAT_SIGNED_INTEGER:
    return_value = cc_configuration_limit_value_signed_int(parameter_buffer, pNewValue);
    break;
  case CC_CONFIG_PARAMETER_FORMAT_UNSIGNED_INTEGER:
    return_value = cc_configuration_limit_value_unsigned_int(parameter_buffer, pNewValue);
    break;
  default:
    break;
  }

  return return_value;
}

static received_frame_status_t
cc_configuration_command_set(RECEIVE_OPTIONS_TYPE_EX const *rxOpt,
                             ZW_APPLICATION_TX_BUFFER const *pCmd,
                             const uint8_t cmdLength)
{
  UNUSED(rxOpt);
  UNUSED(cmdLength);

  received_frame_status_t frame_status = RECEIVED_FRAME_STATUS_SUCCESS;
  ZW_CONFIGURATION_SET_4BYTE_V4_FRAME const *pCfgSetFrame = &pCmd->ZW_ConfigurationSet4byteV4Frame;
  cc_config_parameter_size_t size = pCfgSetFrame->level & 0x07;

  if ((false == cc_configuration_is_valid_size(size)))
  {
    return RECEIVED_FRAME_STATUS_FAIL;
  }

  bool is_default = ((pCfgSetFrame->level & 0x80) == 0x80) ? true : false;
  cc_config_parameter_value_t new_value;

  if (is_default == false)
  {
    memset(&new_value, 0, sizeof(cc_config_parameter_value_t));
    const cc_config_parameter_value_t *pConfigValue = (cc_config_parameter_value_t *)&pCmd->ZW_ConfigurationSet4byteV4Frame.configurationValue1;
    uint8_t size_of_configuration_values = (uint8_t)size;

    for (uint8_t index = 0; index < size_of_configuration_values; index++)
    {
      new_value.as_uint8_array[size_of_configuration_values - index - 1] = pConfigValue->as_uint8_array[index];
    }

    cc_config_configuration_set_return_value return_value = cc_configuration_set(pCfgSetFrame->parameterNumber, &new_value, size);
    if ((CC_CONFIG_RETURN_CODE_IO_FAIL == return_value) || (CC_CONFIG_RETURN_CODE_NOT_SUPPORTED == return_value))
    {
      frame_status = RECEIVED_FRAME_STATUS_FAIL;
    }
  }
  else
  {
    if (false == cc_configuration_reset_to_default_value(pCfgSetFrame->parameterNumber))
    {
      frame_status = RECEIVED_FRAME_STATUS_FAIL;
    }
  }

  return frame_status;
}

static received_frame_status_t
cc_configuration_command_get(RECEIVE_OPTIONS_TYPE_EX *pRxOpt,
                             ZW_APPLICATION_TX_BUFFER const *pCmd,
                             const uint8_t cmdLength)
{

  uart_z_data_t conf_data = {0};

  ZW_CONFIGURATION_GET_V4_FRAME const *pCfgGetFrame = &pCmd->ZW_ConfigurationGetV4Frame;
  uint16_t parameter_number = pCfgGetFrame->parameterNumber;

  if (true == Check_not_legal_response_job(pRxOpt))
  {
    return RECEIVED_FRAME_STATUS_FAIL;
  }

  // processing notification data for UART sending
  conf_data.z_wave_module = Z_WAWE_CONFIGURATION_MODULE;
  conf_data.command = IPC_CONFIGURATION_CLASS_COMMAND_GET;
  conf_data.command_data_len = (cmdLength - IPC_CONFIGURATION_CLASS_COMMAND_GET_DATA_HEADER_LEN);
  conf_data.command_data[IPC_CONFIGURATION_CLASS_COMMAND_GET_DATA_POS] = parameter_number;
#ifdef DEBUGPRINT
  DebugPrintf("CONFIGURATION_CLASS GET is triggered \n");
#endif
  uart_set_data_to_queue_from_z_to_s(conf_data);
  set_rx_opt(pRxOpt);

  return RECEIVED_FRAME_STATUS_SUCCESS;
}

static cc_config_configuration_set_return_value
cc_configuration_set(uint16_t parameter_number, cc_config_parameter_value_t *new_value, cc_config_parameter_size_t size)
{
  cc_config_configuration_set_return_value return_value = CC_CONFIG_RETURN_CODE_OK;
  bool io_transaction_result = false;
  bool is_value_in_range = false;
  bool has_to_break = false;
  cc_config_parameter_buffer_t parameter_buffer;
  uart_z_data_t conf_data = {0};

  for (uint16_t parameter_ix = 0; parameter_ix < configuration_pool->numberOfParameters; parameter_ix++)
  {
    if (configuration_pool->parameters[parameter_ix].attributes.flags.read_only == false &&
        configuration_pool->parameters[parameter_ix].number == parameter_number)
    {
      if (configuration_pool->parameters[parameter_ix].attributes.size != size)
      {
        return_value = CC_CONFIG_RETURN_CODE_NOT_SUPPORTED;
        has_to_break = true;
      }
      if (true == has_to_break)
      {
        break;
      }
      io_transaction_result = cc_configuration_io_read(configuration_pool->parameters[parameter_ix].file_id,
                                                       (uint8_t *)&parameter_buffer.data_buffer,
                                                       sizeof(cc_config_parameter_value_t));

      if (io_transaction_result == false)
      {
        return_value = CC_CONFIG_RETURN_CODE_IO_FAIL;
      }

      parameter_buffer.metadata = &configuration_pool->parameters[parameter_ix];
      is_value_in_range = cc_configuration_limit_value(&parameter_buffer, new_value);
      if (true == is_value_in_range)
      {
        memcpy((void *)(uint8_t *)&parameter_buffer.data_buffer.as_uint8_array,
               (const void *)new_value->as_uint8_array,
               sizeof(cc_config_parameter_value_t));

        io_transaction_result = cc_configuration_io_write(configuration_pool->parameters[parameter_ix].file_id,
                                                          (const uint8_t *)&parameter_buffer.data_buffer,
                                                          sizeof(cc_config_parameter_value_t));

        conf_data.z_wave_module = Z_WAWE_CONFIGURATION_MODULE;
        conf_data.command = IPC_CONFIGURATION_CLASS_COMMAND_SET;
        conf_data.command_data_len = (size + IPC_CONFIGURATION_CLASS_COMMAND_GET_DATA_HEADER_LEN);
#ifdef DEBUGPRINT
        DebugPrintf("CONFIGURATION_CLASS SET is triggered \n");
#endif
        memcpy(conf_data.command_data, (void *)(uint8_t *)&parameter_buffer.data_buffer.as_uint8_array, size);
        conf_data.command_data[size + IPC_CONFIGURATION_CLASS_COMMAND_SET_CMD_DATA_LEN_POS] = size;
        conf_data.command_data[size + IPC_CONFIGURATION_CLASS_COMMAND_SET_CMD_NUMBER_POS] = parameter_number;
        uart_set_data_to_queue_from_z_to_s(conf_data);
      }
      else
      {
        return_value = CC_CONFIG_RETURN_CODE_IO_FAIL;
      }
      if (io_transaction_result == false)
      {
        return_value = CC_CONFIG_RETURN_CODE_IO_FAIL;
      }
      has_to_break = true;
    }
  }

  return return_value;
}

bool cc_configuration_get(uint16_t parameter_number, cc_config_parameter_buffer_t *parameter_buffer)
{
  bool io_transaction_result = false;

  if (parameter_buffer != NULL)
  {
    for (uint16_t parameter_ix = 0; parameter_ix < configuration_pool->numberOfParameters; parameter_ix++)
    {
      if (configuration_pool->parameters[parameter_ix].number == parameter_number)
      {
        parameter_buffer->metadata = &configuration_pool->parameters[parameter_ix];
        io_transaction_result = cc_configuration_io_read(configuration_pool->parameters[parameter_ix].file_id,
                                                         (uint8_t *)&parameter_buffer->data_buffer,
                                                         sizeof(cc_config_parameter_value_t));
        break;
      }
    }
  }
  return io_transaction_result;
}

static bool
cc_configuration_reset_to_default_value(uint16_t parameter_number)
{
  bool io_transaction_result = false;

  for (uint16_t parameter_ix = 0; parameter_ix < configuration_pool->numberOfParameters; parameter_ix++)
  {
    if (configuration_pool->parameters[parameter_ix].number == parameter_number)
    {
      io_transaction_result = cc_configuration_io_write(configuration_pool->parameters[parameter_ix].file_id,
                                                        (const uint8_t *)&configuration_pool->parameters[parameter_ix].attributes.default_value,
                                                        sizeof(cc_config_parameter_value_t));

      break;
    }
  }

  return io_transaction_result;
}

static bool
cc_configuration_is_valid_size(cc_config_parameter_size_t size_value)
{
  // Reffering to SDS13781-15 document, table-32 (page 165)
  bool return_value = false;
  switch (size_value)
  {
  case CC_CONFIG_PARAMETER_SIZE_8_BIT:
    return_value = true;
    break;

  case CC_CONFIG_PARAMETER_SIZE_16_BIT:
    return_value = true;
    break;

  case CC_CONFIG_PARAMETER_SIZE_32_BIT:
    return_value = true;
    break;

  case CC_CONFIG_PARAMETER_SIZE_NOT_SPECIFIED:
    return_value = false;
    break;

  default:
    return_value = false;
    break;
  }
  return return_value;
}

REGISTER_CC_V4(COMMAND_CLASS_CONFIGURATION_V4, CONFIGURATION_VERSION_V4, CC_Configuration_handler, NULL, NULL, NULL, 0, init_and_reset, init_and_reset); // @suppress("Unused variable declaration in file scope")
