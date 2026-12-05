/*
 * CanRxIsr.c
 *
 *  Case Study 4 - RTOS Design #2
 *  The CAN receive code that used to be polled inside BlowerCtrl now runs in
 *  an ISR. Instead of setting the outputs itself, it packs the HVAC settings
 *  into one 32-bit value and puts it on the message queue for BlowerCtrl.
 */
#include "DAVE.h"
#include "HvacSettings.h"
#include "CanRxIsr.h"

volatile uint32_t canRxFrameCount;
volatile uint32_t canRxQueuedCount;

void CanRxIsr(void)
{
	static uint32_t lastMsg = 0xFFFFFFFFU;	/* impossible value, so the first frame is always queued */
	uint32_t msg;
	uint8_t leftTemp;
	uint8_t rightTemp;
	uint8_t blowerSpeed;

	if (CAN_NODE_MO_GetStatus(&BcmNode_LMO_01_Config) & XMC_CAN_MO_STATUS_RX_PENDING)
	{
		CAN_NODE_MO_ClearStatus(&BcmNode_LMO_01_Config, XMC_CAN_MO_RESET_STATUS_RX_PENDING);

		CAN_NODE_MO_Receive((CAN_NODE_LMO_t *)&BcmNode_LMO_01_Config);

		leftTemp    = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_LEFT_TEMP_BYTE]  & HVAC_TEMP_MASK;
		rightTemp   = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_RIGHT_TEMP_BYTE] & HVAC_TEMP_MASK;
		blowerSpeed = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_BLOWER_BYTE]     & HVAC_BLOWER_MASK;

		msg = HVAC_PACK(leftTemp, rightTemp, blowerSpeed);
		canRxFrameCount++;

		/* onChange rather than onUpdate: only wake BlowerCtrl when the settings
		 * actually change, which keeps the CPU load down. */
		if ((msg != lastMsg) && (message_q_id != NULL))
		{
			/* Timeout must be 0 in an ISR (never block). If the queue is full the
			 * frame is dropped and lastMsg is left alone, so it is retried on the
			 * next frame. */
			if (osMessagePut(message_q_id, msg, 0U) == osOK)
			{
				lastMsg = msg;
				canRxQueuedCount++;
			}
		}
	}
}
