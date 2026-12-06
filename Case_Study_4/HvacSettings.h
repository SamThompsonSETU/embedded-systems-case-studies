/*
 * HvacSettings.h
 *
 *  Created on: 3 Dec 2026
 *      Author: sover
 *
 *  Case Study 4 - everything about the HVAC settings in one place.
 *
 *  Both the CAN interrupt and the BlowerCtrl thread include this file.
 *  Keeping the message format here means BlowerCtrl does not need to know
 *  anything about the CAN node, and the interrupt does not need to know
 *  anything about BlowerCtrl. They only share this file and the queue.
 *  (This is the "low coupling" idea from the course.)
 */

/* This stops the file being included twice by mistake. */
#ifndef HVACSETTINGS_H_
#define HVACSETTINGS_H_

#include "DAVE.h"     // needed for the RTOS types like osMessageQId
#include <stdint.h>   // for uint8_t and uint32_t

/* Which byte of the 8-byte CAN message each signal is in (counting from 0). */
#define HVAC_LEFT_TEMP_BYTE    4U   // byte 4 = left temperature
#define HVAC_RIGHT_TEMP_BYTE   5U   // byte 5 = right temperature
#define HVAC_BLOWER_BYTE       6U   // byte 6 = blower speed

/* Masks to keep only the bits we want from each byte. */
#define HVAC_TEMP_MASK         0x3FU   // keep the bottom 6 bits for a temperature
#define HVAC_BLOWER_MASK       0x0FU   // keep the bottom 4 bits for the blower speed

/* The highest blower speed allowed. 7 is full speed. */
#define BLOWER_SPEED_MAX       7U

/* HVAC_PACK squashes the three settings into one 32-bit number so they can
 * travel through the message queue together (a queue slot is 32 bits):
 *
 *   bits 31-24 : not used (always 0)
 *   bits 23-16 : left temperature
 *   bits 15-8  : right temperature
 *   bits 7-0   : blower speed
 *
 * Each value is masked, then shifted (<<) to its own place, and the three
 * are joined together with OR (|). */
#define HVAC_PACK(left, right, blower) \
	((((uint32_t)(left)   & HVAC_TEMP_MASK)   << 16) | \
	 (((uint32_t)(right)  & HVAC_TEMP_MASK)   <<  8) | \
	  ((uint32_t)(blower) & HVAC_BLOWER_MASK))

/* The UNPACK macros do the opposite: shift (>>) the value back down
 * and mask it to get each setting out again. */
#define HVAC_UNPACK_LEFT(msg)    ((uint8_t)(((msg) >> 16) & HVAC_TEMP_MASK))     // get the left temperature
#define HVAC_UNPACK_RIGHT(msg)   ((uint8_t)(((msg) >>  8) & HVAC_TEMP_MASK))     // get the right temperature
#define HVAC_UNPACK_BLOWER(msg)  ((uint8_t)( (msg)        & HVAC_BLOWER_MASK))   // get the blower speed

/* The ID of the message queue. It is made in main.c, and "extern" here
 * lets the interrupt and BlowerCtrl use the same queue. */
extern osMessageQId message_q_id;

#endif /* HVACSETTINGS_H_ */
