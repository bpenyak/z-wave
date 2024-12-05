/*
 * dsk_hndlr.c
 *
 */

#include "dsk_hndlr.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

static void convert_to_uint8(const uint16_t *input, uint8_t *output) {
    for (int i = 0; i < 8; i++) {
        uint16_t value = input[i];

        if (value < 10000) {
            output[i * 5] = 0;
        } else {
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

static void read_and_convert(uint16_t *result) {

    char data[16];
    for (int i = 0; i < 16; i++) {
        data[i] = *(addr + i);
    }


    for (int i = 0; i < 8; i++) {
        result[i] = (uint16_t)((data[i * 2] << 8) | (data[i * 2 + 1] & 0xFF));
    }
}

void dsk_hndlr_get_key(uint8_t *output)
{
  uint16_t dsk_8_dig[8] = {0};

  read_and_convert(dsk_8_dig);
  convert_to_uint8((const uint16_t *) dsk_8_dig, output); 

}
