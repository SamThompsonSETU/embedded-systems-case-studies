/*
 * BlowerSpeedCtrl.h
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Header file for the blower speed controller.
 *  It holds the numbers that describe where things are in the HVAC CAN
 *  message (ID 0x23A), so they are only written in one place.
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
#define HVAC_TEMP_MASK         0x3FU   // 0011 1111 - keep the bottom 6 bits for a temperature
#define HVAC_BLOWER_MASK       0x0FU   // 0000 1111 - keep the bottom 4 bits for the blower speed

/* The highest blower speed allowed. 7 is full speed. */
#define BLOWER_SPEED_MAX       7U

/* The blower controller. In Case Study 2 this is the CAN receive interrupt
 * handler, so the hardware calls it whenever a new message arrives. */
void runBlowerSpeedCtrl(void);

#endif /* BLOWERSPEEDCTRL_H_ */
