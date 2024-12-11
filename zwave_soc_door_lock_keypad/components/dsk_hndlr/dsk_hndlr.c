/*
 * dsk_hndlr.c
 *
 */

#include "dsk_hndlr.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "zw_version_config.h"

static void convert_dsk_to_uint8(const uint16_t *input, uint8_t *output) 
{
    for (int i = 0; i < 8; i++) 
    {
        uint16_t value = input[i];

        if (value < 10000) 
        {
            output[i * 5] = 0;
        } else 
        {
            output[i * 5] = value / 10000;
        }

        value %= 10000;
        output[i * 5 + 1] = value / 1000;
        value %= 1000;
        output[i * 5 + 2] = value / 100;
        value %= 100;
        output[i * 5 + 3] = value / 10;
        output[i * 5 + 4] = value % 10;
    }
}

static void convert_fw_ver_to_uint8(const uint8_t *input, uint8_t *output) 
{
    for (int i = 0; i < 2; i++) 
    {
        uint8_t value = input[i];
        output[i * 3] = value / 100;
        value %= 100;
        output[i * 3 + 1] = value / 10;
        value %= 10;
        output[i * 3 + 2] = value;
    }
}

static void read_and_convert_dsk(uint16_t *result) {

    char data[16];
    for (int i = 0; i < 16; i++) 
    {
        data[i] = *(addr + i);
    }


    for (int i = 0; i < 8; i++) 
    {
        result[i] = (uint16_t)((data[i * 2] << 8) | (data[i * 2 + 1] & 0xFF));
    }
}



static void read_and_convert_fw_ver(uint8_t *result) 
{
    result[0] = APP_VERSION;
    result[1] = APP_REVISION;

}

void dsk_hndlr_get_key(uint8_t *output)
{
  uint16_t dsk_8_dig[8] = {0};

  read_and_convert_dsk(dsk_8_dig);
  convert_dsk_to_uint8((const uint16_t *) dsk_8_dig, output); 

}

void dsk_hndlr_get_fw_ver(uint8_t *output)
{
  uint8_t fw_dig[2] = {0};

  read_and_convert_fw_ver(fw_dig);
  convert_fw_ver_to_uint8((const uint8_t *) fw_dig, output); 

}
