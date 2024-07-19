/*
 * ipc_door_lock_class_adapter.h
 *
 */

#ifndef COMPONENTS_UART_MNGR_INC_IPC_DOOR_LOCK_CLASS_ADAPTER_H_
#define COMPONENTS_UART_MNGR_INC_IPC_DOOR_LOCK_CLASS_ADAPTER_H_

#include "uart_handler_common_types.h"
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "ZAF_types.h"

/*************** Door Lock data ***********/
#define IPC_DOOR_LOCK_CLASS_SECURED               0xFF
#define IPC_DOOR_LOCK_CLASS_UNSECURED             0x00

#define IPC_DOOR_LOCK_CLASS_CONDITIONS_SECURED    0x01
#define IPC_DOOR_LOCK_CLASS_CONDITIONS_UNSECURED  0x00

#define IPC_DOOR_LOCK_CLASS_COMMAND_SET           0x01
#define IPC_DOOR_LOCK_CLASS_COMMAND_GET           0x02
#define IPC_DOOR_LOCK_CLASS_COMMAND_REPORT        0x03

/*************** SET command **************/
#define IPC_DOOR_LOCK_CLASS_COMMAND_SET_LEN       1
#define IPC_DOOR_LOCK_CLASS_COMMAND_SET_DATA_POS  0

/*************** GET command **************/
#define IPC_DOOR_LOCK_CLASS_COMMAND_GET_LEN       1
#define IPC_DOOR_LOCK_CLASS_COMMAND_GET_DATA_POS  0
#define IPC_DOOR_LOCK_CLASS_COMMAND_GET_PAYLOAD   0x01

/*************** REPORT command **************/
#define IPC_DOOR_LOCK_CLASS_REPORT_LEN                   7
#define IPC_DOOR_LOCK_CLASS_REPORT_CURRENT_MODE_POS      0
#define IPC_DOOR_LOCK_CLASS_REPORT_PROPERTIES_POS        1
#define IPC_DOOR_LOCK_CLASS_REPORT_DOOR_CONDITION_POS    2
#define IPC_DOOR_LOCK_CLASS_REPORT_TIMEOUT_MIN_POS       3
#define IPC_DOOR_LOCK_CLASS_REPORT_TIMEOUT_SEC_POS       4
#define IPC_DOOR_LOCK_CLASS_REPORT_TARGET_DOOR_MODE_POS  5
#define IPC_DOOR_LOCK_CLASS_REPORT_DURATION_POS          6


typedef struct {
  uint8_t   cmdClass;                     /* The command class */
  uint8_t   cmd;                          /* The command */
  uint8_t   currentDoorLockMode;          /**/
  uint8_t   properties1;                  /* masked byte */
  uint8_t   doorCondition;                /**/
  uint8_t   lockTimeoutMinutes;           /**/
  uint8_t   lockTimeoutSeconds;           /**/
  uint8_t   targetDoorLockMode;           /**/
  uint8_t   duration;                     /**/
}ipc_door_lock_data_t;



bool class_door_lock_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave);
bool ipc_to_class_door_lock_parser(uart_command_data_t *data_from_s_to_z);

uint8_t ipc_door_lock_get_current_mode(void);
void ipc_door_lock_set_current_mode(uint8_t current_mode);
uint8_t ipc_door_lock_get_condition(void);
void ipc_door_lock_set_condition(uint8_t condition);

#endif /* COMPONENTS_UART_MNGR_INC_IPC_DOOR_LOCK_CLASS_ADAPTER_H_ */
