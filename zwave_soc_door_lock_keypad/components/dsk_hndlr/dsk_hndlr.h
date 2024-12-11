/*
 * dsk_hndlr.h
 *
 */

#ifndef COMPONENTS_DSK_HNDLR_DSK_HNDLR_H_
#define COMPONENTS_DSK_HNDLR_DSK_HNDLR_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define addr (char *)0x0FE043CC
void dsk_hndlr_get_key(uint8_t *output);
void dsk_hndlr_get_fw_ver(uint8_t *output);

#endif /* COMPONENTS_DSK_HNDLR_DSK_HNDLR_H_ */
