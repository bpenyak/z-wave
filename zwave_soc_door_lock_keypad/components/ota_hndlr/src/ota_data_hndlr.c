/*
 * ota_data_hndlr.c
 *
 */
#include "ota_data_hndlr.h"
#include "uart_handler.h"
#include "sl_iostream.h"
#include "ota_util.h"
#include "zpal_watchdog.h"
#include "sl_iostream_handles.h"
#include "em_letimer.h"
#include "zaf_transport_tx.h"

#define OTA_START_FRAME_LEN 2
#define OTA_EXECUTION_HEADER_FRAME 3

static uint16_t frame_number_counter = 1;
static uint8_t frame_data_bufer[MAX_PAYLOAD_DATA_LEN];
static uint8_t frame_data_buffer_size_counter = 0;
static bool ota_status = false;

static void set_ota_status(bool status)
{
  ota_status = status;
}

static void ota_data_transmit_packet(uint8_t *pData, uint8_t size)
{
#if IPC_PRESENT == 0
  uint8_t full_size = size + UART_DATA_HEAD_LEN;
  uart_resume_task_from_z_wave();
  uint8_t databufarray[UART_DATA_FRAME_LEN_MAX];
  databufarray[UART_DATA_COMMAND_POS] = UART_CMD_FROM_Z_TO_S_OTA_PACKET_SET;
  databufarray[UART_DATA_COMMAND_TYPE_POS] = UART_REQUEST_PACKET;
  databufarray[UART_DATA_LEN_POSITION] = full_size;
  memcpy(&(databufarray[UART_DATA_POSITION]), pData, size);  
  databufarray[UART_DATA_CRC_POSITION] = uart_frame_crc_calculator(databufarray,full_size);

  LETIMER_CounterSet(LETIMER0,OTA_TIMEOUT_IN_SECONDS);
  uart_mngr_start_tx();
  sl_iostream_write(sl_iostream_get_handle("exp"),databufarray, full_size);  
  uart_mngr_end_tx();
#else
  uint8_t full_size = size;
  uart_z_data_t databuf = {0};

  databuf.command = UART_CMD_FROM_Z_TO_S_OTA_PACKET_SET;
  databuf.z_wave_module = Z_WAWE_OTA_MODULE;
  databuf.command_data_len = full_size;
  memcpy(databuf.command_data, pData, size);
  uart_resume_task();
  if (uart_mngr_permission_to_set_data_frame())
  {
    uart_mngr_set_ota_data_frame(databuf);
  }
  else
  {

    do
    {
      vTaskDelay(pdMS_TO_TICKS(1000));
    } while (!uart_mngr_permission_to_set_data_frame());
    uart_mngr_set_ota_data_frame(databuf);
  }
#endif
}

void ota_data_send_start(uint8_t target)
{

  ota_start_hndlr_data_t start_frame = {0};
  start_frame.cmd = OTA_START;
  start_frame.target_number = target;
#ifdef DEBUGPRINT
  DebugPrintf("OTA TARGET %d\n", target);
#endif
  ota_data_transmit_packet((uint8_t *)(&start_frame), OTA_START_FRAME_LEN);

  if (target != 0)
  {
    set_ota_status(true);
    uart_suspend_for_ota();
  }
  else
  {
#ifdef DEBUGPRINT
    DebugPrintf("Timer counter Stop\n");
#endif
    LETIMER_Enable(LETIMER0, false);
    set_ota_status(false);
  }
}

void ota_data_send_executing(void)
{
  uint16_t size = frame_data_buffer_size_counter;
  frame_data_buffer_size_counter = 0;
  ota_executing_hndlr_data_t execution_frame = {0};
  execution_frame.cmd = OTA_EXECUTING;
  execution_frame.frame_number[0] = frame_number_counter >> 8;
  execution_frame.frame_number[1] = frame_number_counter;
  memcpy(execution_frame.data, frame_data_bufer, size);
  memset(frame_data_bufer, 0, MAX_PAYLOAD_DATA_LEN);
  ota_data_transmit_packet((uint8_t *)(&execution_frame), size + OTA_EXECUTION_HEADER_FRAME);
}

void ota_data_send_end(ota_cmd_result_t error_code)
{  
  ota_status_set(false);
  if (error_code == OTA_OK)
  {
    if (frame_data_buffer_size_counter != 0)
    {
      if(frame_data_buffer_size_counter != 0)
        {
          ota_data_send_executing();
          #ifdef DEBUGPRINT
          DebugPrintf("Last packet sended\n");
          #endif
        }
      ota_end_hndlr_data_t end_frame = {0};
      end_frame.cmd = OTA_END;
      end_frame.error_class = error_code;
      volatile int counter = 0;
      while(1)
      {
        if(get_ota_work_status())
        {

        }
        if(counter > 1000000)
        {
          break;
        }
        ++counter;
      }
      ota_data_transmit_packet((uint8_t*)(&end_frame), OTA_START_FRAME_LEN);
      frame_number_counter = 1;
      frame_data_buffer_size_counter = 0;
      memset(frame_data_bufer,0,MAX_PAYLOAD_DATA_LEN);
      #ifdef DEBUGPRINT
      DebugPrintf("SET OTA FLAG STOP\n");
      #endif
      set_ota_status(false);
      #ifdef DEBUGPRINT
      DebugPrintf("RESET TIMER STOP\r\n");
      #endif
      LETIMER_Enable(LETIMER0, false);
      ota_nvm_save_status(OTA_PROCESS_SUCCESS);
    }
    else if(error_code == OTA_ERROR)
    { 
      uint8_t databufarray [UART_DATA_FRAME_LEN_MAX];
      ota_end_hndlr_data_t end_frame = {0};
      end_frame.cmd = OTA_END;
      end_frame.error_class = error_code;
      // ota_data_transmit_packet((uint8_t*)(&end_frame), OTA_START_FRAME_LEN);
      frame_number_counter = 1;
      frame_data_buffer_size_counter = 0;
      memset(frame_data_bufer,0,MAX_PAYLOAD_DATA_LEN);
      databufarray[UART_DATA_COMMAND_POS] = UART_CMD_FROM_Z_TO_S_OTA_PACKET_SET;
      databufarray[UART_DATA_COMMAND_TYPE_POS] = UART_REQUEST_PACKET;
      databufarray[UART_DATA_LEN_POSITION] = OTA_START_FRAME_LEN + UART_DATA_HEAD_LEN;
      databufarray[UART_DATA_POSITION] = OTA_END;
      databufarray[UART_DATA_POSITION+1] = OTA_ERROR;
      databufarray[UART_DATA_CRC_POSITION] = uart_frame_crc_calculator(databufarray, OTA_START_FRAME_LEN + UART_DATA_HEAD_LEN);
      uart_mngr_start_tx();      
      sl_iostream_write(sl_iostream_get_handle("exp"),databufarray,  OTA_START_FRAME_LEN + UART_DATA_HEAD_LEN);
      uart_mngr_end_tx();
      set_ota_status(false);
      ota_nvm_save_status(OTA_PROCESS_SUCCESS);

    }
    ota_end_hndlr_data_t end_frame = {0};
    end_frame.cmd = OTA_END;
    end_frame.error_class = error_code;
    ota_data_transmit_packet((uint8_t *)(&end_frame), OTA_START_FRAME_LEN);
    frame_number_counter = 1;
    frame_data_buffer_size_counter = 0;
    memset(frame_data_bufer, 0, MAX_PAYLOAD_DATA_LEN);
#ifdef DEBUGPRINT
    DebugPrintf("SET OTA FLAG STOP\n");
#endif
    set_ota_status(false);
#ifdef DEBUGPRINT
    DebugPrintf("RESET TIMER STOP\r\n");
#endif
    LETIMER_Enable(LETIMER0, false);
    ota_nvm_save_status(OTA_PROCESS_SUCCESS);
  }
  else if (error_code == OTA_ERROR)
  {
    uint8_t databufarray[UART_DATA_FRAME_LEN_MAX];
    frame_number_counter = 1;
    frame_data_buffer_size_counter = 0;
    memset(frame_data_bufer, 0, MAX_PAYLOAD_DATA_LEN);
    databufarray[UART_DATA_COMMAND_POS] = UART_CMD_FROM_Z_TO_S_OTA_PACKET_SET;
    databufarray[UART_DATA_COMMAND_TYPE_POS] = UART_REQUEST_PACKET;
    databufarray[UART_DATA_LEN_POSITION] = OTA_START_FRAME_LEN + UART_DATA_HEAD_LEN;
    databufarray[UART_DATA_POSITION] = OTA_END;
    databufarray[UART_DATA_POSITION + 1] = OTA_ERROR;
    databufarray[UART_DATA_CRC_POSITION] = uart_frame_crc_calculator(databufarray, OTA_START_FRAME_LEN + UART_DATA_HEAD_LEN);
    uart_mngr_start_tx();
    sl_iostream_write(sl_iostream_get_handle("exp"), databufarray, OTA_START_FRAME_LEN + UART_DATA_HEAD_LEN);
    uart_mngr_end_tx();
    set_ota_status(false);
    ota_nvm_save_status(OTA_PROCESS_SUCCESS);
  }
    uart_resume_after_ota();
}

void ota_data_send_error_after_reboot(void)
{
  ota_end_hndlr_data_t end_frame = {0};
  end_frame.cmd = OTA_END;
  end_frame.error_class = OTA_ERROR;
  ota_data_transmit_packet((uint8_t *)(&end_frame), OTA_START_FRAME_LEN);
  set_ota_status(false);
  LETIMER_Enable(LETIMER0, false);
  ota_nvm_save_status(OTA_PROCESS_SUCCESS);
}

void ota_data_add(uint8_t *buf, uint8_t size)
{
  if ((frame_data_buffer_size_counter + size) > MAX_PAYLOAD_DATA_LEN)
  {
#ifdef DEBUGPRINT
    DebugPrintf("Ota trigger\n");
#endif
    ota_data_send_executing();
    frame_number_counter++;
    frame_data_buffer_size_counter = 0;
  }

  memcpy(&(frame_data_bufer[frame_data_buffer_size_counter]), buf, size);
  frame_data_buffer_size_counter += size;
}

bool get_ota_work_status(void)
{
  return ota_status;
}
