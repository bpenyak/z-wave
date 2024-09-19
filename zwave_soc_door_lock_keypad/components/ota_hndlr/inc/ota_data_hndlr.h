/*
 * ota_data_hndlr.h
 */

#ifndef COMPONENTS_OTA_DATA_HNDLR_INC_OTA_DATA_HNDLR_H_
#define COMPONENTS_OTA_DATA_HNDLR_INC_OTA_DATA_HNDLR_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define MAX_PAYLOAD_DATA_LEN 248
#define IPC_PRESENT   0
#define OTA_RESPONCE_ERROR_BIT_POS  5

typedef enum
{
  OTA_OK = 1,
  OTA_ERROR,
}ota_cmd_result_t;

typedef enum
{
  OTA_START = 1,
  OTA_EXECUTING,
  OTA_END,
}ota_cmd_t;

typedef struct
{
  uint8_t cmd;
  uint8_t target_number;
}ota_start_hndlr_data_t;

typedef struct
{
  uint8_t cmd;
  uint8_t frame_number[2];
  uint8_t data[MAX_PAYLOAD_DATA_LEN];
}ota_executing_hndlr_data_t;

typedef struct
{
  uint8_t cmd;
  uint8_t error_class;
}ota_end_hndlr_data_t;

void ota_data_send_start(uint8_t target);

void ota_data_send_executing(void);

void ota_data_send_end(ota_cmd_result_t error_code);

void ota_data_add(uint8_t* buf, uint8_t size);

bool get_ota_work_status(void);

void ota_data_send_error_after_reboot(void);

#endif /* COMPONENTS_OTA_DATA_HNDLR_INC_OTA_DATA_HNDLR_H_ */
