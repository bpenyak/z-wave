/***************************************************************************//**
 * @file main.c
 * @brief main() function.
 *******************************************************************************
 * # License
 * <b>Copyright 2021 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * The licensor of this software is Silicon Laboratories Inc. Your use of this
 * software is governed by the terms of Silicon Labs Master Software License
 * Agreement (MSLA) available at
 * www.silabs.com/about-us/legal/master-software-license-agreement. This
 * software is distributed to you in Source Code format and is governed by the
 * sections of the MSLA applicable to Source Code.
 *
 ******************************************************************************/
#include "sl_component_catalog.h"
#include "sl_system_init.h"
#include "sl_system_kernel.h"
#include "uart_handler.h"
#include "FreeRTOSConfig.h"

/**
 * @brief User defined assertion call. This function is plugged into configASSERT.
 * See FreeRTOSConfig.h to define configASSERT to something different.
 */
void vAssertCalled( const char * pcFile, uint32_t ulLine )
 {
    /* FIX ME. If necessary, update to applicable assertion routine actions. */
    //    const uint32_t ulLongSleep = 1000UL;
    //    volatile uint32_t ulBlockVariable = 0UL;
    volatile char *pcFileName = (volatile char *)pcFile;
    volatile int ulLineNumber = ulLine;
    (void)pcFileName;
    (void)ulLineNumber;
    #ifdef DEBUGPRINT
    DebugPrintf("vAssertCalled %s, %d\r\n", pcFile, ulLine);
    #endif
    /* Setting ulBlockVariable to a non-zero value in the debugger will allow
     * this function to be exited. */
    zpal_reboot();
        for (;;)
        {

        }
 }

int main(void)
{
  // Initialize Silicon Labs device, system, service(s) and protocol stack(s).
  // Note that processing task(s) will be created by this call.
  sl_system_init();

  // Start the kernel. Task(s) created in app_init() will start running.
  sl_system_kernel_start();
}
