/*
 * ipc_time_class_adapter.h
 *
 *  Created on: Oct 8, 2024
 *      Author: BohdanPeniak
 */
#ifndef COMPONENTS_UART_MNGR_INC_IPC_TIME_CLASS_ADAPTER_H_
#define COMPONENTS_UART_MNGR_INC_IPC_TIME_CLASS_ADAPTER_H_


#include "uart_handler_common_types.h"
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "ZAF_types.h"

#define DATE_GET_ONCE_INTERVAL_SEC            30
#define TIME_GET_ONCE_INTERVAL_SEC            10

#define IPC_TIME_CLASS_TIME_REPORT            0x02     
#define IPC_TIME_CLASS_DATE_REPORT            0x04  
#define IPC_TIME_CLASS_DATE_GET               0x03  
#define IPC_TIME_CLASS_TIME_GET               0x01  

#define IPC_TIME_CLASS_DATE_TIME_TYPE_POS     0
#define IPC_TIME_CLASS_TYPE_DATE              0x01
#define IPC_TIME_CLASS_TYPE_TIME              0x02

// report from base station
#define IPC_TIME_CLASS_DATE_TIME_LEN          5 

#define IPC_TIME_CLASS_DATE_YEAR_1_POS        1
#define IPC_TIME_CLASS_DATE_YEAR_2_POS        2
#define IPC_TIME_CLASS_DATE_MONTH_POS         3
#define IPC_TIME_CLASS_DATE_DAY_POS           4

#define IPC_TIME_CLASS_TIME_HOUR              1
#define IPC_TIME_CLASS_TIME_MINUTE            2
#define IPC_TIME_CLASS_TIME_SEC               3
#define IPC_TIME_CLASS_TIME_NOT_USED          4
// end report from base station

// get command to stm
#define IPC_TIME_CLASS_TO_STM_GET_LEN                 1
#define IPC_TIME_CLASS_TO_STM_GET_COMMAND_POS         0
// end get command to stm

void request_date_from_base_station(void);
void request_time_from_base_station(void);
void DateTimeTimerInit(void);
void DateTimeTimerStart(void);
bool class_time_to_ipc_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave);
bool class_ipc_to_time_parser(uart_command_data_t *data_from_s_to_z);

#endif /* COMPONENTS_UART_MNGR_INC_IPC_TIME_CLASS_ADAPTER_H_ */
