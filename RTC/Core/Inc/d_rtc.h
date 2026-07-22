/*
 * d_rtc.h
 *
 *  Created on: Apr 26, 2026
 *      Author: daibo
 */

#ifndef INC_D_RTC_H_
#define INC_D_RTC_H_

#include "stm32f1xx_hal.h"
#include "rtc.h"
#include "time.h"

HAL_StatusTypeDef D_RTC_SetTime(struct tm *time);
struct tm *D_RTC_GetTime();
void D_RTC_Init();

#endif /* INC_D_RTC_H_ */
