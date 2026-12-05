/*
 * BlowerSpeedCtrl.h
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 */

#ifndef BLOWERSPEEDCTRL_H_
#define BLOWERSPEEDCTRL_H_

#include <stdint.h>

#define HVAC_LEFT_TEMP_BYTE    4U
#define HVAC_RIGHT_TEMP_BYTE   5U
#define HVAC_BLOWER_BYTE       6U

#define HVAC_TEMP_MASK         0x3FU
#define HVAC_BLOWER_MASK       0x0FU

#define BLOWER_SPEED_MAX       7U

void runBlowerSpeedCtrl(void);

#endif /* BLOWERSPEEDCTRL_H_ */
