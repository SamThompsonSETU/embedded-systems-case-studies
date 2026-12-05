/*
 * BlowerTest.h
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 */

#ifndef BLOWERTEST_H_
#define BLOWERTEST_H_

#include <stdint.h>

/* The test thread sends a new HVAC frame every 200 ms */
#define BLOWER_TEST_PERIOD_MS  200U

/* Loopback-mode test generator thread: sends simulated HVAC message 0x23A
 * from TestNode. Only created when TESTMODE is defined.
 * CMSIS-RTOS os_pthread signature. */
void runBlowerTest(void const *argument);

/* Lets another module (the pot task) set the simulated blower speed command */
void BlowerTest_SetBlowerSpeed(uint8_t speed);

#endif /* BLOWERTEST_H_ */
