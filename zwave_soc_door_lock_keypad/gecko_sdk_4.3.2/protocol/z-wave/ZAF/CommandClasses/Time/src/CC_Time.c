/*
 * CC_Time.c
 *
 *  Created on: Oct 8, 2024
 *      Author: BohdanPeniak
 */

#include "CC_Time.h"
#include <ZAF_types.h>
#include <zaf_transport_tx.h>
#include "ZW_TransportEndpoint.h"
#include <misc.h>

#include "uart_handler_common_types.h"
#include "ipc_time_class_adapter.h"

static uint16_t currentYear = 0;
static uint8_t currentMonth = 0;
static uint8_t currentDay = 0;

static uint8_t currentH = 0;
static uint8_t currentMin = 0;
static uint8_t currentS = 0;

static zaf_tx_options_t tx_options_temp;
static uart_z_data_t conf_data ={0};

static void init_and_reset(void)
{
}

static uint8_t lifeline_reporting(ccc_pair_t * p_ccc_pair)
{
    p_ccc_pair->cmdClass = COMMAND_CLASS_TIME_V2;
    p_ccc_pair->cmd = TIME_VERSION_V2;
    return 1;
}

static received_frame_status_t
CC_Time_handler(
    cc_handler_input_t * input,
    cc_handler_output_t * output)
{

  UNUSED(output);
  received_frame_status_t status = RECEIVED_FRAME_STATUS_SUCCESS;

    switch (input->frame->ZW_Common.cmd)
    {
    case DATE_GET_V2:
        if(Check_not_legal_response_job(input->rx_options) == true)
        {
            return RECEIVED_FRAME_STATUS_FAIL;
        }
        zaf_transport_rx_to_tx_options(input->rx_options, &tx_options_temp);

        // output->frame->ZW_DateReportV2Frame.cmdClass = COMMAND_CLASS_TIME_V2;
        // output->frame->ZW_DateReportV2Frame.cmd = DATE_REPORT_V2;
        // output->frame->ZW_DateReportV2Frame.year1 = (uint8_t)(currentYear & 0xFF);
        // output->frame->ZW_DateReportV2Frame.year2 = (uint8_t)(currentYear >> 8);
        // output->frame->ZW_DateReportV2Frame.month = currentMonth;
        // output->frame->ZW_DateReportV2Frame.day = currentDay;

        // output->length = sizeof(ZW_DATE_REPORT_V2_FRAME);
        //TODO: sent report
        memset(&conf_data, 0, sizeof(uart_z_data_t));
        conf_data.z_wave_module = Z_WAWE_TIME_MODULE;
        conf_data.command = IPC_TIME_CLASS_DATE_GET;
        conf_data.command_data_len = IPC_TIME_CLASS_TO_STM_GET_LEN;
        #ifdef DEBUGPRINT
        DebugPrintf("TIME_DATE get is triggered \n");
        #endif

        conf_data.command_data[IPC_TIME_CLASS_TO_STM_GET_COMMAND_POS] = IPC_TIME_CLASS_TYPE_DATE;
        uart_set_data_to_queue_from_z_to_s(conf_data);
        status = RECEIVED_FRAME_STATUS_CANCEL;
        break;

    case TIME_GET_V2:
        if(Check_not_legal_response_job(input->rx_options) == true)
        {
            return RECEIVED_FRAME_STATUS_FAIL;
        }
        zaf_transport_rx_to_tx_options(input->rx_options, &tx_options_temp);
        //TODO: sent report

        // output->frame->ZW_TimeReportV2Frame.cmdClass = COMMAND_CLASS_TIME_V2;
        // output->frame->ZW_TimeReportV2Frame.cmd = TIME_REPORT_V2;
        // output->frame->ZW_TimeReportV2Frame.properties1 = currentH;
        // output->frame->ZW_TimeReportV2Frame.minuteLocalTime = currentMin;
        // output->frame->ZW_TimeReportV2Frame.secondLocalTime = currentS;

        // output->length = sizeof(ZW_TIME_REPORT_V2_FRAME);
        memset(&conf_data, 0, sizeof(uart_z_data_t));
        conf_data.z_wave_module = Z_WAWE_TIME_MODULE;
        conf_data.command = IPC_TIME_CLASS_TIME_GET;
        conf_data.command_data_len = IPC_TIME_CLASS_TO_STM_GET_LEN;
        #ifdef DEBUGPRINT
        DebugPrintf("TIME_TIME get is triggered \n");
        #endif

        conf_data.command_data[IPC_TIME_CLASS_TO_STM_GET_COMMAND_POS] = IPC_TIME_CLASS_TYPE_TIME;
        uart_set_data_to_queue_from_z_to_s(conf_data);
        status = RECEIVED_FRAME_STATUS_CANCEL;
        break;

    case DATE_REPORT_V2:
        // currentYear = (input->frame->ZW_DateReportV2Frame.year1 << 8) | input->frame->ZW_DateReportV2Frame.year2;
        // currentMonth = input->frame->ZW_DateReportV2Frame.month;
        // currentDay = input->frame->ZW_DateReportV2Frame.day;
                
        memset(&conf_data, 0, sizeof(uart_z_data_t));
        conf_data.z_wave_module = Z_WAWE_TIME_MODULE;
        conf_data.command = IPC_TIME_CLASS_DATE_REPORT;
        conf_data.command_data_len = IPC_TIME_CLASS_DATE_TIME_LEN;
        #ifdef DEBUGPRINT
        DebugPrintf("TIME_DATE report is triggered \n");
        #endif

        conf_data.command_data[IPC_TIME_CLASS_DATE_TIME_TYPE_POS] = IPC_TIME_CLASS_TYPE_DATE;
        conf_data.command_data[IPC_TIME_CLASS_DATE_YEAR_1_POS] = input->frame->ZW_DateReportV2Frame.year1;
        conf_data.command_data[IPC_TIME_CLASS_DATE_YEAR_2_POS] = input->frame->ZW_DateReportV2Frame.year2;
        conf_data.command_data[IPC_TIME_CLASS_DATE_MONTH_POS] = input->frame->ZW_DateReportV2Frame.month;
        conf_data.command_data[IPC_TIME_CLASS_DATE_DAY_POS] = input->frame->ZW_DateReportV2Frame.day;
        uart_set_data_to_queue_from_z_to_s(conf_data);
        break;

    case TIME_REPORT_V2:
        currentH = input->frame->ZW_TimeReportV2Frame.properties1 & TIME_REPORT_PROPERTIES1_HOUR_LOCAL_TIME_MASK;
        currentMin = input->frame->ZW_TimeReportV2Frame.minuteLocalTime;
        currentS = input->frame->ZW_TimeReportV2Frame.secondLocalTime;
        
        memset(&conf_data, 0, sizeof(uart_z_data_t));
        conf_data.z_wave_module = Z_WAWE_TIME_MODULE;
        conf_data.command = IPC_TIME_CLASS_TIME_REPORT;
        conf_data.command_data_len = IPC_TIME_CLASS_DATE_TIME_LEN;
        #ifdef DEBUGPRINT
        DebugPrintf("TIME_TIME report is triggered \n");
        #endif

        conf_data.command_data[IPC_TIME_CLASS_DATE_TIME_TYPE_POS] = IPC_TIME_CLASS_TYPE_TIME;
        conf_data.command_data[IPC_TIME_CLASS_TIME_HOUR] = input->frame->ZW_TimeReportV2Frame.properties1 & TIME_REPORT_PROPERTIES1_HOUR_LOCAL_TIME_MASK;;
        conf_data.command_data[IPC_TIME_CLASS_TIME_MINUTE] = input->frame->ZW_TimeReportV2Frame.minuteLocalTime;
        conf_data.command_data[IPC_TIME_CLASS_TIME_SEC] = input->frame->ZW_TimeReportV2Frame.secondLocalTime;
        conf_data.command_data[IPC_TIME_CLASS_TIME_NOT_USED] = 0x00;
        uart_set_data_to_queue_from_z_to_s(conf_data);
        break;
    default:
        status = RECEIVED_FRAME_STATUS_NO_SUPPORT;
        break;
    }
    return status;
}

static void send_report_to_controller(ZW_APPLICATION_TX_BUFFER *txBuff, int buffSize)
{
    zaf_transport_tx((uint8_t*) txBuff, buffSize, NULL, &tx_options_temp);
}

static void send_request_to_controller(ZW_APPLICATION_TX_BUFFER *txBuff, int buffSize)
{
    zaf_tx_options_t tx_options = {
        .dest_node_id = 1,
        .source_endpoint = 0,
        .dest_endpoint = 0,
        .tx_options = ZWAVE_PLUS_TX_OPTIONS,
        .security_key = GetHighestSecureLevel(ZAF_GetSecurityKeys()),
        .bit_addressing = false,
        .use_supervision = false
    };
    zaf_transport_tx((uint8_t*) txBuff, buffSize, NULL, &tx_options);
}

void cc_time_report_time(uint8_t *data)
{
  ZW_APPLICATION_TX_BUFFER output;
  output.ZW_TimeReportV2Frame.cmdClass = COMMAND_CLASS_TIME_V2;
  output.ZW_TimeReportV2Frame.cmd = TIME_REPORT_V2;

  output.ZW_TimeReportV2Frame.properties1     = data[IPC_TIME_CLASS_TIME_HOUR];
  output.ZW_TimeReportV2Frame.minuteLocalTime = data[IPC_TIME_CLASS_TIME_MINUTE];
  output.ZW_TimeReportV2Frame.secondLocalTime = data[IPC_TIME_CLASS_TIME_SEC];

  send_report_to_controller(&output, sizeof(output.ZW_TimeReportV2Frame));
}

void cc_time_report_date(uint8_t *data)
{
  ZW_APPLICATION_TX_BUFFER output;
  output.ZW_DateReportV2Frame.cmdClass = COMMAND_CLASS_TIME_V2;
  output.ZW_DateReportV2Frame.cmd = DATE_REPORT_V2;

  output.ZW_DateReportV2Frame.year1 = data[IPC_TIME_CLASS_DATE_YEAR_1_POS];
  output.ZW_DateReportV2Frame.year2 = data[IPC_TIME_CLASS_DATE_YEAR_2_POS];
  output.ZW_DateReportV2Frame.month = data[IPC_TIME_CLASS_DATE_MONTH_POS];
  output.ZW_DateReportV2Frame.day   = data[IPC_TIME_CLASS_DATE_DAY_POS];

  send_report_to_controller(&output, sizeof(output.ZW_DateReportV2Frame));
}

void cc_time_request_time()
{
    if(ZAF_GetNodeID())
    {
        ZW_APPLICATION_TX_BUFFER txBuff;
        memset(&txBuff, 0, sizeof(ZW_APPLICATION_TX_BUFFER));
        txBuff.ZW_TimeGetV2Frame.cmdClass = COMMAND_CLASS_TIME_V2;
        txBuff.ZW_TimeGetV2Frame.cmd = TIME_GET_V2;
        send_request_to_controller(&txBuff, sizeof(txBuff.ZW_TimeGetV2Frame));
    }
}

void cc_time_request_date()
{
    if(ZAF_GetNodeID())
    {
        ZW_APPLICATION_TX_BUFFER txBuff;
        memset(&txBuff, 0, sizeof(ZW_APPLICATION_TX_BUFFER));
        txBuff.ZW_DateGetV2Frame.cmdClass = COMMAND_CLASS_TIME_V2;
        txBuff.ZW_DateGetV2Frame.cmd = DATE_GET_V2;
        send_request_to_controller(&txBuff, sizeof(txBuff.ZW_DateGetV2Frame));
    }
}

REGISTER_CC_V5(COMMAND_CLASS_TIME_V2, TIME_VERSION_V2, CC_Time_handler, NULL, NULL, lifeline_reporting, 0, init_and_reset, init_and_reset);




