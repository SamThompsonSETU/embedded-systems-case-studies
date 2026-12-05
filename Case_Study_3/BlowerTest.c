/*
 * BlowerTest.c
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Case Study 3: converted from a Superloop function to a CMSIS-RTOS thread.
 */
#include "DAVE.h"
#include "BlowerTest.h"
#include "BlowerSpeedCtrl.h"

static volatile uint8_t simBlowerSpeedCmd;
static volatile uint8_t simRightTempCmd;
static volatile uint8_t simLeftTempCmd;

void runBlowerTest(void const *argument)
{
	int32_t CANstatus;
	uint8_t speed;

	(void)argument;		/* no thread parameter used */

	while (1)
	{
		/* Only queue a new frame once the previous one has been sent.
		 * (The Superloop version returned early here; a thread must never
		 * return, so the send is skipped instead and the thread still delays.) */
		if ((CAN_NODE_MO_GetStatus(&TestNode_LMO_01_Config) & XMC_CAN_MO_STATUS_TX_REQUEST) == 0U)
		{
			uint8_t can_data_arr[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

			speed = simBlowerSpeedCmd;
			if (speed > BLOWER_SPEED_MAX)
			{
				speed = BLOWER_SPEED_MAX;
			}

			can_data_arr[HVAC_LEFT_TEMP_BYTE]  = simLeftTempCmd  & HVAC_TEMP_MASK;
			can_data_arr[HVAC_RIGHT_TEMP_BYTE] = simRightTempCmd & HVAC_TEMP_MASK;
			can_data_arr[HVAC_BLOWER_BYTE]     = speed & HVAC_BLOWER_MASK;

			CANstatus = CAN_NODE_MO_UpdateData(&TestNode_LMO_01_Config, can_data_arr);

			if (CANstatus == CAN_NODE_STATUS_SUCCESS)
			{
				(void)CAN_NODE_MO_Transmit(&TestNode_LMO_01_Config);
			}
		}

#if USE_OS_DELAY
		/* Block for 200 ms so other threads and Idle can run */
		osDelay(BLOWER_TEST_PERIOD_MS);
#endif
	}
}
