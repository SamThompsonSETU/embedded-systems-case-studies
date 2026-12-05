/*
 * CanRxIsr.h
 *
 *  Case Study 4 - CAN Rx ISR for BcmNode LMO_01 (HVAC frame 0x23A).
 *  Triggered by the LMO_01 receive event through the CanIsr INTERRUPT APP.
 */

#ifndef CANRXISR_H_
#define CANRXISR_H_

#include "DAVE.h"
#include <stdint.h>

void CanRxIsr(void);

extern volatile uint32_t canRxFrameCount;    /* every HVAC frame received */
extern volatile uint32_t canRxQueuedCount;   /* frames that changed the settings and were queued */

#endif /* CANRXISR_H_ */
