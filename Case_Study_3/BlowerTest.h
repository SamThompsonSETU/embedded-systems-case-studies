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

/* How often the tester sends a fake HVAC message, in ms.
 * 200 ms is the same rate the real HVAC panel in the car uses. */
#define BLOWER_TEST_PERIOD_MS  200U

/* The tester thread. It sends a fake HVAC message (0x23A) from TestNode.
 * It is only created in test mode (see main.c).
 * CMSIS-RTOS threads have to take one "void const *" argument like this. */
void runBlowerTest(void const *argument);

#endif /* BLOWERTEST_H_ */
