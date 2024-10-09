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

static uint16_t currentYear = 2024;
static uint8_t currentMonth = 0;
static uint8_t currentDay = 0;

static uint8_t currentH = 0;
static uint8_t currentMin = 0;
static uint8_t currentS = 0;

static zaf_tx_options_t tx_options_temp;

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
        status = RECEIVED_FRAME_STATUS_CANCEL;
        break;

    case DATE_REPORT_V2:
        currentYear = (input->frame->ZW_DateReportV2Frame.year1 << 8) | input->frame->ZW_DateReportV2Frame.year2;
        currentMonth = input->frame->ZW_DateReportV2Frame.month;
        currentDay = input->frame->ZW_DateReportV2Frame.day;
        break;

    case TIME_REPORT_V2:
        currentH = input->frame->ZW_TimeReportV2Frame.properties1 & TIME_REPORT_PROPERTIES1_HOUR_LOCAL_TIME_MASK;
        currentMin = input->frame->ZW_TimeReportV2Frame.minuteLocalTime;
        currentS = input->frame->ZW_TimeReportV2Frame.secondLocalTime;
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

void cc_time_report_time(void)
{
  ZW_APPLICATION_TX_BUFFER output;
  output.ZW_TimeReportV2Frame.cmdClass = COMMAND_CLASS_TIME_V2;
  output.ZW_TimeReportV2Frame.cmd = TIME_REPORT_V2;

  output.ZW_TimeReportV2Frame.properties1 = 1;
  output.ZW_TimeReportV2Frame.minuteLocalTime = 2;
  output.ZW_TimeReportV2Frame.secondLocalTime = 3;

  send_report_to_controller(&output, sizeof(output.ZW_TimeReportV2Frame));
}

void cc_time_report_date(void)
{
  ZW_APPLICATION_TX_BUFFER output;
  output.ZW_DateReportV2Frame.cmdClass = COMMAND_CLASS_TIME_V2;
  output.ZW_DateReportV2Frame.cmd = DATE_REPORT_V2;

  output.ZW_DateReportV2Frame.year1 = (uint8_t)(currentYear & 0xFF);
  output.ZW_DateReportV2Frame.year2 = (uint8_t)(currentYear >> 8);
  output.ZW_DateReportV2Frame.month = 1;
  output.ZW_DateReportV2Frame.day = 2;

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




