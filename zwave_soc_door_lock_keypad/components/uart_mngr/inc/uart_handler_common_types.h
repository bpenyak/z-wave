/*
 * uart_handler_common_types.h
 *
 */

#ifndef COMPONENTS_UART_MNGR_INC_UART_HANDLER_COMMON_TYPES_H_
#define COMPONENTS_UART_MNGR_INC_UART_HANDLER_COMMON_TYPES_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "sl_iostream_usart_exp_config.h"

typedef enum
{
  IPC_OTA_TARGET_0 = 0,
  IPC_OTA_TARGET_1 = 1,
  IPC_OTA_TARGET_2 = 2,
  IPC_OTA_MAX_TARGET_VAL
}ota_fw_target_number_t;

typedef enum
{
  Z_WAVE_DSK_KEY_MODULE   =     0x01,
  Z_WAVE_DOOR_LOCK_MODULE =     0x62,
  Z_WAWE_USER_CODE_MODULE =     0x63,
  Z_WAWE_NOTIFICATION_MODULE =  0x71,
  Z_WAWE_CONFIGURATION_MODULE = 0x70,
  Z_WAWE_BATTERY_MODULE =       0x80,
  Z_WAWE_RESET_LOCALLY_MODULE = 0x5A,
  Z_WAWE_OTA_MODULE =           0x7A,
  Z_WAWE_TIME_MODULE =          0x8A,
  Z_WAWE_INCLUSION_MODULE =     0xFE,
}uart_z_data_module_t;

typedef struct
{
  uart_z_data_module_t z_wave_module;
  uint8_t command;
  uint8_t command_data_len;
  uint8_t command_data[SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE];
}uart_z_data_t;

bool uart_set_data_to_queue_from_z_to_s(uart_z_data_t data);
bool uart_set_to_back_data_to_queue_from_z_to_s(uart_z_data_t data);

#endif /* COMPONENTS_UART_MNGR_INC_UART_HANDLER_COMMON_TYPES_H_ */
