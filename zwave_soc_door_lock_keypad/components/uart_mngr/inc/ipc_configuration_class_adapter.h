/*
 * ipc_configuration_class_adapter.h
 *
 */

#ifndef COMPONENTS_UART_MNGR_INC_IPC_CONFIGURATION_CLASS_ADAPTER_H_
#define COMPONENTS_UART_MNGR_INC_IPC_CONFIGURATION_CLASS_ADAPTER_H_

#include "uart_handler_common_types.h"
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define IPC_CONFIGURATION_CLASS_DATA_LEN_MAX          6


#define IPC_CONFIGURATION_CLASS_COMMAND_GET           0x05
#define IPC_CONFIGURATION_CLASS_COMMAND_SET           0x04


#define IPC_CONFIGURATION_CLASS_COMMAND_GET_DATA_POS  0
#define IPC_CONFIGURATION_CLASS_COMMAND_SET_DATA_POS  0

#define IPC_CONFIGURATION_CLASS_COMMAND_GET_DATA_HEADER_LEN   2
#define IPC_CONFIGURATION_CLASS_COMMAND_SET_CMD_NUMBER_POS    1
#define IPC_CONFIGURATION_CLASS_COMMAND_SET_CMD_DATA_LEN_POS  0

#define IPC_CONFIGURATION_CLASS_COMMAND_SET_CMD_NUMBER_POS_REPORT    0
#define IPC_CONFIGURATION_CLASS_COMMAND_SET_CMD_DATA_LEN_POS_REPORT  1


bool class_configuration_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave);
bool ipc_to_class_configuration_parser(uart_command_data_t *data_from_s_to_z);

#endif /* COMPONENTS_UART_MNGR_INC_IPC_CONFIGURATION_CLASS_ADAPTER_H_ */
