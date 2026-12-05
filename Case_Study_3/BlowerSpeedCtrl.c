/*
 * BlowerSpeedCtrl.c
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Case Study 3: converted from a Superloop function to a CMSIS-RTOS thread.
 */
#include "DAVE.h"
#include "BlowerSpeedCtrl.h"

static volatile uint8_t inBlowerSpeedCmd;
static volatile uint8_t inRightTempCmd;
static volatile uint8_t inLeftTempCmd;

static void setSignals(uint8_t blowerSpeed);

void runBlowerSpeedCtrl(void const *argument)
{
	int32_t CANstatus;
	uint8_t speed;

	(void)argument;		/* no thread parameter used */

	while (1)
	{
		/* Check if a new CAN message was received in message object 0 */
		CANstatus = CAN_NODE_MO_GetStatus(&BcmNode_LMO_01_Config);

		if (CANstatus & XMC_CAN_MO_STATUS_RX_PENDING)
		{
			CAN_NODE_MO_ClearStatus(&BcmNode_LMO_01_Config, XMC_CAN_MO_RESET_STATUS_RX_PENDING);

			CAN_NODE_MO_Receive((CAN_NODE_LMO_t *)&BcmNode_LMO_01_Config);

			inLeftTempCmd    = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_LEFT_TEMP_BYTE]  & HVAC_TEMP_MASK;
			inRightTempCmd   = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_RIGHT_TEMP_BYTE] & HVAC_TEMP_MASK;
			inBlowerSpeedCmd = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_BLOWER_BYTE]     & HVAC_BLOWER_MASK;

			speed = inBlowerSpeedCmd;
			if (speed > BLOWER_SPEED_MAX)
			{
				speed = BLOWER_SPEED_MAX;
			}

			setSignals(speed);
		}

#if USE_OS_DELAY
		/* Block for 100 ms so lower/equal priority threads and Idle can run */
		osDelay(BLOWER_CTRL_PERIOD_MS);
#endif
	}
}

static void setSignals(uint8_t blowerSpeed)
{
	if (blowerSpeed & 0x01U) { DIGITAL_IO_SetOutputLow(&LED0); } else { DIGITAL_IO_SetOutputHigh(&LED0); }
	if (blowerSpeed & 0x02U) { DIGITAL_IO_SetOutputLow(&LED1); } else { DIGITAL_IO_SetOutputHigh(&LED1); }
	if (blowerSpeed & 0x04U) { DIGITAL_IO_SetOutputLow(&LED2); } else { DIGITAL_IO_SetOutputHigh(&LED2); }
}
