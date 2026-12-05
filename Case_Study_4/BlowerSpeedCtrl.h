/*
 * BlowerSpeedCtrl.h
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 */

#ifndef BLOWERSPEEDCTRL_H_
#define BLOWERSPEEDCTRL_H_

#include "HvacSettings.h"

/* BlowerCtrl thread: waits on the HVAC settings message queue and sets the
 * outputs. CMSIS-RTOS os_pthread signature. */
void runBlowerSpeedCtrl(void const *argument);

#endif /* BLOWERSPEEDCTRL_H_ */
