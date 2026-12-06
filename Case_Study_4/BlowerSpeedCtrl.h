/*
 * BlowerSpeedCtrl.h
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Header file for the blower speed controller thread.
 */

/* This stops the file being included twice by mistake. */
#ifndef BLOWERSPEEDCTRL_H_
#define BLOWERSPEEDCTRL_H_

/* The message format and the queue ID live in HvacSettings.h now,
 * so BlowerCtrl does not need to know anything about the CAN node. */
#include "HvacSettings.h"

/* The controller thread. It waits on the HVAC message queue and sets the
 * LEDs when new settings arrive. The RTOS starts it, not main().
 * CMSIS-RTOS threads have to take one "void const *" argument like this. */
void runBlowerSpeedCtrl(void const *argument);

#endif /* BLOWERSPEEDCTRL_H_ */
