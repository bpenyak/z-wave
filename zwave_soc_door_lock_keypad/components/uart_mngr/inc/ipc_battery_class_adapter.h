/*
 * ipc_battery_class_adapter.h
 *
 *  Created on: 19 січ. 2024 р.
 *      Author: Bohdan.Peniak
 */

#ifndef COMPONENTS_UART_MNGR_INC_IPC_BATTERY_CLASS_ADAPTER_H_
#define COMPONENTS_UART_MNGR_INC_IPC_BATTERY_CLASS_ADAPTER_H_

#include "uart_handler_common_types.h"
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define IPC_BATTERY_COMMAND_CLASS_DEFINITION  Z_WAWE_BATTERY_MODULE
#define IPC_BATTERY_COMMAND_GET               0x02
#define IPC_BATTERY_COMMAND_REPORT            0x03

#define IPC_BATTERY_COMMAND_DATA_PROC_POS     0x00

#define IPC_BATTERY_COMMAND_DATA_LEN          0

bool class_battery_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave);
bool ipc_to_class_battery_parser(uart_command_data_t *data_from_s_to_z);

#endif /* COMPONENTS_UART_MNGR_INC_IPC_BATTERY_CLASS_ADAPTER_H_ */
