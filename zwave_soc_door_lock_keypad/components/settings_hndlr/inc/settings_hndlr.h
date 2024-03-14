/*
 * settings_hndlr.h
 *
 */

#ifndef COMPONENTS_SETTINGS_HNDLR_INC_SETTINGS_HNDLR_H_
#define COMPONENTS_SETTINGS_HNDLR_INC_SETTINGS_HNDLR_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define SETTINGS_HNDLR_COMMAND_POS 0
#define SETTINGS_HNDLR_COMMAND_SOFT_START 0x01
#define SETTINGS_HNDLR_COMMAND_DELETE_CONNECTION_INFO 0x02


bool setting_hndrl_test(uint8_t * notifications);
bool ipc_to_reset_device(uint8_t *data_from_s_to_z);

#endif /* COMPONENTS_SETTINGS_HNDLR_INC_SETTINGS_HNDLR_H_ */
