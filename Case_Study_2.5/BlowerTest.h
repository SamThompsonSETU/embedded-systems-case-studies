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

/* Only available in test mode. */
#ifdef TESTMODE

/* Sends a fake HVAC message (0x23A) from TestNode.
 * It is called every 200 ms by the SYSTIMER software timer.
 * args is not used, but SYSTIMER needs the function to look like this. */
void runBlowerTest(void *args);

#endif

#endif /* BLOWERTEST_H_ */
