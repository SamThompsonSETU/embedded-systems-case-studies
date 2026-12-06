/*
 * BlowerTest.h
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Header file for the blower tester thread.
 */

/* This stops the file being included twice by mistake. */
#ifndef BLOWERTEST_H_
#define BLOWERTEST_H_

#include <stdint.h>   // for uint8_t

/* How often the tester sends a fake HVAC message, in ms.
 * 200 ms is the same rate the real HVAC panel uses. */
#define BLOWER_TEST_PERIOD_MS  200U

/* Loopback-mode test generator thread: sends simulated HVAC message 0x23A
 * from TestNode. Only created when TESTMODE is defined.
 * CMSIS-RTOS threads have to take one "void const *" argument like this. */
void runBlowerTest(void const *argument);

/* Lets another file (the potentiometer thread) set the fake blower speed. */
void BlowerTest_SetBlowerSpeed(uint8_t speed);

#endif /* BLOWERTEST_H_ */
