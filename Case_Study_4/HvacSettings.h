/*
 * HvacSettings.h
 *
 *  Case Study 4 - RTOS Design #2
 *  Shared definition of the HVAC settings passed from the CAN Rx ISR to the
 *  BlowerCtrl thread through the message queue. Keeping the message format in
 *  its own header means BlowerCtrl no longer depends on the CAN node at all
 *  (low coupling), and the ISR doesn't depend on BlowerCtrl.
 */

#ifndef HVACSETTINGS_H_
#define HVACSETTINGS_H_

#include "DAVE.h"
#include <stdint.h>

/* HVAC CAN frame (0x23A) layout */
#define HVAC_LEFT_TEMP_BYTE    4U
#define HVAC_RIGHT_TEMP_BYTE   5U
#define HVAC_BLOWER_BYTE       6U

#define HVAC_TEMP_MASK         0x3FU
#define HVAC_BLOWER_MASK       0x0FU

#define BLOWER_SPEED_MAX       7U

/* All three HVAC settings packed into one 32-bit message queue element:
 *   bits 23..16 = left temp | bits 15..8 = right temp | bits 7..0 = blower speed */
#define HVAC_PACK(left, right, blower) \
	((((uint32_t)(left)   & HVAC_TEMP_MASK)   << 16) | \
	 (((uint32_t)(right)  & HVAC_TEMP_MASK)   <<  8) | \
	  ((uint32_t)(blower) & HVAC_BLOWER_MASK))

#define HVAC_UNPACK_LEFT(msg)    ((uint8_t)(((msg) >> 16) & HVAC_TEMP_MASK))
#define HVAC_UNPACK_RIGHT(msg)   ((uint8_t)(((msg) >>  8) & HVAC_TEMP_MASK))
#define HVAC_UNPACK_BLOWER(msg)  ((uint8_t)( (msg)        & HVAC_BLOWER_MASK))

/* Message queue from the CAN Rx ISR to the BlowerCtrl thread (created in main.c) */
extern osMessageQId message_q_id;

#endif /* HVACSETTINGS_H_ */
