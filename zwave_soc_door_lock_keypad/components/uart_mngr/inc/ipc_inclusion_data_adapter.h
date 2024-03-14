/*
 * ipc_inclusion_data_adapter.h
 *
 */

#ifndef COMPONENTS_UART_MNGR_INC_IPC_INCLUSION_DATA_ADAPTER_H_
#define COMPONENTS_UART_MNGR_INC_IPC_INCLUSION_DATA_ADAPTER_H_

#include "uart_handler_common_types.h"
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define EVENT_APP_INCLUSION_END_EVT   50

#define IPC_INCLUSION_SET_CMD   0x11
#define IPC_INCLUSION_DATA_LEN  1
#define IPC_INCLUSION_DATA_POS  0

bool class_inclusion_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave);

#endif /* COMPONENTS_UART_MNGR_INC_IPC_INCLUSION_DATA_ADAPTER_H_ */
