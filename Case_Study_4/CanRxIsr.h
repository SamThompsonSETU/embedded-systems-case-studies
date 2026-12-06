/*
 * CanRxIsr.h
 *
 *  Created on: 3 Dec 2026
 *      Author: sover
 *
 *  Header file for the CAN receive interrupt.
 */

/* This stops the file being included twice by mistake. */
#ifndef CANRXISR_H_
#define CANRXISR_H_

#include "DAVE.h"     // DAVE apps and types
#include <stdint.h>   // for uint32_t

/* The CAN receive interrupt handler. It is linked to the BcmNode receive
 * event through the DAVE INTERRUPT app, so the hardware calls it. */
void CanRxIsr(void);

/* The two counters, so they can be seen from other files if needed. */
extern volatile uint32_t canRxFrameCount;    // every HVAC frame received
extern volatile uint32_t canRxQueuedCount;   // only the frames that changed the settings and got queued

#endif /* CANRXISR_H_ */
