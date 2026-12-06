/*
 * BlowerTest.h
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Header file for the blower tester.
 */

/* This stops the file being included twice by mistake. */
#ifndef BLOWERTEST_H_
#define BLOWERTEST_H_

/* Loopback-mode test generator: sends simulated HVAC message 0x23A
 * from TestNode. Only called when TESTMODE is defined.
 * In plain words: this pretends to be the HVAC panel and sends a fake
 * message so the BCM can be tested on the desk without the car rig. */
void runBlowerTest(void);

#endif /* BLOWERTEST_H_ */
