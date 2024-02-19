#include "em_device.h"
#include "em_leuart.h"
#include "sl_iostream_uart.h"
#include "sl_iostream_leuart.h"

// Include instance config 
 #include "sl_iostream_leuart_exp_config.h"

// MACROs for generating name and IRQ handler function  
#define IOSTREAM_LEUART_CONCAT_PASTER(first, second, third)        first ##  second ## third
 

#define SL_IOSTREAM_LEUART_IRQ_NUMBER(periph_nbr)        IOSTREAM_LEUART_CONCAT_PASTER(LEUART, periph_nbr, _IRQn)        
#define SL_IOSTREAM_LEUART_CLOCK_REF(periph_nbr)         IOSTREAM_LEUART_CONCAT_PASTER(cmuClock_, LEUART, periph_nbr)       
#define SL_IOSTREAM_LEUART_IRQ_HANDLER(periph_nbr)       IOSTREAM_LEUART_CONCAT_PASTER(LEUART, periph_nbr, _IRQHandler)  
#define SL_IOSTREAM_LEUART_RX_DMA_SIGNAL(periph_nbr)     IOSTREAM_LEUART_CONCAT_PASTER(dmadrvPeripheralSignal_LEUART, periph_nbr, _RXDATAV)  

#if defined(SL_CATALOG_POWER_MANAGER_PRESENT)
// EM Events
#define SLEEP_EM_EVENT_MASK      (SL_POWER_MANAGER_EVENT_TRANSITION_LEAVING_EM0)
static void events_handler(sl_power_manager_em_t from,
                           sl_power_manager_em_t to);
static sl_power_manager_em_transition_event_info_t events_info =
{
  .event_mask = SLEEP_EM_EVENT_MASK,
  .on_event = events_handler,
};
static sl_power_manager_em_transition_event_handle_t events_handle;
#endif // SL_CATALOG_POWER_MANAGER_PRESENT


sl_status_t sl_iostream_leuart_init_exp(void);


// Instance(s) handle and context variable 
static sl_iostream_uart_t sl_iostream_exp;
sl_iostream_t *sl_iostream_exp_handle = &sl_iostream_exp.stream;
sl_iostream_uart_t *sl_iostream_uart_exp_handle = &sl_iostream_exp;
static sl_iostream_leuart_context_t  context_exp;
static uint8_t  rx_buffer_exp[SL_IOSTREAM_LEUART_EXP_RX_BUFFER_SIZE];
sl_iostream_instance_info_t sl_iostream_instance_exp_info = {
  .handle = &sl_iostream_exp.stream,
  .name = "exp",
  .type = SL_IOSTREAM_TYPE_UART,
  .periph_id = SL_IOSTREAM_LEUART_EXP_PERIPHERAL_NO,
  .init = sl_iostream_leuart_init_exp,
};



sl_status_t sl_iostream_leuart_init_exp(void)
{
  sl_status_t status;
  LEUART_Init_TypeDef init_exp = LEUART_INIT_DEFAULT;
  init_exp.baudrate = SL_IOSTREAM_LEUART_EXP_BAUDRATE;
  init_exp.parity = SL_IOSTREAM_LEUART_EXP_PARITY;
  init_exp.stopbits = SL_IOSTREAM_LEUART_EXP_STOP_BITS;
  sl_iostream_leuart_config_t config_exp = { 
    .leuart = SL_IOSTREAM_LEUART_EXP_PERIPHERAL,
    .clock = SL_IOSTREAM_LEUART_CLOCK_REF(SL_IOSTREAM_LEUART_EXP_PERIPHERAL_NO),
    .tx_port = SL_IOSTREAM_LEUART_EXP_TX_PORT,
    .tx_pin = SL_IOSTREAM_LEUART_EXP_TX_PIN,
    .rx_port = SL_IOSTREAM_LEUART_EXP_RX_PORT,
    .rx_pin = SL_IOSTREAM_LEUART_EXP_RX_PIN,
#if defined(LEUART_ROUTEPEN_RXPEN)
    .tx_location = SL_IOSTREAM_LEUART_EXP_TX_LOC,
    .rx_location = SL_IOSTREAM_LEUART_EXP_RX_LOC,
#else
    .location = SL_IOSTREAM_LEUART_EXP_ROUTE_LOC,
#endif
  };

  sl_iostream_dma_config_t dma_config_exp = {.src = (uint8_t *)&SL_IOSTREAM_LEUART_EXP_PERIPHERAL->RXDATA,
                                                        .peripheral_signal = SL_IOSTREAM_LEUART_RX_DMA_SIGNAL(SL_IOSTREAM_LEUART_EXP_PERIPHERAL_NO)};


  sl_iostream_uart_config_t uart_config_exp = {
    .dma_cfg = dma_config_exp,
    .rx_buffer = rx_buffer_exp,
    .rx_buffer_length = SL_IOSTREAM_LEUART_EXP_RX_BUFFER_SIZE,
    .tx_irq_number = SL_IOSTREAM_LEUART_IRQ_NUMBER(SL_IOSTREAM_LEUART_EXP_PERIPHERAL_NO),
    .rx_irq_number = SL_IOSTREAM_LEUART_IRQ_NUMBER(SL_IOSTREAM_LEUART_EXP_PERIPHERAL_NO),
    .lf_to_crlf = SL_IOSTREAM_LEUART_EXP_CONVERT_BY_DEFAULT_LF_TO_CRLF,
    .rx_when_sleeping = SL_IOSTREAM_LEUART_EXP_RESTRICT_ENERGY_MODE_TO_ALLOW_RECEPTION
  };
  uart_config_exp.sw_flow_control = SL_IOSTREAM_LEUART_EXP_FLOW_CONTROL_TYPE == uartFlowControlSoftware;
  // Instantiate leuart instance
  status = sl_iostream_leuart_init(&sl_iostream_exp,
                                   &uart_config_exp,
                                   &init_exp,
                                   &config_exp,
                                   &context_exp);
  EFM_ASSERT(status == SL_STATUS_OK);

  

  return status;
}



void sl_iostream_leuart_init_instances(void)
{
  #if defined(SL_CATALOG_POWER_MANAGER_PRESENT)
  // Enable power manager notifications
  sl_power_manager_subscribe_em_transition_event(&events_handle, &events_info);
  #endif
  // Instantiate leuart instance(s) 
  
  sl_iostream_leuart_init_exp();
  
}

 
// EXP IRQ Handler
void SL_IOSTREAM_LEUART_IRQ_HANDLER(SL_IOSTREAM_LEUART_EXP_PERIPHERAL_NO)(void)
{
  sl_iostream_leuart_irq_handler(&sl_iostream_exp);
}

#if defined(SL_CATALOG_POWER_MANAGER_PRESENT)
#if !defined(SL_CATALOG_KERNEL_PRESENT)
 
sl_power_manager_on_isr_exit_t sl_iostream_leuart_exp_sleep_on_isr_exit(void)
{
  return sl_iostream_uart_sleep_on_isr_exit(&sl_iostream_exp);
}
#endif // SL_CATALOG_KERNEL_PRESENT

static void events_handler(sl_power_manager_em_t from,
                           sl_power_manager_em_t to)
{
  (void) from;
  if (to < SL_POWER_MANAGER_EM3){
    // Only prepare for wakeup from EM2 or less, since LEUART doesn't run in EM3
     
    if (sl_iostream_uart_exp_handle->stream.context != NULL) {
      sl_iostream_uart_prepare_for_sleep(sl_iostream_uart_exp_handle);
    }
    
  }
  
}
#endif // SL_CATALOG_POWER_MANAGER_PRESENT
