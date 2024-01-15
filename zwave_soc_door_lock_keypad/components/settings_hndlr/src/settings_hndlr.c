/*
 * settings_hndlr.c
 *
 */

#include "settings_hndlr.h"
#include "ev_man.h"
#include <app_hw.h>
#include <board.h>
#include <ADC.h>
#include <events.h>
#include <Assert.h>
#include <zaf_event_distributor_soc.h>
//#define DEBUGPRINT
#include <DebugPrint.h>
#include <CC_Battery.h>
#include "CC_DoorLock.h"
#include "CC_UserCode.h"
#include "cc_user_code_config.h"
#include "AppTimer.h"
 

void settings_set_learn_mode(bool is_called_from_isr)
{
  uint8_t app_event = EVENT_EMPTY;

  app_event = EVENT_SYSTEM_LEARNMODE_TOGGLE;

  if (app_event != EVENT_EMPTY)
  {
    if (is_called_from_isr)
    {
      zaf_event_distributor_enqueue_app_event_from_isr(app_event);
    }
    else
    {
      zaf_event_distributor_enqueue_app_event(app_event);
    }
  }
}


void settings_set_system_reset_mode(bool is_called_from_isr)
{
  uint8_t app_event = EVENT_EMPTY;

  app_event = EVENT_SYSTEM_RESET;

  if (app_event != EVENT_EMPTY)
  {
    if (is_called_from_isr)
    {
      zaf_event_distributor_enqueue_app_event_from_isr(app_event);
    }
    else
    {
      zaf_event_distributor_enqueue_app_event(app_event);
    }
  }
}

bool setting_hndrl_test(uint8_t * notifications)
{
  bool status = false;

  if (strstr((const char*)notifications, "\r\n"))
    {
      if (strstr((const char*)notifications, "smart"))
      {
        settings_set_learn_mode(false);
        DebugPrintf("SYS reset \n");
        status = true;
      }
      else if (strstr((const char*)notifications, "reset"))
      {
        settings_set_system_reset_mode(false);
        DebugPrintf("SYS reset all\n");
        status = true;
      }
    }
  return status;
}

