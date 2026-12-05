/*
 * BlowerTest.h
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 */

#ifndef BLOWERTEST_H_
#define BLOWERTEST_H_

/* Loopback-mode test generator: sends simulated HVAC message 0x23A
 * from TestNode. Only called when TESTMODE is defined. */
void runBlowerTest(void);

#endif /* BLOWERTEST_H_ */
