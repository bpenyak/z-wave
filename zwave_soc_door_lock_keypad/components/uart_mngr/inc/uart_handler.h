/*
 * uart_handler.h
 */

#ifndef COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_
#define COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define UART_TIMER_RX_WAIT_MS 1000
#define UART_RX_TASK_DELAY_MS 5
#define UART__DATA_HNDL_TASK_DELAY_MS 100


#define UART_RX_QUEUE_SIZE    SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE
#define UART_RX_DATA_LEN      (sizeof(uint8_t))


void uart_handler_init(void);
void UART_timer_init(void);
void set_timer_flag(bool state);
void uart_send_command_class_data(uint16_t parameter_number, uint8_t *msg);


#endif /* COMPONENTS_UART_MNGR_INC_UART_HANDLER_H_ */
