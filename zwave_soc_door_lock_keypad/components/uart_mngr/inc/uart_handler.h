/*
 * uart_handler.h
 */

#ifndef COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_
#define COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "sl_iostream_usart_exp_config.h"
#include "uart_handler_common_types.h"
#include "em_gpio.h"

#include <ZW_UserTask.h>
#include <ev_man.h>

#define UART_USE_TRACKING_TASK_STATE  0
#define UART_USE_WAKE_UP_FOR_TIMING   1
#define UART_DATA_HNDLR_USING_LOG     0

#define UART_MNGR_INT_PIN             13
#define UART_MNGR_INT_PORT            gpioPortB

#define UART_DATA_FRAME_USING_CRC_REQ 1
#define UART_DATA_FRAME_USING_CRC_RSP 1


#define IS_BIT_SET(n,x)   ((n&(1<<x))?1:0)
#define SET_BIT(p,n) ((p) |= (1 << (n)))
#define CLR_BIT(p,n) ((p) &= (~(1U) << (n)))


#define UART_TIMER_RX_WAIT_MS 1000
#define UART_RX_TASK_DELAY_MS 50
#define UART_DATA_HNDL_TASK_DELAY_MS 100
#define UART_DATA_PROC_TASK_DELAY_MS 110
#define UART_HNDLR_RX_TASK_STACK_SIZE           1024 * 1 // [bytes]
#define UART_HNDLR_DATA_HNDLR_TASK_STACK_SIZE   1024 * 3 // [bytes]
#define UART_HNDLR_DATA_PROC_TASK_STACK_SIZE    1024 * 3 // [bytes]


#define UART_DATA_HNDL_RX_SYMBOL_WAIT_TIME  150
#define UART_DATA_WAIT_RESPONCE_FROM_S_TIME 150
#define UART_DATA_WAIT_DATA_AFTER_GET_COMMAND 300

#define UART_DATA_COMMAND_POS       0
#define UART_DATA_COMMAND_TYPE_POS  1
#define UART_DATA_LEN_POSITION      2
#define UART_DATA_CRC_POSITION      3
#define UART_DATA_POSITION          4

#define UART_DATA_FRAME_LEN_MAX     256
#define UART_DATA_FRAME_LEN_MIN     4

#define UART_DATA_PACKET_TYPE_POS   0x00

#define UART_DATA_REQUEST_COMM      0x00
#define UART_DATA_RESPONCE_COMM     0x01

#define UART_DATA_ASKNWLG_MASK      0x02

#define UART_DATA_HEAD_LEN          4
#define UART_DATA_HEAD_WITHOUT_CRC_LEN      3

#define UART_RX_QUEUE_SIZE                  2
#define UART_RX_DATA_LEN                    (sizeof(uart_rx_data_t))
#define UART_DATA_TO_Z_WAWE_QUEUE_LEN       (sizeof(uart_command_data_t))
#define UART_DATA_FROM_Z_WAWE_QUEUE_LEN     (sizeof(uart_z_data_t))

#define UART_DATA_TO_Z_WAWE_QUEUE_SIZE    5
#define UART_DATA_FROM_Z_WAWE_QUEUE_SIZE  5
#define UART_DATA_RESPONCE_QUEUE_SIZE  2

#define UART_TRY_TO_REQUEST_DATA_MAX_VAL  5
#define UART_HNDLR_WAKE_UP_TIME_MS        2000



typedef enum
{
  UART_HNDLR_IDLE = 0,
  UART_HNDLR_RX_IN_PROGRESS,
  UART_HNDLR_RX_COMPLITED,
  UART_HNDLR_RX_OK,
  UART_HNDLR_RX_ERROR,
  UART_HNDLR_MAX_VAL,
}uart_handler_state_t;

typedef struct 
{
  uint8_t rbuffer[SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE];
  uint8_t rlen;
}uart_rx_data_t;


typedef enum
{
  UART_CMD_FROM_Z_TO_S_PARAMETER_SET      = 0x01,
  UART_CMD_FROM_Z_TO_S_PARAMETER_GET      = 0x02,
  UART_CMD_FROM_S_TO_Z_PARAMETER_SET      = 0x03,
  UART_CMD_FROM_S_TO_Z_NOTIFICATION_SET   = 0x04,
  UART_CMD_FROM_Z_TO_S_NOTIFICATION_GET   = 0x05,
  UART_CMD_FROM_S_TO_Z_BATT_LVL_SET       = 0x06,
  UART_CMD_FROM_Z_TO_S_BATT_LVL_GET       = 0x07,
  UART_CMD_FROM_S_TO_Z_RESET_Z_WAVE       = 0x08,
  UART_CMD_FROM_Z_TO_S_FW_VERSION_GET     = 0x09,
  UART_CMD_FROM_S_TO_Z_FW_VERSION_SET     = 0x0A,
  UART_CMD_FROM_Z_TO_S_INCLUSION_STATUS_SET = 0x0B,
  UART_CMD_FROM_Z_TO_S_OTA_PACKET_SET     = 0x0C,
  //UART_CMD_FROM_S_TO_Z_OTA_PACKET_GET   = 0x0D,
  UART_CMD_FROM_Z_TO_S_USER_CODE_GET      = 0x0E,
  UART_CMD_FROM_S_TO_Z_USER_CODE_REPORT   = 0x0F,
  UART_CMD_FROM_Z_TO_S_USER_CODE_SET      = 0x10,
  UART_CMD_FROM_Z_TO_S_USER_NUMBER_GET    = 0x11,
  UART_CMD_FROM_S_TO_Z_USER_NUMBER_REPORT = 0x12,
  UART_CMD_FROM_Z_TO_S_DOOR_LOCK_OPERATION_SET    = 0x13,
  UART_CMD_FROM_Z_TO_S_DOOR_LOCK_OPERATION_GET    = 0x14,
  UART_CMD_FROM_S_TO_Z_DOOR_LOCK_OPERATION_REPORT = 0x15,
  UART_CMD_FROM_Z_TO_S_TIME_GET_DATA              = 0x16,
  UART_CMD_FROM_S_TO_Z_TIME_SET_DATA              = 0x17,
  UART_CMD_FROM_S_TO_Z_TIME_GET_DATA              = 0x18,
  UART_CMD_FROM_Z_TO_S_TIME_SET_DATA              = 0x19,
  UART_CMD_FROM_S_TO_Z_DSK_GET_DATA              = 0x1A,
  UART_CMD_FROM_Z_TO_S_DSK_SET_DATA              = 0x1B,
  UART_CMD_MAX_VAL, 
}uart_command_type_t;

typedef enum
{
  UART_DATA_PROC_IDLE = 0,
  UART_DATA_PROC_SEND_RESP,
  UART_DATA_PROC_SEND_REQUEST,
  UART_DATA_PROC_WAIT_TO_RESP,
}uart_data_proc_mode_t;


typedef enum
{
  UART_REQUEST_PACKET = 0,
  UART_RESPONCE_PACKET,
}uart_data_packet_type_t;
typedef enum
{
  UART_FRAME_NO_ERROR = 0,
  UART_FRAME_TIMEOUT_ERROR,
  UART_FRAME_WRONG_REQUEST_DESCR_ERROR,
  UART_FRAME_WRONG_REQUEST_CRC,
  UART_FRAME_WRONG_REQUEST_CMD_LEN,
}uart_data_packet_err_code_t;
typedef struct
{

  uart_command_type_t command;
  uart_data_packet_type_t packet_type;
  uart_data_packet_err_code_t err_code;
  uint8_t command_data_len;
  uint8_t command_data[SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE];
}uart_command_data_t;


void uart_handler_init(void);
uint8_t uart_frame_crc_calculator(uint8_t *data, uint8_t data_len);
void UART_timer_init(void);
void set_timer_flag(bool state);
void uart_suspend_task(void);
void uart_resume_task(void);
void uart_suspend_for_ota(void);
void uart_resume_after_ota(void);
void uart_resume_task_from_z_wave(void);
void uart_suspend_task_from_z_wave(void);
void uart_mngr_process_rx_command(void);
bool uart_mngr_permission_to_set_data_frame(void);
bool uart_mngr_set_ota_data_frame(uart_z_data_t data);
void uart_mngr_start_tx(void);
void uart_mngr_end_tx(void);
bool get_packet_perm(void);
void set_packet_perm(bool status);

bool get_next_packet_perm(void);
void set_next_packet_perm(bool status);

#endif /* COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_ */
