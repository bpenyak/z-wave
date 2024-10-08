/**
 * Z-Wave Certified Application Door Lock Key Pad
 *
 * @copyright 2018 Silicon Laboratories Inc.
 */

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "zw_config_rf.h"
#include "Assert.h"
#include "MfgTokens.h"
#define DEBUGPRINT
#include "DebugPrint.h"
#include "DebugPrintConfig.h"
#include "AppTimer.h"
#include "SwTimer.h"
#include "ZW_system_startup_api.h"
#include "CC_DoorLock.h"
#include "CC_Battery.h"
#include "zaf_config_security.h"
#include "ZAF_Common_helper.h"
#include "ZAF_Common_interface.h"
#include "ZAF_network_learn.h"
#include "events.h"
#include "zpal_watchdog.h"
#include "board_indicator.h"
#include "app_hw.h"
#include "ZAF_ApplicationEvents.h"
#include "zaf_event_distributor_soc.h"
#include "zpal_misc.h"
#include "zw_build_no.h"
#include "zaf_protocol_config.h"
#include "ipc_inclusion_data_adapter.h"
#include "ipc_ota_class_adapter.h"
#include "ota_data_hndlr.h"

#include "ota_util.h"
#include "events.h"
#include "em_letimer.h"
#include "em_cmu.h"
#ifdef DEBUGPRINT
#include "ZAF_PrintAppInfo.h"
#endif

#include "uart_handler.h"
#include "zw_version_config.h"
#include "ipc_time_class_adapter.h"

#ifdef DEBUGPRINT
static uint8_t m_aDebugPrintBuffer[96];
#endif

/* Interval for checking and reporting battery status (in minutes) */
#define PERIODIC_BATTERY_CHECKING_INTERVAL_MINUTES  1
#define DATE_GET_ONCE_INTERVAL_SEC                  30
#define TIME_GET_ONCE_INTERVAL_SEC                  30

static SSwTimer BatteryCheckTimer;
static SSwTimer DateTimeGetTimer;

void ApplicationTask(SApplicationHandles* pAppHandles);
void ZCB_BatteryCheckTimerCallback(SSwTimer *pTimer);
void ZCB_GetDateTimeCallback(SSwTimer *pTimer);

void letimer_init(void)
{
  CMU_CLOCK_SELECT_SET(LFA, ULFRCO);
  CMU_ClockEnable(cmuClock_HFLE, true);
  CMU_ClockPrescSet(cmuClock_LETIMER0, cmuClkDiv_4);
  CMU_ClockEnable(cmuClock_LETIMER0, true);
  LETIMER_IntEnable(LETIMER0, LETIMER_IF_COMP0);
  NVIC_SetPriority(LETIMER0_IRQn, (1 << __NVIC_PRIO_BITS) - 1);
  NVIC_EnableIRQ(LETIMER0_IRQn);
  LETIMER_Init_TypeDef letimerInit = LETIMER_INIT_DEFAULT;
  letimerInit.enable = false;
  letimerInit.repMode = letimerRepeatFree;
  LETIMER_IntEnable(LETIMER0, LETIMER_IF_UF);
  LETIMER_Init(LETIMER0, &letimerInit);
  LETIMER_CounterSet(LETIMER0,OTA_TIMEOUT_IN_SECONDS);
}
/**
 * @brief See description for function prototype in ZW_basis_api.h.
 */
ZW_APPLICATION_STATUS ApplicationInit(EResetReason_t eResetReason)
{
  SRadioConfig_t* RadioConfig;

  UNUSED(eResetReason);

  DPRINT("Enabling watchdog\n");
  zpal_enable_watchdog(true);

#ifdef DEBUGPRINT
  zpal_debug_init();
  DebugPrintConfig(m_aDebugPrintBuffer, sizeof(m_aDebugPrintBuffer), zpal_debug_output);
  DebugPrintf("ApplicationInit eResetReason = %d\n", eResetReason);
#endif

  RadioConfig = zaf_get_radio_config();

  // Read Rf region from MFG_ZWAVE_COUNTRY_FREQ
  zpal_radio_region_t regionMfg;
  ZW_GetMfgTokenDataCountryFreq((void*) &regionMfg);
  if (isRfRegionValid(regionMfg)) {
    RadioConfig->eRegion = regionMfg;
  } else {
    ZW_SetMfgTokenDataCountryRegion((void*) &RadioConfig->eRegion);
  }

  DPRINTF("Rf region: %d\n", RadioConfig->eRegion);

  /*************************************************************************************
   * CREATE USER TASKS  -  ZW_ApplicationRegisterTask() and ZW_UserTask_CreateTask()
   *************************************************************************************
   * Register the main APP task function.
   *
   * ATTENTION: This function is the only task that can call ZAF API functions!!!
   * Failure to follow guidelines will result in undefined behavior.
   *
   * Furthermore, this function is the only way to register Event Notification
   * Bit Numbers for associating to given event handlers.
   *
   * ZW_UserTask_CreateTask() can be used to create additional tasks.
   * @see zwave_soc_sensor_pir example for more info.
   *************************************************************************************/

  bool bWasTaskCreated = ZW_ApplicationRegisterTask(
                                                    ApplicationTask,
                                                    EAPPLICATIONEVENT_ZWRX,
                                                    EAPPLICATIONEVENT_ZWCOMMANDSTATUS,
                                                    zaf_get_protocol_config()
                                                    );
  ASSERT(bWasTaskCreated);

  uart_handler_init();
  DebugPrintf("VERSION: %d.%d\r\n", APP_VERSION, APP_REVISION);

  return(APPLICATION_RUNNING);

}

/**
 * A pointer to this function is passed to ZW_ApplicationRegisterTask() making it the FreeRTOS
 * application task.
 */
void
ApplicationTask(SApplicationHandles* pAppHandles)
{
  ZAF_Init(xTaskGetCurrentTaskHandle(), pAppHandles);

#ifdef DEBUGPRINT
  ZAF_PrintAppInfo();
#endif

  app_hw_init();

  /* Timer for periodic battery level checking */
  //AppTimerRegister(&BatteryCheckTimer, true, ZCB_BatteryCheckTimerCallback);
  //TimerStart(&BatteryCheckTimer, PERIODIC_BATTERY_CHECKING_INTERVAL_MINUTES * 60 * 1000);

  AppTimerRegister(&DateTimeGetTimer, true, ZCB_GetDateTimeCallback);
  if (EINCLUSIONSTATE_SECURE_INCLUDED == ZAF_GetInclusionState())
  {
    TimerStart(&DateTimeGetTimer, DATE_GET_ONCE_INTERVAL_SEC * 1000);
  }
  
  letimer_init();
  //UART_timer_init();
  vTaskDelay(pdMS_TO_TICKS(5000));
  if (true == zaf_event_distributor_enqueue_app_event(EVENT_APP_GET_FW_VERSION))
  {
    DebugPrintf("\r\n** Get FW event\r\n");
  }
  /* Enter SmartStart*/
  /* Protocol will commence SmartStart only if the node is NOT already included in the network */
  ZAF_setNetworkLearnMode(E_NETWORK_LEARN_MODE_INCLUSION_SMARTSTART);
  
  if (OTA_PROCESS_ERROR == ota_nvm_restore_status())
  {
    DebugPrintf("\r\n** Sent OTA err after reboot\r\n");
    if (true == zaf_event_distributor_enqueue_app_event(EVENT_APP_SENT_OTA_ERR))
    {
      DebugPrintf("\r\n** APP sent OTA error\r\n");
    }
  }

  // Wait for and process events

  DPRINT("DoorLockKeyPad Event processor Started\r\n");
  for (;;)
  {
    if (!zaf_event_distributor_distribute())
    {
      return;
    }
  }


}

/**
 * @brief The core state machine of this sample application.
 * @param event The event that triggered the call of zaf_event_distributor_app_event_manager.
 */
void
zaf_event_distributor_app_event_manager(const uint8_t event)
{
  DPRINTF("zaf_event_distributor_app_event_manager Ev: %d\r\n", event);

  switch (event) {
    case EVENT_APP_GET_DATE:
      if (EINCLUSIONSTATE_SECURE_INCLUDED == ZAF_GetInclusionState())
      {
        //TODO: sent get Date request
        request_date_from_base_station();
      }
      break;
    case EVENT_APP_GET_TIME:
      if (EINCLUSIONSTATE_SECURE_INCLUDED == ZAF_GetInclusionState())
      {
        //TODO: sent get Time request
        request_time_from_base_station();
      }
      break;
    case EVENT_APP_UART_RX_INT:
      // DebugPrintf("UART Wake Up by interrupt\r\n");
      // uart_resume_task();
      break;
    case EVENT_APP_PERIODIC_BATTERY_CHECK_TRIGGER:
      // DebugPrintf("\r\n** task wake up \r\n");
      /* Check the battery level and send a report to lifeline if required */
      //if (cc_battery_check_level_changed()) {
        //send_battery_level_report();
      //}
      break;
    case EVENT_APP_DOORHANDLE_ACTIVATED:
    {
      /* Outside door handle #1 activated? */
      //CC_DoorLock_SetOutsideDoorHandleState(DOOR_HANDLE_1);
      break;
    }
    case EVENT_APP_DOORHANDLE_DEACTIVATED:
    {
      /* Outside door handle #1 deactivated? */
      //CC_DoorLock_ClearOutsideDoorHandleState(DOOR_HANDLE_1);
      break;
    }

    case EVENT_APP_INCLUSION_END_EVT:
    {
      uart_z_data_t conf_data ={0};

      conf_data.z_wave_module = Z_WAWE_INCLUSION_MODULE;
      conf_data.command = IPC_INCLUSION_SET_CMD;
      conf_data.command_data_len = IPC_INCLUSION_DATA_LEN;
      conf_data.command_data[IPC_INCLUSION_DATA_POS] = ((uint8_t) ZAF_GetInclusionState()) + 1;
      uart_set_data_to_queue_from_z_to_s(conf_data);
      DebugPrintf("Inclusion end: %d\r\n",(uint8_t) ((uint8_t) ZAF_GetInclusionState()) + 1);
      if (EINCLUSIONSTATE_SECURE_INCLUDED == ZAF_GetInclusionState())
      {
        TimerStart(&DateTimeGetTimer, DATE_GET_ONCE_INTERVAL_SEC * 1000);
      }
      break;
    }
    case EVENT_APP_GET_FW_VERSION:
    {
      DebugPrintf("!!! GET VERSION \r\n");
      if (false == get_target_fw_version_set_status(TARGET_STM_VERSION_STAT_POS))
      {
        ipc_ota_request_fw_version(IPC_OTA_TARGET_1);
      }

      if (false == get_target_fw_version_set_status(TARGET_NXP_VERSION_STAT_POS))
      {
        ipc_ota_request_fw_version(IPC_OTA_TARGET_2);
      }
      break;
    }
    case EVENT_APP_PROCESS_UART_COMMAND:
    {
      //uart_mngr_process_rx_command();
      break;
    }
    case EVENT_APP_SENT_OTA_ERR:
    {
     DebugPrintf("!!! APP OTA status is false \r\n");
     ota_nvm_save_status(OTA_PROCESS_SUCCESS);
     //vTaskDelay(pdMS_TO_TICKS(6000));
     DebugPrintf("!!! APP OTA is terminated report to base station!!! \n");
     zaf_transport_resume();
     //vTaskDelay(pdMS_TO_TICKS(3000));
     cancel_ota_report();
     //vTaskDelay(pdMS_TO_TICKS(3000));
     zaf_transport_pause();
     DebugPrintf("!!! APP OTA is terminated after reboot!!! \n");
     //vTaskDelay(pdMS_TO_TICKS(3000));
     ota_data_send_error_after_reboot();
     zpal_reboot();
      break;
    }
    
    default:
      break;
  }
}

/**
 * @brief Timer function for periodic battery level checking
 * @param pTimer Timer object assigned to this function
 */
void
ZCB_BatteryCheckTimerCallback(SSwTimer *pTimer)
{
  UNUSED(pTimer);

  /* Send a battery level report to the lifeline  */
  if (false == zaf_event_distributor_enqueue_app_event(EVENT_APP_PERIODIC_BATTERY_CHECK_TRIGGER))
  {
    DPRINT("\r\n** Periodic battery checking trigger FAILED\r\n");
  }
}

void ZCB_GetDateTimeCallback(SSwTimer *pTimer)
{
  UNUSED(pTimer);

  static bool get_date = false;
  static bool get_time = false;
  /* Send a get date time to the lifeline  */
  if (false == get_date)
  {
    get_date = true;
    if (false == zaf_event_distributor_enqueue_app_event(EVENT_APP_GET_DATE))
    {
      DPRINT("\r\n** Get Date  command sent FAILED\r\n");
    }
    TimerStop(&DateTimeGetTimer);
    TimerStart(&DateTimeGetTimer, TIME_GET_ONCE_INTERVAL_SEC * 1000);

  }
  else if (false == get_time)
  {
    get_time = true;
    if (false == zaf_event_distributor_enqueue_app_event(EVENT_APP_GET_TIME))
    {
      DPRINT("\r\n** Get Time command sent FAILED\r\n");
    }
    TimerStop(&DateTimeGetTimer);
  }
}
