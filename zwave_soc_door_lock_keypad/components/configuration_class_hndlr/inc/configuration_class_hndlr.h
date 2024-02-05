/*
 * configuration_class_hndlr.h
 *
 */

#ifndef COMPONENTS_CONFIGURATION_CLASS_HNDLR_INC_CONFIGURATION_CLASS_HNDLR_H_
#define COMPONENTS_CONFIGURATION_CLASS_HNDLR_INC_CONFIGURATION_CLASS_HNDLR_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "ZAF_types.h"

bool configuration_class_set_configuration(uint8_t *command_data);
void set_rx_opt(RECEIVE_OPTIONS_TYPE_EX *pRxOpt);

#endif /* COMPONENTS_CONFIGURATION_CLASS_HNDLR_INC_CONFIGURATION_CLASS_HNDLR_H_ */
