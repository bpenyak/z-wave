/*
 * ipc_notifications_class_adapter.h
 *
 */

#ifndef COMPONENTS_UART_MNGR_INC_IPC_NOTIFICATIONS_CLASS_ADAPTER_H_
#define COMPONENTS_UART_MNGR_INC_IPC_NOTIFICATIONS_CLASS_ADAPTER_H_

#include "uart_handler_common_types.h"
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

bool ipc_to_class_notifications_parser(uart_command_data_t *data_from_s_to_z);
bool class_notifications_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave);

#endif /* COMPONENTS_UART_MNGR_INC_IPC_NOTIFICATIONS_CLASS_ADAPTER_H_ */
