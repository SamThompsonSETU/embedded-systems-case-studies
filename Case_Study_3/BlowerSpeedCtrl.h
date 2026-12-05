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

/* Case Study 3 - RTOS thread timing (shared by both threads).
 * USE_OS_DELAY = 0 : threads never block, so they share the CPU in
 *                    round-robin time slices and the CPU load is ~100%
 *                    (the Idle task never runs).
 * USE_OS_DELAY = 1 : each thread blocks in osDelay() after every pass,
 *                    so the Idle task gets most of the CPU time.
 * Control runs every 100 ms (10 Hz), twice the 200 ms (5 Hz) rate the
 * test thread sends the HVAC frame at, which satisfies Nyquist. */
#define USE_OS_DELAY           1
#define BLOWER_CTRL_PERIOD_MS  100U

/* Thread function - CMSIS-RTOS os_pthread signature */
void runBlowerSpeedCtrl(void const *argument);

#endif /* BLOWERSPEEDCTRL_H_ */
