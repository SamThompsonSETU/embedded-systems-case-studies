/*
 * CanRxIsr.c
 *
 *  Created on: 3 Dec 2026
 *      Author: sover
 *
 *  Case Study 4 - the CAN receive interrupt.
 *
 *  This runs by itself whenever a new HVAC message (0x23A) arrives at
 *  BcmNode. It is set up in the DAVE INTERRUPT app "CanIsr".
 *
 *  In Case Study 3 the controller kept checking for messages itself. Now the
 *  hardware tells us when one arrives, and this interrupt:
 *    1. reads the message,
 *    2. packs the three settings into one 32-bit number,
 *    3. puts that number on the message queue for the BlowerCtrl thread.
 *  It does NOT set the LEDs itself. Interrupts should be short and quick.
 */
#include "DAVE.h"           // gives us the DAVE apps (CAN nodes) and the RTOS functions
#include "HvacSettings.h"   // the message format, the pack macro and the queue ID
#include "CanRxIsr.h"       // this file's own header

/* Two counters for checking things in the debugger:
 *   canRxFrameCount  - how many HVAC frames came in altogether
 *   canRxQueuedCount - how many of those were actually put on the queue
 *                      (only the ones where the settings had changed)
 * They are volatile because they change inside an interrupt. */
volatile uint32_t canRxFrameCount;
volatile uint32_t canRxQueuedCount;

/* The interrupt handler. The hardware calls this, not our code. */
void CanRxIsr(void)
{
	/* The last value that was put on the queue. It is static, so it keeps its
	 * value between interrupts. It starts as 0xFFFFFFFF, which can never be a
	 * real message, so the very first message always counts as a change. */
	static uint32_t lastMsg = 0xFFFFFFFFU;
	uint32_t msg;          // the new packed value
	uint8_t leftTemp;      // left temperature from the message
	uint8_t rightTemp;     // right temperature from the message
	uint8_t blowerSpeed;   // blower speed from the message

	/* Make sure there really is a new message waiting. */
	if (CAN_NODE_MO_GetStatus(&BcmNode_LMO_01_Config) & XMC_CAN_MO_STATUS_RX_PENDING)
	{
		/* Clear the flag so it is ready for the next message. */
		CAN_NODE_MO_ClearStatus(&BcmNode_LMO_01_Config, XMC_CAN_MO_RESET_STATUS_RX_PENDING);

		/* Copy the message out of the CAN hardware so we can read the bytes. */
		CAN_NODE_MO_Receive((CAN_NODE_LMO_t *)&BcmNode_LMO_01_Config);

		/* Take the three signals out of the message using their masks. */
		leftTemp    = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_LEFT_TEMP_BYTE]  & HVAC_TEMP_MASK;     // byte 4
		rightTemp   = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_RIGHT_TEMP_BYTE] & HVAC_TEMP_MASK;     // byte 5
		blowerSpeed = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_BLOWER_BYTE]     & HVAC_BLOWER_MASK;   // byte 6

		/* Squash all three into one 32-bit number so they fit in one queue slot. */
		msg = HVAC_PACK(leftTemp, rightTemp, blowerSpeed);

		/* Count every frame that comes in. */
		canRxFrameCount++;

		/* "onChange" instead of "onUpdate":
		 * only send it to BlowerCtrl if the settings are different from last time.
		 * The panel sends the same message every 200 ms even when nothing has
		 * changed, so this stops BlowerCtrl waking up for no reason.
		 * Also check the queue has been created (it is NULL until main() makes it). */
		if ((msg != lastMsg) && (message_q_id != NULL))
		{
			/* Put the value on the queue. The timeout is 0 because an interrupt
			 * must NEVER wait. If the queue is full, this just fails straight away,
			 * the frame is dropped and lastMsg is not changed, so the same change
			 * gets another go when the next frame comes in. */
			if (osMessagePut(message_q_id, msg, 0U) == osOK)
			{
				lastMsg = msg;          // remember what we sent
				canRxQueuedCount++;     // count it as queued
			}
		}
	}
}
