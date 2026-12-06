/*
 * BlowerTest.c
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Case Study 4 - the blower tester thread.
 *
 *  Same as Case Study 3: it pretends to be the HVAC panel and sends a fake
 *  HVAC message (CAN ID 0x23A) from TestNode every 200 ms.
 *  New in Case Study 4: there is a small "setter" function so the
 *  potentiometer thread can change the fake blower speed. That means
 *  turning the knob changes what gets sent.
 */
#include "DAVE.h"               // gives us the DAVE apps (CAN nodes) and the RTOS functions
#include "BlowerTest.h"         // this file's own header
#include "HvacSettings.h"       // the byte numbers and masks for the HVAC message

/* The fake values to send. They can be set from uC/Probe sliders,
 * and the speed can also be set by the potentiometer thread.
 * Volatile because they get changed from outside this thread. */
static volatile uint8_t simBlowerSpeedCmd;   // fake blower speed (0 to 7)
static volatile uint8_t simRightTempCmd;     // fake right temperature
static volatile uint8_t simLeftTempCmd;      // fake left temperature

/* Lets another file (PotMonitor.c) set the fake blower speed.
 * This is better than making the variable global, because only this
 * function can change it from outside. */
void BlowerTest_SetBlowerSpeed(uint8_t speed)
{
	simBlowerSpeedCmd = speed;
}

/* The thread function. argument is not used. */
void runBlowerTest(void const *argument)
{
	int32_t CANstatus;   // the result of updating the message data
	uint8_t speed;       // a copy of the fake speed that we can check and limit

	(void)argument;   // tells the compiler we know argument is not used

	/* A thread must loop forever. */
	while (1)
	{
		/* Only build a new message if the last one has already been sent. */
		if ((CAN_NODE_MO_GetStatus(&TestNode_LMO_01_Config) & XMC_CAN_MO_STATUS_TX_REQUEST) == 0U)
		{
			/* The 8 data bytes, all 0 to start with. */
			uint8_t can_data_arr[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

			/* Limit the fake speed to 7. */
			speed = simBlowerSpeedCmd;
			if (speed > BLOWER_SPEED_MAX)
			{
				speed = BLOWER_SPEED_MAX;
			}

			/* Put each value into the right byte of the message. */
			can_data_arr[HVAC_LEFT_TEMP_BYTE]  = simLeftTempCmd  & HVAC_TEMP_MASK;     // byte 4
			can_data_arr[HVAC_RIGHT_TEMP_BYTE] = simRightTempCmd & HVAC_TEMP_MASK;     // byte 5
			can_data_arr[HVAC_BLOWER_BYTE]     = speed & HVAC_BLOWER_MASK;             // byte 6

			/* Copy the bytes into the CAN hardware... */
			CANstatus = CAN_NODE_MO_UpdateData(&TestNode_LMO_01_Config, can_data_arr);

			/* ...and if that worked, send it. In loopback mode this sets off the
			 * CAN receive interrupt on BcmNode, just like a real message would. */
			if (CANstatus == CAN_NODE_STATUS_SUCCESS)
			{
				(void)CAN_NODE_MO_Transmit(&TestNode_LMO_01_Config);
			}
		}

		/* Wait 200 ms before the next message. The thread is blocked while it
		 * waits, so it uses no CPU and the other threads can run. */
		osDelay(BLOWER_TEST_PERIOD_MS);
	}
}
