/*
 * CC_Time.h
 *
 */

#ifndef GECKO_SDK_4_3_2_PROTOCOL_Z_WAVE_ZAF_COMMANDCLASSES_TIME_INC_CC_TIME_H_
#define GECKO_SDK_4_3_2_PROTOCOL_Z_WAVE_ZAF_COMMANDCLASSES_TIME_INC_CC_TIME_H_

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "ZAF_types.h"

void cc_time_request_time(void);
void cc_time_request_date(void);

void cc_time_report_time(uint8_t *data);
void cc_time_report_date(uint8_t *data);


#endif /* GECKO_SDK_4_3_2_PROTOCOL_Z_WAVE_ZAF_COMMANDCLASSES_TIME_INC_CC_TIME_H_ */
