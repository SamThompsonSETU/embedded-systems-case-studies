/*
 * BlowerSpeedCtrl.h
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Header file for the blower speed controller thread.
 *  It holds where things are in the HVAC CAN message (ID 0x23A), and the
 *  settings for how often the thread runs.
 */

/* This stops the file being included twice by mistake. */
#ifndef BLOWERSPEEDCTRL_H_
#define BLOWERSPEEDCTRL_H_

#include <stdint.h>   // for uint8_t and the other fixed-size number types

/* Which byte of the 8-byte CAN message each signal is in (counting from 0). */
#define HVAC_LEFT_TEMP_BYTE    4U   // byte 4 = left temperature setting
#define HVAC_RIGHT_TEMP_BYTE   5U   // byte 5 = right temperature setting
#define HVAC_BLOWER_BYTE       6U   // byte 6 = blower speed

/* Masks to keep only the bits we want from each byte. */
#define HVAC_TEMP_MASK         0x3FU   // keep the bottom 6 bits for a temperature
#define HVAC_BLOWER_MASK       0x0FU   // keep the bottom 4 bits for the blower speed

/* The highest blower speed allowed. 7 is full speed. */
#define BLOWER_SPEED_MAX       7U

/* Turns the osDelay() calls on or off.
 *   0 = the threads never wait. They just keep running and take turns,
 *       so the CPU load is 100% and the Idle task never gets to run.
 *   1 = each thread waits after every pass, so the Idle task gets most
 *       of the CPU time and the CPU load drops to about 0.1%.
 */
#define USE_OS_DELAY           1

/* How long the controller waits between checks, in ms.
 * The HVAC message comes every 200 ms (5 Hz). By Nyquist we need to check
 * at least twice as often, so every 100 ms (10 Hz) is enough. */
#define BLOWER_CTRL_PERIOD_MS  100U

/* The controller thread. The RTOS starts it, so main() never calls it directly.
 * CMSIS-RTOS threads have to take one "void const *" argument like this. */
void runBlowerSpeedCtrl(void const *argument);

#endif /* BLOWERSPEEDCTRL_H_ */
