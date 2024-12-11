/*
 * ipc_dsk_key_adapter.h
 *
 */

#ifndef COMPONENTS_UART_MNGR_INC_IPC_DSK_KEY_ADAPTER_H_
#define COMPONENTS_UART_MNGR_INC_IPC_DSK_KEY_ADAPTER_H_

#include "uart_handler_common_types.h"
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "ZAF_types.h"


#define IPC_DSK_GET_TYPE_POS            (0)
#define IPC_DSK_GET_TYPE_VAL            (0x01)
#define IPC_FW_VERSION_GET_TYPE_VAL     (0x02)
#define IPC_DSK_KEY_LEN                 (40)
#define IPC_FW_VER_LEN                  (6)

#define IPC_DSK_DATA_LEN_POS            (0)
#define IPC_DSK_DATA_TYPE_POS           (1)


bool class_dsk_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave);
bool class_ipc_to_dsk_parser(uart_command_data_t *data_from_s_to_z);

#endif /* COMPONENTS_UART_MNGR_INC_IPC_DSK_KEY_ADAPTER_H_ */
