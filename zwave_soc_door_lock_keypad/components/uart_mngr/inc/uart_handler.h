/*
 * uart_handler.h
 *
 *  Created on: 19 груд. 2023 р.
 *      Author: Bohdan.Peniak
 */

#ifndef COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_
#define COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define UART_TIMER_RX_WAIT_MS 1000

void uart_handler_init(void);
void UART_timer_init(void);


#endif /* COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_ */
