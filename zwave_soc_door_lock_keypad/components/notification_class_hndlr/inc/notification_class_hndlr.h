/*
 * notification_class_hndlr.h
 */
#ifndef COMPONENTS_NOTIFICATION_CLASS_HNDLR_INC_NOTIFICATION_CLASS_HNDLR_H_
#define COMPONENTS_NOTIFICATION_CLASS_HNDLR_INC_NOTIFICATION_CLASS_HNDLR_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define NOTIFICATION_CLASS_HNDLR_MAX_COMMAND_DATA_LEN_BYTES  10
#define NOTIFICATION_CLASS_HNDLR_COMMAND_ARG_LEN             4
#define NOTIFICATION_ENDPOINT                                0

#define NOTIFICATION_CLASS_ALARM_TYPE_MIN                    0x00
#define NOTIFICATION_CLASS_ALARM_TYPE_MAX                    0xFF

#define NOTIFICATION_CLASS_ALARM_LEVEL_MIN                   0x00
#define NOTIFICATION_CLASS_ALARM_LEVEL_MAX                   0xFF

#define EVT_PARAM_MAX_LEN                                    (4)
typedef enum
{
  NOTIFICATION_ALARM_TYPE_POS = 0,
  NOTIFICATION_ALARM_LEVEL_POS,
  NOTIFICATION_TYPE_POS,
  NOTIFICATION_EVENT_POS,
  NOTIFICATION_EVENT_PARAM_LEN_POS,
  NOTIFICATION_EVENT_PARAM_DATA_POS,
  NOTIFICATIO_DATA_POSITION_MAX,
}notification_data_position_t;

typedef struct
{
  uint8_t alarm_type;
  uint8_t alarm_level;
  uint8_t notification_type_index;
  uint8_t notification_event;
  uint8_t event_param_len;
  uint8_t event_param_data[EVT_PARAM_MAX_LEN]; 
}notification_class_hndlr_data_t;


bool notification_class_set_notification(uint8_t * notifications);
void convert_command_char_to_hex(uint8_t * notifications, uint8_t notification_len, uint8_t *command_data);
bool notification_class_uart_data_proc(uint8_t * notifications, uint8_t notification_len);

#endif /* COMPONENTS_NOTIFICATION_CLASS_HNDLR_INC_NOTIFICATION_CLASS_HNDLR_H_ */
