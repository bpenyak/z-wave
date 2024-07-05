/*
 * ipc_door_lock_class_adapter.h
 *
 *  Created on: 5 лип. 2024 р.
 *      Author: Bohdan.Peniak
 */

#ifndef COMPONENTS_UART_MNGR_INC_IPC_DOOR_LOCK_CLASS_ADAPTER_H_
#define COMPONENTS_UART_MNGR_INC_IPC_DOOR_LOCK_CLASS_ADAPTER_H_

#include "uart_handler_common_types.h"
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "ZAF_types.h"

#define IPC_DOOR_LOCK_CLASS_COMMAND_SET           0x01
#define IPC_DOOR_LOCK_CLASS_COMMAND_GET           0x02
#define IPC_DOOR_LOCK_CLASS_COMMAND_REPORT        0x03

#define IPC_DOOR_LOCK_CLASS_COMMAND_SET_LEN       1
#define IPC_DOOR_LOCK_CLASS_COMMAND_SET_DATA_POS  0


bool class_door_lock_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave);

#endif /* COMPONENTS_UART_MNGR_INC_IPC_DOOR_LOCK_CLASS_ADAPTER_H_ */
