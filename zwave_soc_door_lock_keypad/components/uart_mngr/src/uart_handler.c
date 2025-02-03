/*
 * uart_handler.c
 */
#include "uart_handler.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "Assert.h"
#include "MfgTokens.h"
#include "DebugPrint.h"
#include "DebugPrintConfig.h"
#include "AppTimer.h"
#include "SwTimer.h"
#include "events.h"
#include "app_hw.h"

#include "ZAF_Common_helper.h"
#include "ZAF_Common_interface.h"

#include "sl_iostream.h"
#include "sl_iostream_handles.h"
#include "sl_iostream_usart_exp_config.h"
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "SwTimer.h"
#include "CC_Battery.h"


#include "zw_config_rf.h"
#include "Assert.h"
#include "ZW_system_startup_api.h"
#include "CC_DoorLock.h"
#include "zaf_config_security.h"
#include "ZAF_Common_helper.h"
#include "ZAF_Common_interface.h"
#include "ZAF_network_learn.h"
#include "events.h"
#include "ZAF_ApplicationEvents.h"
#include "zaf_event_distributor_soc.h"
#include "zpal_misc.h"
#include "zw_build_no.h"
#include "zaf_protocol_config.h"
#include "string.h"
#include "stdio.h"
#include "CC_Notification.h"
#include "cc_notification_config_api.h"
#include "notification_class_hndlr.h"
#include "battery_class_hndlr.h"
#include "settings_hndlr.h"
#include "os_tick.h"
#include "ipc_battery_class_adapter.h"
#include "settings_hndlr.h"
#include "ipc_notifications_class_adapter.h"
#include "ipc_configuration_class_adapter.h"
#include "ipc_inclusion_data_adapter.h"
#include "ipc_ota_class_adapter.h"
#include "ota_data_hndlr.h"
#include "ipc_user_code_class_adapter.h"
#include "ipc_door_lock_class_adapter.h"
#include "ipc_dsk_key_adapter.h"

#include "em_gpio.h"

#include <SizeOf.h>
#include <zpal_power_manager.h>
#include "semphr.h"

#include "sl_iostream_usart.h"

static bool is_task_resumed = false;

static bool sent_packet_perm = true;
static bool sent_next_packet_perm = true;

bool get_packet_perm(void)
{
  return sent_packet_perm;
}

void set_packet_perm(bool status)
{
  sent_packet_perm = status;
}

bool get_next_packet_perm(void)
{
  return sent_next_packet_perm;
}

void set_next_packet_perm(bool status)
{
  sent_next_packet_perm = status;
}

SemaphoreHandle_t UartTxMutex;

/****************************************************************
 * STATIC VARIABLES
 ***************************************************************/
static uart_command_type_t get_request_type[UART_CMD_MAX_VAL] = {UART_CMD_FROM_Z_TO_S_PARAMETER_GET, 
                                                                  UART_CMD_FROM_Z_TO_S_NOTIFICATION_GET, 
                                                                  UART_CMD_FROM_Z_TO_S_BATT_LVL_GET, 
                                                                  UART_CMD_FROM_Z_TO_S_FW_VERSION_GET,
                                                                  };

static zpal_pm_handle_t uart_rx_task_power_lock;
static zpal_pm_handle_t uart_data_hndlr_task_power_lock;
static zpal_pm_handle_t uart_data_proc_task_power_lock;
static zpal_pm_handle_t uart_ipc_lock;

static TaskHandle_t m_xUARTRxTask   = NULL;
static StaticTask_t UARTRxTaskBuffer;
static uint8_t      UARTRxStackBuffer[UART_HNDLR_RX_TASK_STACK_SIZE];

static TaskHandle_t m_xUARTDataHndlTask   = NULL;
static StaticTask_t UARTDataHndlrTaskBuffer;
static uint8_t      UARTDataHndlrStackBuffer[UART_HNDLR_DATA_HNDLR_TASK_STACK_SIZE];

static TaskHandle_t m_xUARTDataProcTask  = NULL;
static StaticTask_t UARTDataProcTaskBuffer;
static uint8_t      UARTDataProcStackBuffer[UART_HNDLR_DATA_PROC_TASK_STACK_SIZE];


sl_iostream_t * exp_iostream = NULL;

static bool timer_flag = false;

static SSwTimer UARTCommTimer;

QueueHandle_t UARTTxQueue;
QueueHandle_t UARTSendToZwaveDataQueue;
QueueHandle_t UARTSendToZwaveRespQueue;
QueueHandle_t UARTSendFromZwaveDataQueue;


static bool uart_data_parser(uint8_t *data);
static bool uart_data_validator(uint8_t *data, uint8_t len);
static void uart_send_request_data_frame(uart_command_data_t *data);
static bool uart_data_from_z_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave);
static void uart_send_responce_data_frame(uart_command_data_t data);
static bool uart_all_data_is_received(uint8_t *data, uint16_t rx_data_len);
static bool uart_check_responce_packet_from_s(uart_command_data_t responce_data, uart_command_data_t request_data);
static bool uart_data_from_s_parser(uart_command_data_t *data_from_s_to_z);
static bool check_request_is_get_tupe(uart_command_data_t request_data);
static bool uart_mngr_check_ota_terminate(uart_command_data_t responce_data);
/****************************************************************
 * STATIC FUNCTIONS
 ***************************************************************/
/**
 * This function does the main operation of this task, which is defined by the User.
 */

static void uart_cut_data_frame(uint8_t *temp_command,uint8_t *rx_data, uint8_t *command_len, uint8_t *data_len)
{
  uint8_t temp_data[SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE] = {0};

  if (rx_data[UART_DATA_LEN_POSITION] <= SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE)
  {
    *command_len = rx_data[UART_DATA_LEN_POSITION];
    *data_len -= *command_len;
    memcpy(temp_command, rx_data, *command_len);
    memcpy(temp_data, (rx_data + *command_len), *data_len);
    memset(rx_data, 0, (*data_len + *command_len));
    memcpy(rx_data, temp_data, *data_len);
  } 

}
NO_RETURN static void executeUARTRxTask(void)
{
  uart_rx_data_t rec_data = {0};
  //uint8_t rbuffer[SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE] = {0};
  //size_t bread;
  BaseType_t ret;

  for (;;)
  {
    sl_iostream_read(exp_iostream, rec_data.rbuffer, SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE, &rec_data.rlen);
    //CC_WakeUp_stayAwake3s();

    if (rec_data.rlen > 0)
    {
      //sent_packet_perm = false;
      ret = xQueueSend(UARTTxQueue, &rec_data, 10);
      if (ret == pdFAIL)
      {
        #ifdef DEBUGPRINT
        DebugPrintf("Failed to send RX data to queue\n");
        #endif
      }
    }
    //sent_packet_perm = true;
    vTaskDelay(pdMS_TO_TICKS(UART_RX_TASK_DELAY_MS));
  }
}

NO_RETURN static void executeUARTDataHndlTask(void)
{
  static uart_handler_state_t uart_hndlr_state = UART_HNDLR_IDLE;
  static uint8_t rx_data[SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE] = {'\0'};
  static size_t data_tail = 0;
  static size_t prev_data_tail = 0;
  static uint32_t last_rx_time = 0;
  static uint32_t task_time = 0;
  uart_rx_data_t rec_data = {0};
  BaseType_t ret;

  for (;;)
  {
      task_time += UART_DATA_HNDL_TASK_DELAY_MS;

      switch (uart_hndlr_state)
      {
      case UART_HNDLR_IDLE:
        // receive first symbol of data packet
          ret = xQueueReceive(UARTTxQueue, &rec_data, portMAX_DELAY);
          if (ret == pdPASS)
          {
            if(0 == data_tail) // if rx data is empty (start receiving)
            {
              uart_hndlr_state = UART_HNDLR_RX_IN_PROGRESS;
              memcpy(&rx_data[data_tail], rec_data.rbuffer, rec_data.rlen);
              data_tail += rec_data.rlen;
            }
          }
        break;

      case UART_HNDLR_RX_IN_PROGRESS:
          // receive next rx sumbols
          ret = xQueueReceive(UARTTxQueue, &rec_data, 10);
          if (ret == pdPASS)
          {
            if (data_tail > SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE)
            {
              data_tail = 0;
            }
            
            memcpy(&rx_data[data_tail], rec_data.rbuffer, rec_data.rlen);
            data_tail += rec_data.rlen;
          }
          // update last symbol rx time
          if (prev_data_tail != data_tail)
          {
            prev_data_tail = data_tail;
            last_rx_time = task_time;
          }
          // check RX timeout
          if (last_rx_time > task_time)
          {
            //rollback counter event
            last_rx_time = task_time;
          }

          if ((task_time - last_rx_time) > UART_DATA_HNDL_RX_SYMBOL_WAIT_TIME)
          {
            uart_hndlr_state = UART_HNDLR_RX_ERROR;
          }// check if all data is received
          else
          {
            if (true == uart_all_data_is_received(rx_data, data_tail))
            {
              uint8_t temp_command[SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE] = {0};
              uint8_t command_len = 0;
              uart_cut_data_frame(temp_command, rx_data, &command_len, &data_tail);

              if (true == uart_data_validator(temp_command, command_len))
              {
                if (true == uart_data_parser(temp_command))
                {
                  last_rx_time = 0;
                  prev_data_tail = 0;
                  //data_tail = 0;
                  memset(temp_command, '\0', sizeof(temp_command));
                  if(data_tail == 0)
                  {
                    uart_hndlr_state = UART_HNDLR_IDLE;
                  }
                }
                else
                {
                  uart_hndlr_state = UART_HNDLR_RX_ERROR;
                }
              }
              else
              {
                uart_hndlr_state = UART_HNDLR_RX_ERROR;
              }
            }
          }
        break;
      case UART_HNDLR_RX_ERROR:
          last_rx_time = 0;
          prev_data_tail = 0;
          data_tail = 0;
          memset(rx_data, '\0', sizeof(rx_data));
          //TODO: send error state to main chip. delete all wrong rx data
          // reset system state
          uart_hndlr_state = UART_HNDLR_IDLE;
        break;

      default:
        uart_hndlr_state = UART_HNDLR_IDLE;
        break;
      }
    vTaskDelay(pdMS_TO_TICKS(UART_DATA_HNDL_TASK_DELAY_MS));
  }
}

NO_RETURN static void executeUARTDataProcTask(void)
{
  BaseType_t ret; 
  static uint32_t task_time_cnt = 0;
  static uint32_t start_resp_time_ms = 0;
  static uint8_t request_cnt = 0;

  static uart_command_data_t data_from_s_to_z = {0};
  static uart_command_data_t current_data_from_z_to_s = {0};
  static uart_z_data_t data_from_z_wave = {0};
  static bool is_get_request = false;

  static uart_data_proc_mode_t data_proc_current_state = UART_DATA_PROC_IDLE;

  for (;;)
  {
    task_time_cnt += UART_DATA_PROC_TASK_DELAY_MS;

    switch (data_proc_current_state)
    {
    case UART_DATA_PROC_IDLE:
      ret = xQueueReceive(UARTSendFromZwaveDataQueue, &data_from_z_wave, portMAX_DELAY);
      uart_resume_task_from_z_wave();
      if (ret == pdPASS)
      {
        #ifdef DEBUGPRINT
        DebugPrintf("Get data from z-wave \n");
        #endif
          if (true == uart_data_from_z_parser(&current_data_from_z_to_s, data_from_z_wave))
          {
            #ifdef DEBUGPRINT
            DebugPrintf("Get data from z-wave is valid \n");
            #endif
            data_proc_current_state = UART_DATA_PROC_SEND_REQUEST;
            request_cnt = 0;
            #ifdef DEBUGPRINT
            DebugPrintf("send request \n");
            #endif
          }

      }
      else
        {
          #ifdef DEBUGPRINT
          DebugPrintf("IPC Queue get an error \n");
          #endif
        }
      break;

    case UART_DATA_PROC_SEND_REQUEST:
        uart_resume_task_from_z_wave();
        // xQueueReset(UARTSendToZwaveRespQueue);
        #ifdef DEBUGPRINT
        DebugPrintf("TRY TO SENT \n");
        #endif
        uart_send_request_data_frame(&current_data_from_z_to_s);
        #ifdef DEBUGPRINT
        DebugPrintf("SENT \n");
        #endif
        start_resp_time_ms = task_time_cnt;

        data_proc_current_state = UART_DATA_PROC_WAIT_TO_RESP;
        request_cnt ++;
    break;

    case UART_DATA_PROC_WAIT_TO_RESP:
      //processing responce packet
      ret = xQueueReceive(UARTSendToZwaveRespQueue, &data_from_s_to_z, 50);
      if (ret == pdPASS)
      {
        if (true == uart_check_responce_packet_from_s(data_from_s_to_z, current_data_from_z_to_s))
        {
          #ifdef DEBUGPRINT
          DebugPrintf("Received responce packet: %X, %X, %X \n", data_from_s_to_z.command, data_from_s_to_z.packet_type, data_from_s_to_z.err_code);
          DebugPrintf("Received responce data len: %d \n", strlen(data_from_s_to_z.command_data));
          for (size_t i = 0; i < strlen(data_from_s_to_z.command_data); i++)
          {
            DebugPrintf(" ,%X", data_from_s_to_z.command_data[i]);
          }
          #endif

          if (true == check_request_is_get_tupe(current_data_from_z_to_s))
          {
            vTaskDelay(pdMS_TO_TICKS(UART_DATA_WAIT_DATA_AFTER_GET_COMMAND));
          }
          data_proc_current_state = UART_DATA_PROC_IDLE;
          memset(&data_from_s_to_z, 0, sizeof(uart_command_data_t));
          memset(&current_data_from_z_to_s, 0, sizeof(uart_command_data_t));

        }
        else
        {
          if (true == uart_mngr_check_ota_terminate(data_from_s_to_z))
          {
            // TODO: start OTA termination process
            vTaskDelay(pdMS_TO_TICKS(6000));
            #ifdef DEBUGPRINT
            DebugPrintf("!!! OTA is terminated report!!! \n");
            #endif
            zaf_transport_resume();
            vTaskDelay(pdMS_TO_TICKS(3000));
            cancel_ota_report();
            vTaskDelay(pdMS_TO_TICKS(3000));
            zaf_transport_pause();
            #ifdef DEBUGPRINT
            DebugPrintf("!!! OTA is terminated !!! \n");
            #endif
            vTaskDelay(pdMS_TO_TICKS(3000));
            zpal_reboot();
          }
        }
      }

      if (start_resp_time_ms > task_time_cnt)
      {
        // rollback counter events
        start_resp_time_ms = task_time_cnt;
      }

      if ((task_time_cnt - start_resp_time_ms) > UART_DATA_WAIT_RESPONCE_FROM_S_TIME)
      {
        uart_resume_task_from_z_wave();
        #ifdef DEBUGPRINT
        DebugPrintf("Response timeout: %d\n" , request_cnt);
        #endif
        if( request_cnt < UART_TRY_TO_REQUEST_DATA_MAX_VAL)
        {
          data_proc_current_state = UART_DATA_PROC_SEND_REQUEST;
        }
        else
        {
          data_proc_current_state = UART_DATA_PROC_IDLE;
          memset(&current_data_from_z_to_s, 0, sizeof(uart_command_data_t));
        }
      }
      break;

    default:
      data_proc_current_state = UART_DATA_PROC_IDLE;
      break;
    }

    vTaskDelay(pdMS_TO_TICKS(UART_DATA_PROC_TASK_DELAY_MS));
  }
}

static bool check_request_is_get_tupe(uart_command_data_t request_data)
{
  bool status = false;
  for (size_t i = 0; i < UART_CMD_MAX_VAL; i++)
  {
    if (request_data.command == get_request_type[i])
    {
      status = true;
      #ifdef DEBUGPRINT
      DebugPrintf("Request command is GET type\n");
      #endif
      break;
    }
    
  }
  return status;
}

static uint8_t calc_crc8(const uint8_t *buf, uint32_t len)
{
  uint8_t crc = 0;
  static const uint8_t crc8tab[256] = {
    0x00, 0x31, 0x62, 0x53, 0xc4, 0xf5, 0xa6, 0x97,
    0xb9, 0x88, 0xdb, 0xea, 0x7d, 0x4c, 0x1f, 0x2e,
    0x43, 0x72, 0x21, 0x10, 0x87, 0xb6, 0xe5, 0xd4,
    0xfa, 0xcb, 0x98, 0xa9, 0x3e, 0x0f, 0x5c, 0x6d,
    0x86, 0xb7, 0xe4, 0xd5, 0x42, 0x73, 0x20, 0x11,
    0x3f, 0x0e, 0x5d, 0x6c, 0xfb, 0xca, 0x99, 0xa8,
    0xc5, 0xf4, 0xa7, 0x96, 0x01, 0x30, 0x63, 0x52,
    0x7c, 0x4d, 0x1e, 0x2f, 0xb8, 0x89, 0xda, 0xeb,
    0x3d, 0x0c, 0x5f, 0x6e, 0xf9, 0xc8, 0x9b, 0xaa,
    0x84, 0xb5, 0xe6, 0xd7, 0x40, 0x71, 0x22, 0x13,
    0x7e, 0x4f, 0x1c, 0x2d, 0xba, 0x8b, 0xd8, 0xe9,
    0xc7, 0xf6, 0xa5, 0x94, 0x03, 0x32, 0x61, 0x50,
    0xbb, 0x8a, 0xd9, 0xe8, 0x7f, 0x4e, 0x1d, 0x2c,
    0x02, 0x33, 0x60, 0x51, 0xc6, 0xf7, 0xa4, 0x95,
    0xf8, 0xc9, 0x9a, 0xab, 0x3c, 0x0d, 0x5e, 0x6f,
    0x41, 0x70, 0x23, 0x12, 0x85, 0xb4, 0xe7, 0xd6,
    0x7a, 0x4b, 0x18, 0x29, 0xbe, 0x8f, 0xdc, 0xed,
    0xc3, 0xf2, 0xa1, 0x90, 0x07, 0x36, 0x65, 0x54,
    0x39, 0x08, 0x5b, 0x6a, 0xfd, 0xcc, 0x9f, 0xae,
    0x80, 0xb1, 0xe2, 0xd3, 0x44, 0x75, 0x26, 0x17,
    0xfc, 0xcd, 0x9e, 0xaf, 0x38, 0x09, 0x5a, 0x6b,
    0x45, 0x74, 0x27, 0x16, 0x81, 0xb0, 0xe3, 0xd2,
    0xbf, 0x8e, 0xdd, 0xec, 0x7b, 0x4a, 0x19, 0x28,
    0x06, 0x37, 0x64, 0x55, 0xc2, 0xf3, 0xa0, 0x91,
    0x47, 0x76, 0x25, 0x14, 0x83, 0xb2, 0xe1, 0xd0,
    0xfe, 0xcf, 0x9c, 0xad, 0x3a, 0x0b, 0x58, 0x69,
    0x04, 0x35, 0x66, 0x57, 0xc0, 0xf1, 0xa2, 0x93,
    0xbd, 0x8c, 0xdf, 0xee, 0x79, 0x48, 0x1b, 0x2a,
    0xc1, 0xf0, 0xa3, 0x92, 0x05, 0x34, 0x67, 0x56,
    0x78, 0x49, 0x1a, 0x2b, 0xbc, 0x8d, 0xde, 0xef,
    0x82, 0xb3, 0xe0, 0xd1, 0x46, 0x77, 0x24, 0x15,
    0x3b, 0x0a, 0x59, 0x68, 0xff, 0xce, 0x9d, 0xac
  };
  for (uint32_t counter = 0; counter < len; counter++)
  {
    crc = crc8tab[crc ^ *buf++];
  }
  return crc;
}

static bool uart_init_queue(void)
{
  bool status = false;
  UARTTxQueue = xQueueCreate(UART_RX_QUEUE_SIZE, UART_RX_DATA_LEN);
  UARTSendToZwaveDataQueue = xQueueCreate(UART_DATA_TO_Z_WAWE_QUEUE_SIZE, UART_DATA_TO_Z_WAWE_QUEUE_LEN);
  UARTSendToZwaveRespQueue = xQueueCreate(UART_DATA_RESPONCE_QUEUE_SIZE, UART_DATA_TO_Z_WAWE_QUEUE_LEN);
  UARTSendFromZwaveDataQueue = xQueueCreate(UART_DATA_FROM_Z_WAWE_QUEUE_SIZE, UART_DATA_FROM_Z_WAWE_QUEUE_LEN);
  
  if ((NULL != UARTTxQueue) 
    && (NULL != UARTSendToZwaveDataQueue)
    && (NULL != UARTSendFromZwaveDataQueue)
    && (NULL != UARTSendToZwaveRespQueue))
  {
    status = true;
  }
  else
  {
    status = false;
  }
  
  return status;
}


void UARTTimerCallback(SSwTimer *pTimer)
{
  UNUSED(pTimer);
  set_timer_flag(true);

}

void set_timer_flag(bool state)
{
  timer_flag = state;
}

bool get_timer_flag(void)
{
  return timer_flag;
}


void UART_timer_init(void)
{
  AppTimerRegister(&UARTCommTimer, false, UARTTimerCallback);
}


void CC_WakeUp_stayAwake3s(void)
{
  zpal_pm_stay_awake(ZAF_getPowerLock(), 3000);
}

static bool uart_all_data_is_received(uint8_t *data, uint16_t rx_data_len)
{
  //UNUSED(rx_data_len);
  bool status = false;  
    // if data lenght existing in our range
    if ((data[UART_DATA_LEN_POSITION] <= UART_DATA_FRAME_LEN_MAX)
      && (data[UART_DATA_LEN_POSITION] >= UART_DATA_FRAME_LEN_MIN))
    {
      // if we received all expected data bytes
      if (data[UART_DATA_LEN_POSITION] <= rx_data_len)
      {
        status = true;
      }
    }
  return status;
}

static void uart_set_data_frame_type(uint8_t *data, uart_command_data_t * command_data)
{
  // check request/responce packet type
  // if (UART_DATA_RESPONCE_COMM == IS_BIT_SET(data[UART_DATA_COMMAND_TYPE_POS], UART_DATA_PACKET_TYPE_POS))
  // {
  //   command_data->packet_type = UART_RESPONCE_PACKET;
  // }
  // else
  // {
  //   command_data->packet_type = UART_REQUEST_PACKET;
  // }

  command_data->packet_type = data[UART_DATA_COMMAND_TYPE_POS];
  
}

static bool uart_frame_crc_validator(uint8_t *data, uint8_t data_len)
{
  bool status = false;
  uint8_t calculate_crc = 0;

  calculate_crc =  calc_crc8((const uint8_t *)data, UART_DATA_HEAD_WITHOUT_CRC_LEN);

  if (data_len > UART_DATA_HEAD_LEN)
  {
    calculate_crc ^= calc_crc8((const uint8_t *)data + UART_DATA_HEAD_LEN, data_len - UART_DATA_HEAD_LEN);
  }
  
  if (calculate_crc == data[UART_DATA_CRC_POSITION])
  {
    status = true;
  }

  #ifdef DEBUGPRINT
  DebugPrintf("CRC: %x\n", calculate_crc);
  #endif
  return status;
}

uint8_t uart_frame_crc_calculator(uint8_t *data, uint8_t data_len)
{
  uint8_t calculate_crc = 0;

  calculate_crc =  calc_crc8((const uint8_t *)data, UART_DATA_HEAD_WITHOUT_CRC_LEN);

  if (data_len > UART_DATA_HEAD_LEN)
  {
    calculate_crc ^= calc_crc8((const uint8_t *)data + UART_DATA_HEAD_LEN, data_len - UART_DATA_HEAD_LEN);
  }

  return calculate_crc;
}

static bool uart_data_validator(uint8_t *data, uint8_t len)
{
  bool status = false;
  bool command_is_valid = false;
  bool data_len_is_valid = false;
  bool data_frame_crc_is_valid = false;

  //check is commant existing
  for (size_t i = 1; i < UART_CMD_MAX_VAL; i++)
  {
    if (data[UART_DATA_COMMAND_POS] == i)
    { 
      command_is_valid = true;  //reseived command is existing
      #if UART_DATA_HNDLR_USING_LOG == 1
      DebugPrintf("UART_DATA_VALIDATOR: command is valid \n");
      #endif
    }
  }

  if (!command_is_valid)
  {
    #if UART_DATA_HNDLR_USING_LOG == 1
    DebugPrintf("UART_DATA_VALIDATOR: command not found \n");
    #endif
  }
  
  // check is rx data frame len in range
  if ((data[UART_DATA_LEN_POSITION] <= UART_DATA_FRAME_LEN_MAX)
    && (data[UART_DATA_LEN_POSITION] >= UART_DATA_FRAME_LEN_MIN))
  {
    data_len_is_valid = true;
  }
  else
  {
    #if UART_DATA_HNDLR_USING_LOG == 1
    DebugPrintf("UART_DATA_VALIDATOR: data len not valid \n");
    #endif
  }
  // check data frame CRC  
  data_frame_crc_is_valid = uart_frame_crc_validator(data, len);
  
  if ((true == data_len_is_valid)
    && (true == command_is_valid)
#if UART_DATA_FRAME_USING_CRC_RSP == 1
    && (true == data_frame_crc_is_valid)
#endif    
    )
  {
    status = true;
  }
  else
  {
    #if UART_DATA_HNDLR_USING_LOG == 1
    DebugPrintf("UART_DATA_VALIDATOR: CRC not valid \n");
    #endif
  }
  
  return status;
}

static bool uart_data_parser(uint8_t *data)
{
  BaseType_t ret;
  bool status = false;
  uart_command_data_t data_to_z_wave = {0};

  // set packet type
  uart_set_data_frame_type(data, &data_to_z_wave);
  // send data to queue
  data_to_z_wave.command = data[UART_DATA_COMMAND_POS];
  data_to_z_wave.err_code = UART_FRAME_NO_ERROR;
  data_to_z_wave.command_data_len = (data[UART_DATA_LEN_POSITION] - UART_DATA_HEAD_LEN);

  if ((data[UART_DATA_LEN_POSITION] - UART_DATA_HEAD_LEN) < UART_DATA_FRAME_LEN_MAX)
  {
    memcpy(data_to_z_wave.command_data, (data + UART_DATA_HEAD_LEN), (data[UART_DATA_LEN_POSITION] - UART_DATA_HEAD_LEN));
  }
  
  switch (data_to_z_wave.packet_type)
  {
  case UART_REQUEST_PACKET:
    //ret = xQueueSendToFront(UARTSendToZwaveDataQueue, &data_to_z_wave, 50);
    uart_send_responce_data_frame(data_to_z_wave);

    uart_data_from_s_parser(&data_to_z_wave);
    // if (true == zaf_event_distributor_enqueue_app_event(EVENT_APP_PROCESS_UART_COMMAND))
    // {
    //   DebugPrintf("** UART RX event\r\n");
    // }
    //ret = xQueueSend(UARTSendToZwaveDataQueue, &data_to_z_wave, 1);
    break;

  case UART_RESPONCE_PACKET:
    //ret = xQueueSend(UARTSendToZwaveRespQueue, &data_to_z_wave, 1);
    if (data_to_z_wave.command == UART_CMD_FROM_Z_TO_S_OTA_PACKET_SET)
    {
      #ifdef DEBUGPRINT
      DebugPrintf("OTA RESP OK\r\n");
      #endif
      set_next_packet_perm(true);
    }
    else
    {
      ret = xQueueSendToFront(UARTSendToZwaveRespQueue, &data_to_z_wave, 50);
    }    
    break;
    
  default:
    if (data_to_z_wave.command == UART_CMD_FROM_Z_TO_S_OTA_PACKET_SET)
    {
      if (true == IS_BIT_SET(data_to_z_wave.packet_type, OTA_RESPONCE_ERROR_BIT_POS))
      {
        #ifdef DEBUGPRINT
        DebugPrintf("OTA RESP FALSE\r\n");
        #endif
        cancel_ota();
      }
    }
    else
    {
      ret = xQueueSendToFront(UARTSendToZwaveRespQueue, &data_to_z_wave, 50);
    }
    break;
  }
  
  if (ret == pdFAIL) 
  {
    DPRINT("Failed to send data to z_wave queue\n");
  }
  else
  {
    status = true;
  }  
  return status;
}

/******* UART DATA processing functions ********/
static void uart_send_responce_data_frame(uart_command_data_t data)
{
  char data_buf[UART_DATA_FRAME_LEN_MIN] = {0};
  // set command to responce
  data_buf[UART_DATA_COMMAND_POS] = data.command;
  // set responce bit in type data byte
  SET_BIT(data_buf[UART_DATA_COMMAND_TYPE_POS], UART_DATA_PACKET_TYPE_POS);
  // set data frame len
  data_buf[UART_DATA_LEN_POSITION] = 4;
  // set crc calculated data
#if UART_DATA_FRAME_USING_CRC_RSP == 1
  data_buf[UART_DATA_CRC_POSITION] = calc_crc8(data_buf, UART_DATA_FRAME_LEN_MIN - 1);
#else
  data_buf[UART_DATA_CRC_POSITION] = 0;
#endif

#ifdef DEBUGPRINT
  DebugPrintf("Send Responce: %X, %X, %X, %X \n", data_buf[UART_DATA_COMMAND_POS], data_buf[UART_DATA_COMMAND_TYPE_POS], data_buf[UART_DATA_LEN_POSITION], data_buf[UART_DATA_CRC_POSITION]);
#endif  
  if (data_buf[UART_DATA_LEN_POSITION] <= UART_DATA_FRAME_LEN_MIN)
  {
    uart_mngr_start_tx();
     xSemaphoreTake(UartTxMutex, portMAX_DELAY);
    // for (size_t i = 0; i < data_buf[UART_DATA_LEN_POSITION]; i++)
    // {
    //   //sl_iostream_putchar(exp_iostream, data_buf[i]);
    //   usart_tx_byte(exp_iostream->context, data_buf[i]);
    // }
    uint32_t cnt = 0;
    while ((false == sent_packet_perm)
        && (cnt < 10000))
    {
      cnt ++;
    }
    sent_packet_perm = false;
    sl_iostream_write(exp_iostream, data_buf, UART_DATA_FRAME_LEN_MIN);
    sent_packet_perm = true;
    //vTaskDelay(pdMS_TO_TICKS(5));
    xSemaphoreGive(UartTxMutex);
    uart_mngr_end_tx();
  }

}

static bool uart_data_from_z_parser(uart_command_data_t *current_data_from_z_to_s, uart_z_data_t data_from_z_wave)
{
  bool status = false;

  switch (data_from_z_wave.z_wave_module)
  {
    case Z_WAVE_DOOR_LOCK_MODULE:
      status = class_door_lock_to_ipc_parser(current_data_from_z_to_s, data_from_z_wave);
      break;

    case Z_WAWE_USER_CODE_MODULE:
      status = class_user_code_to_ipc_parser(current_data_from_z_to_s, data_from_z_wave);
      break;
      
    case Z_WAWE_NOTIFICATION_MODULE:
      status = class_notifications_to_ipc_parser(current_data_from_z_to_s, data_from_z_wave);
      break;

    case Z_WAWE_CONFIGURATION_MODULE:
      status = class_configuration_to_ipc_parser(current_data_from_z_to_s, data_from_z_wave);
      break;

    case Z_WAWE_BATTERY_MODULE:
      #ifdef DEBUGPRINT
      DebugPrintf("Get data from battery class \n");
      #endif
      status = class_battery_to_ipc_parser(current_data_from_z_to_s, data_from_z_wave);
      break;

    case Z_WAWE_RESET_LOCALLY_MODULE:
      /* code */
      break;

    case Z_WAWE_INCLUSION_MODULE:
      status = class_inclusion_to_ipc_parser(current_data_from_z_to_s, data_from_z_wave);
      break;

    case Z_WAWE_OTA_MODULE:
      status = class_ota_to_ipc_parser(current_data_from_z_to_s, data_from_z_wave);
      break;

    case Z_WAWE_TIME_MODULE:
      status = class_time_to_ipc_parser(current_data_from_z_to_s, data_from_z_wave);
      break;

    case Z_WAVE_DSK_KEY_MODULE:
      status = class_dsk_to_ipc_parser(current_data_from_z_to_s, data_from_z_wave);
      break;


    default:

      break;
  }
  
  return status;
}

static bool uart_data_from_s_parser(uart_command_data_t *data_from_s_to_z)
{
  bool status = false;

  switch (data_from_s_to_z->command)
  {
    case UART_CMD_FROM_S_TO_Z_DOOR_LOCK_OPERATION_REPORT:
      #ifdef DEBUGPRINT
      DebugPrintf("Set Door Lock report from S to Z \n");
      #endif
      status = ipc_to_class_door_lock_parser(data_from_s_to_z);
      break;

    case UART_CMD_FROM_S_TO_Z_PARAMETER_SET:
      #ifdef DEBUGPRINT
      DebugPrintf("Set parameter from S to Z \n");
      #endif
      status = ipc_to_class_configuration_parser(data_from_s_to_z);
      break;

    case UART_CMD_FROM_S_TO_Z_NOTIFICATION_SET:
      #ifdef DEBUGPRINT
      DebugPrintf("Set notification from S to Z \n");
      #endif
      status = ipc_to_class_notifications_parser(data_from_s_to_z);
      break;

    case UART_CMD_FROM_S_TO_Z_BATT_LVL_SET:
      #ifdef DEBUGPRINT
      DebugPrintf("Set Battery lvl from S to Z \n");
      #endif
      status = ipc_to_class_battery_parser(data_from_s_to_z);
      break;

    case UART_CMD_FROM_S_TO_Z_RESET_Z_WAVE:
      status = ipc_to_reset_device(data_from_s_to_z->command_data);
      break;

    case UART_CMD_FROM_S_TO_Z_FW_VERSION_SET:
      status = class_ipc_to_ota_parser(data_from_s_to_z);
      break;

    case UART_CMD_FROM_S_TO_Z_USER_CODE_REPORT:
    case UART_CMD_FROM_S_TO_Z_USER_NUMBER_REPORT:
      status = class_ipc_to_user_code_parser(data_from_s_to_z);
      break;

    case UART_CMD_FROM_S_TO_Z_TIME_SET_DATA:
    case UART_CMD_FROM_S_TO_Z_TIME_GET_DATA:
      status = class_ipc_to_time_parser(data_from_s_to_z);
      break;

    case UART_CMD_FROM_S_TO_Z_DSK_GET_DATA:
      status = class_ipc_to_dsk_parser(data_from_s_to_z);
      break;

    default:

      break;
  }
  
  return status;
}

static void uart_send_request_data_frame(uart_command_data_t *data)
{
  char data_buf[UART_DATA_FRAME_LEN_MAX] = {0};

  // set command
  data_buf[UART_DATA_COMMAND_POS] = data->command;
  // set comman type = request
  CLR_BIT(data_buf[UART_DATA_COMMAND_TYPE_POS], UART_DATA_PACKET_TYPE_POS);
  // set data frame len
  if ((data->command_data_len + UART_DATA_HEAD_LEN) < UART_DATA_FRAME_LEN_MAX)
  {
    data_buf[UART_DATA_LEN_POSITION] = data->command_data_len + UART_DATA_HEAD_LEN;
    memcpy(data_buf + UART_DATA_HEAD_LEN, data->command_data, data->command_data_len);
  } 

  // calculate crc
#if UART_DATA_FRAME_USING_CRC_REQ == 1
  data_buf[UART_DATA_CRC_POSITION] = uart_frame_crc_calculator(data_buf, data_buf[UART_DATA_LEN_POSITION]);
#endif

  // DebugPrintf("Request_data len: %d \n",  data_buf[UART_DATA_LEN_POSITION]);
  // DebugPrintf("Request_data: ");
  // for (size_t i = 0; i < data_buf[UART_DATA_LEN_POSITION]; i++)
  // {
  //   DebugPrintf("%X ", data_buf[i]);
  // }
  // DebugPrintf("\n");
  
  if (data_buf[UART_DATA_LEN_POSITION] <= SL_IOSTREAM_USART_EXP_RX_BUFFER_SIZE)
  {
    xSemaphoreTake(UartTxMutex, portMAX_DELAY);
    uart_mngr_start_tx();
    // for (size_t i = 0; i < data_buf[UART_DATA_LEN_POSITION]; i++)
    // {
    //   usart_tx_byte(exp_iostream->context, data_buf[i]);
    //   //sl_iostream_putchar(exp_iostream, data_buf[i]);
    // }

    uint32_t cnt = 0;
    while ((false == sent_packet_perm)
        && (cnt < 10000))
    {
      cnt ++;
    }
    sent_packet_perm = false;
    sl_iostream_write(exp_iostream, data_buf, data_buf[UART_DATA_LEN_POSITION]);
    sent_packet_perm = true;
    //vTaskDelay(pdMS_TO_TICKS(5));
    xSemaphoreGive(UartTxMutex);
    uart_mngr_end_tx();
  }
    
}

static bool uart_check_responce_packet_from_s(uart_command_data_t responce_data, uart_command_data_t request_data)
{
  bool status = false;
  // check if request command and responce command is the same
  if ((responce_data.command == request_data.command)
    && (responce_data.packet_type == UART_RESPONCE_PACKET))
  {
    status = true;
  }
  return status;
}

static bool uart_mngr_check_ota_terminate(uart_command_data_t responce_data)
{
  bool status = false;

  if (true == IS_BIT_SET(responce_data.packet_type, IPC_OTA_FW_ABORT_BIT_POSITION))
  {
    #ifdef DEBUGPRINT
    DebugPrintf("*** Aborting OTA *** \n");
    #endif
    status = true;
  }
  
  return status;
}

/****************************************************************
 * THREAD FUNCTION
 ***************************************************************/

/**
 * A pointer to this function is passed to ZW_UserTask_CreateTask().
 *
 * ATTENTION: This task context shall never call a ZAF API function!
 *
 * The pointer passed to this function is user defined (void-pointer),
 * but here casted to SApplicationHandles-pointer.
 */
NO_RETURN void
UARTRxTask(void* pUserTaskParam)
{
  const SApplicationHandles* pAppHandles = (SApplicationHandles*)pUserTaskParam;
  UNUSED(pAppHandles);  // Suppose to be NULL anyway in this example app

  uart_rx_task_power_lock = zpal_pm_register(ZPAL_PM_TYPE_USE_RADIO);

  // Generate event that says the Data acquisition UserTask has started!
  // if (zaf_event_distributor_enqueue_app_event(EVENT_APP_USERTASK_UART_RX_DATA_READY))
  // {
  //   DebugPrintf("UARTRxTask: Ready event is send to main app!\n");
  // }

  executeUARTRxTask();
}

NO_RETURN void
UARTDataHndlTask(void* pUserTaskParam)
{
  const SApplicationHandles* pAppHandles = (SApplicationHandles*)pUserTaskParam;
  UNUSED(pAppHandles);  // Suppose to be NULL anyway in this example app

  uart_data_hndlr_task_power_lock = zpal_pm_register(ZPAL_PM_TYPE_USE_RADIO);

  // Generate event that says the Data acquisition UserTask has started!
//  if (zaf_event_distributor_enqueue_app_event(EVENT_APP_USERTASK_UART_DATA_HNDL_READY))
//  {
//     DebugPrintf("UARTDataHndlTask: Ready event is send to main app!\n");
//  }
  
  executeUARTDataHndlTask();
}

NO_RETURN void
UARTDataProcTask(void* pUserTaskParam)
{

  const SApplicationHandles* pAppHandles = (SApplicationHandles*)pUserTaskParam;
  UNUSED(pAppHandles);  // Suppose to be NULL anyway in this example app

  uart_data_proc_task_power_lock = zpal_pm_register(ZPAL_PM_TYPE_USE_RADIO);

  // Generate event that says the Data acquisition UserTask has started!
  // if (zaf_event_distributor_enqueue_app_event(EVENT_APP_USERTASK_UART_DATA_PROC_READY))
  // {
  //   DebugPrintf("UARTDataProcTask: Ready event is send to main app!\n");
  // }

  executeUARTDataProcTask();

}


void uart_handler_init(void)
{

  ReturnCode_t xReturned;
  exp_iostream = sl_iostream_get_handle("exp");
  //sl_iostream_uart_set_read_block((sl_iostream_uart_t*)exp_iostream, false);
  bool status = false;

  /**** Created UART TX mutex ******/
  UartTxMutex = xSemaphoreCreateMutex();
  if (UartTxMutex != NULL)
  {
    #ifdef DEBUGPRINT
    DebugPrintf("UartTxMutex created \n");
    #endif
  }

  /******* Created UART QUEUE *******/
  status = uart_init_queue();
  if (true == status)
  {
    #ifdef DEBUGPRINT
    DebugPrintf("UART  queues created \n");
    #endif
    status = true;
  }
  else
  {
    #ifdef DEBUGPRINT
    DebugPrintf("UART  queues not created \n");
    #endif
    status = false;
  }
  /******* end Created UART QUEUE *******/

  /******** uart rx task creating **********/
  ZW_UserTask_Buffer_t RxTaskBuffer;
  RxTaskBuffer.taskBuffer = &UARTRxTaskBuffer;
  RxTaskBuffer.stackBuffer = UARTRxStackBuffer;
  RxTaskBuffer.stackBufferLength = UART_HNDLR_RX_TASK_STACK_SIZE;

  // Create the task setting-structure!
  ZW_UserTask_t rx_task;
  rx_task.pTaskFunc = (TaskFunction_t)UARTRxTask;
  rx_task.pTaskName = "UART_rx_data";
  rx_task.pUserTaskParam = NULL;  // We pass nothing here, as the EventHelper is already initialized and can be used for task IPC!
  rx_task.priority = USERTASK_PRIORITY_NORMAL;  
  rx_task.taskBuffer = &RxTaskBuffer;


  // Create the UART RX task!
  xReturned = ZW_UserTask_CreateTask(&rx_task, &m_xUARTRxTask);
  if( xReturned == Code_Success )
  {
    #ifdef DEBUGPRINT
    DebugPrintf("uart_rx_task created \n");
    #endif
  }
  else
  {
    #ifdef DEBUGPRINT
    DebugPrintf("uart_rx_task not created \n");
    #endif
  }
  /******** end uart rx task creating **********/

  /********* data handler task creating ********/
  ZW_UserTask_Buffer_t hndlrTaskBuffer;
  hndlrTaskBuffer.taskBuffer = &UARTDataHndlrTaskBuffer;
  hndlrTaskBuffer.stackBuffer = UARTDataHndlrStackBuffer;
  hndlrTaskBuffer.stackBufferLength = UART_HNDLR_DATA_HNDLR_TASK_STACK_SIZE;

  // Create the task setting-structure!
  ZW_UserTask_t hndlr_task;
  hndlr_task.pTaskFunc = (TaskFunction_t)UARTDataHndlTask;
  hndlr_task.pTaskName = "UART_data_hndlr";
  hndlr_task.pUserTaskParam = NULL;  // We pass nothing here, as the EventHelper is already initialized and can be used for task IPC!
  hndlr_task.priority = USERTASK_PRIORITY_NORMAL;  
  hndlr_task.taskBuffer = &hndlrTaskBuffer;


  // Create the UART RX task!
  xReturned = ZW_UserTask_CreateTask(&hndlr_task, &m_xUARTDataHndlTask);
  if( xReturned == Code_Success )
  {
    #ifdef DEBUGPRINT
    DebugPrintf("uart_hndlr task created \n");
    #endif
  }
  else
  {
    #ifdef DEBUGPRINT
    DebugPrintf("uart_hndlr task not created \n");
    #endif
  }
  /********* end data handler task creating ********/

  /********* data processing task creating ********/
  ZW_UserTask_Buffer_t ProcTaskBuffer;
  ProcTaskBuffer.taskBuffer = &UARTDataProcTaskBuffer;
  ProcTaskBuffer.stackBuffer = UARTDataProcStackBuffer;
  ProcTaskBuffer.stackBufferLength = UART_HNDLR_DATA_PROC_TASK_STACK_SIZE;

  // Create the task setting-structure!
  ZW_UserTask_t proc_task;
  proc_task.pTaskFunc = (TaskFunction_t)UARTDataProcTask;
  proc_task.pTaskName = "UART_data_proc";
  proc_task.pUserTaskParam = NULL;  // We pass nothing here, as the EventHelper is already initialized and can be used for task IPC!
  proc_task.priority = USERTASK_PRIORITY_NORMAL;  
  proc_task.taskBuffer = &ProcTaskBuffer;


  // Create the UART RX task!
  xReturned = ZW_UserTask_CreateTask(&proc_task, &m_xUARTDataProcTask);
  if( xReturned == Code_Success )
  {
    #ifdef DEBUGPRINT
    DebugPrintf("uart_proc task created \n");
    #endif
  }
  else
  {
    #ifdef DEBUGPRINT
    DebugPrintf("uart_proc task not created \n");
    #endif
  }
  /********* end data processing task creating ********/

  uart_ipc_lock = zpal_pm_register(ZPAL_PM_TYPE_USE_RADIO);
  uart_resume_task();

}

void uart_suspend_task(void)
{
  #ifdef DEBUGPRINT
  DebugPrintf("uart_hndlr task suspended \n");
  #endif
  is_task_resumed = false;
  vTaskSuspend(m_xUARTDataProcTask);
  vTaskSuspend(m_xUARTDataHndlTask);
  vTaskSuspend(m_xUARTRxTask);
  zpal_pm_cancel(uart_ipc_lock);
}

void uart_resume_task(void)
{
  zpal_pm_stay_awake(uart_ipc_lock, UART_HNDLR_WAKE_UP_TIME_MS);
  #ifdef DEBUGPRINT
  DebugPrintf("uart_hndlr task resume \n");
  #endif
  //vTaskResume(m_xUARTDataProcTask);
  //vTaskResume(m_xUARTDataHndlTask);
  //vTaskResume(m_xUARTRxTask);

}

void uart_resume_task_from_z_wave(void)
{
#if UART_USE_WAKE_UP_FOR_TIMING == 1
  zpal_pm_stay_awake(uart_ipc_lock, UART_HNDLR_WAKE_UP_TIME_MS);  
#elif
  zpal_pm_stay_awake(uart_ipc_lock, 0);
#endif

#ifdef DEBUGPRINT
  DebugPrintf("uart_hndlr task resume from z-wave \n");
#endif

#if UART_USE_TRACKING_TASK_STATE == 1
  if (false == is_task_resumed)
  {
#endif
    is_task_resumed = true;
    //vTaskResume(m_xUARTDataProcTask);
    //vTaskResume(m_xUARTDataHndlTask);
    //vTaskResume(m_xUARTRxTask);
#if UART_USE_TRACKING_TASK_STATE == 1
  }
#endif  
}

void uart_suspend_task_from_z_wave(void)
{
  #ifdef DEBUGPRINT
  DebugPrintf("uart_hndlr task suspended from zvave \n");
  #endif
  is_task_resumed = false;
  //vTaskSuspend(m_xUARTDataProcTask);
  //vTaskSuspend(m_xUARTDataHndlTask);
  //vTaskSuspend(m_xUARTRxTask);
  zpal_pm_cancel(uart_ipc_lock);
}

void uart_mngr_process_rx_command(void)
{
  BaseType_t ret;
  uart_command_data_t data_from_s_to_z = {0};

  ret = xQueueReceive(UARTSendToZwaveDataQueue, &data_from_s_to_z, 50);
  if (ret == pdPASS)
  {
    if (data_from_s_to_z.packet_type == UART_REQUEST_PACKET)
    {
      #ifdef DEBUGPRINT
      DebugPrintf("Receive request packet from S \n");
      #endif
      if (true == uart_data_from_s_parser(&data_from_s_to_z))
      {
        //send responce
        // uart_send_responce_data_frame(data_from_s_to_z);
        memset(&data_from_s_to_z, 0, sizeof(uart_command_data_t));
        //data_proc_current_state = UART_DATA_PROC_SEND_RESP;
      }
    }
  }
}

bool uart_set_data_to_queue_from_z_to_s(uart_z_data_t data)
{
  bool status = false;
  BaseType_t ret;

  uart_resume_task_from_z_wave();
  ret = xQueueSendToFront(UARTSendFromZwaveDataQueue, &data, 50);
  //ret = xQueueSend(UARTSendFromZwaveDataQueue, &data, 1);
  if (ret == pdFAIL) 
  {
    DPRINT("Failed to set data from z_wave to queue\n");
  }
  else
  {
    status = true;
  }
  return status;
}

bool uart_set_to_back_data_to_queue_from_z_to_s(uart_z_data_t data)
{
  bool status = false;
  BaseType_t ret;

  //ret = xQueueSendToFront(UARTSendFromZwaveDataQueue, &data, 1);
  //xQueueSendToFrontFromISR
  //xQueueSendFromISR
  ret = xQueueSend(UARTSendFromZwaveDataQueue, &data, 50);
  if (ret == pdFAIL)
  {
    DPRINT("Failed to set data from z_wave to queue\n");
  }
  else
  {
    status = true;
  }
     return status;
}

bool uart_mngr_permission_to_set_data_frame(void)
{
  bool status = false;
  uint8_t free_space = 0;

  //xSemaphoreTake(UartTxMutex, portMAX_DELAY);
  free_space = uxQueueSpacesAvailable(UARTSendFromZwaveDataQueue);

  #ifdef DEBUGPRINT
  DebugPrintf("UART TX queue free space: %d\n", free_space);
  #endif

  if (0 < free_space)
  {
    status = true;
  }
  
  //xSemaphoreGive(UartTxMutex);
  return status;
}

bool uart_mngr_set_ota_data_frame(uart_z_data_t data)
{
  bool status = false;

  status = uart_set_to_back_data_to_queue_from_z_to_s(data);

  return status;
}

void uart_mngr_start_tx(void)
{
  GPIO_PinOutToggle(UART_MNGR_INT_PORT, UART_MNGR_INT_PIN);
  vTaskDelay(pdMS_TO_TICKS(3));
  //GPIO_PinOutToggle(UART_MNGR_INT_PORT, UART_MNGR_INT_PIN);
}

void uart_mngr_end_tx(void)
{
  //vTaskDelay(pdMS_TO_TICKS(2));
  GPIO_PinOutToggle(UART_MNGR_INT_PORT, UART_MNGR_INT_PIN);
  //GPIO_PinOutToggle(UART_MNGR_INT_PORT, UART_MNGR_INT_PIN);
}

SemaphoreHandle_t *uart_hndlr_get_mutex(void)
{
  return &UartTxMutex;
}
