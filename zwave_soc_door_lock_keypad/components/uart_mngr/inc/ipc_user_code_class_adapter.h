/*
 * ipc_user_code_class_adapter.h
 *
 *  Created on: 7 бер. 2024 р.
 *      Author: Bohdan.Peniak
 */

#ifndef COMPONENTS_UART_MNGR_INC_IPC_USER_CODE_CLASS_ADAPTER_H_
#define COMPONENTS_UART_MNGR_INC_IPC_USER_CODE_CLASS_ADAPTER_H_


#include "uart_handler_common_types.h"
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "ZAF_types.h"

#define IPC_USER_CODE_CLASS_DATA_LEN_MAX          13
#define IPC_USER_CODE_GET_COMMAND_LEN             1
#define IPC_USER_NUMBER_GET_COMMAND_LEN           1
#define IPC_USER_CODE_GET_HEADER_LEN              3

#define IPC_USER_CODE_CLASS_COMMAND_SET           0x01
#define IPC_USER_CODE_CLASS_COMMAND_GET           0x02
#define IPC_USER_CODE_CLASS_COMMAND_REPORT        0x03
#define IPC_USER_NUMBER_COMMAND_GET               0x04
#define IPC_USER_NUMBER_GET_COMMAND_REPORT        0x05


#define IPC_USER_CODE_ID_POS      0
#define IPC_USER_CODE_STATUS_POS  1
#define IPC_USER_CODE_SIZE_POS    2
#define IPC_USER_CODE_DATA_POS    3

#define IPC_USER_NUMBER_COMMAND_GET_POS            0
#define IPC_USER_NUMBER_COMMAND_GET_VAL            0x01

bool class_user_code_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave);
bool class_ipc_to_user_code_parser(uart_command_data_t *data_from_s_to_z);
void set_user_code_rx_opt(RECEIVE_OPTIONS_TYPE_EX *pRxOpt);


#endif /* COMPONENTS_UART_MNGR_INC_IPC_USER_CODE_CLASS_ADAPTER_H_ */
