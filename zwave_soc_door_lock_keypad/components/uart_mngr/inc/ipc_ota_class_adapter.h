/*
 * ipc_ota_class_adapter.h
 *
 */

#ifndef COMPONENTS_UART_MNGR_INC_IPC_OTA_CLASS_ADAPTER_H_
#define COMPONENTS_UART_MNGR_INC_IPC_OTA_CLASS_ADAPTER_H_

#include "uart_handler_common_types.h"
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define IPC_OTA_FW_VERSION_CMD_GET  0x09  
#define IPC_OTA_FW_VERSION_CMD_SET  0x0A 

#define IPC_OTA_FW_VERSION_CMD_GET_LEN    1

#define IPC_OTA_FW_VERSION_CMD_HEADER_LEN 2
#define IPC_OTA_FW_VERSION_TARGET_NAM_POS 0
#define IPC_OTA_FW_VERSION_FW_SIZE_POS    1
#define IPC_OTA_FW_VERSION_MAJ_POS        2
#define IPC_OTA_FW_VERSION_MIN_POS        3
#define IPC_OTA_FW_ABORT_BIT_POSITION     5

#define TARGET_STM_VERSION_STAT_POS                0
#define TARGET_NXP_VERSION_STAT_POS                1  

typedef union 
{
  uint16_t  fw_version_2_bytes;
  uint8_t   fw_version_arr[IPC_OTA_MAX_TARGET_VAL - 1];
}ipc_ota_class_adapter_fw_version_t;

bool class_ota_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave);
bool class_ipc_to_ota_parser(uart_command_data_t *data_from_s_to_z);
bool ipc_ota_request_fw_version(uint8_t ota_target_number);
uint16_t get_target_fw_version(uint8_t target_num);
bool get_target_fw_version_set_status(uint8_t target_num);

#endif /* COMPONENTS_UART_MNGR_INC_IPC_OTA_CLASS_ADAPTER_H_ */
