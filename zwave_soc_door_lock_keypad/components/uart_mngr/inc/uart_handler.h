/*
 * uart_handler.h
 */

#ifndef COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_
#define COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define UART_TIMER_RX_WAIT_MS 1000

void uart_handler_init(void);
void UART_timer_init(void);
void set_timer_flag(bool state);


#endif /* COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_ */
