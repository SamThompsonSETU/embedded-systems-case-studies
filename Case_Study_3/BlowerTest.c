/*
 * BlowerTest.c
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Case Study 3 - the blower tester as an RTOS thread.
 *
 *  This pretends to be the HVAC panel and sends a fake HVAC message
 *  (CAN ID 0x23A) from TestNode, using the values from the uC/Probe sliders.
 *  It is now a thread with its own while(1) loop, and it waits 200 ms
 *  between messages when USE_OS_DELAY is turned on.
 */
#include "DAVE.h"               // gives us the DAVE apps (CAN nodes) and the RTOS functions
#include "BlowerTest.h"         // this file's own header (and the 200 ms period)
#include "BlowerSpeedCtrl.h"    // the byte numbers, masks and USE_OS_DELAY

/* The fake values to send. Linked to sliders in uC/Probe.
 * Volatile so uC/Probe can change them while the program runs. */
static volatile uint8_t simBlowerSpeedCmd;   // fake blower speed (0 to 7)
static volatile uint8_t simRightTempCmd;     // fake right temperature
static volatile uint8_t simLeftTempCmd;      // fake left temperature

/* The thread function. argument is not used. */
void runBlowerTest(void const *argument)
{
	int32_t CANstatus;   // the result of updating the message data
	uint8_t speed;       // a copy of the fake speed that we can check and limit

	(void)argument;   // tells the compiler we know argument is not used

	/* A thread must loop forever and never return. */
	while (1)
	{
		/* In Case Study 1 the function just returned early if the last message
		 * was still being sent. A thread is not allowed to return, so instead
		 * the sending part is wrapped in this if statement and simply skipped. */
		if ((CAN_NODE_MO_GetStatus(&TestNode_LMO_01_Config) & XMC_CAN_MO_STATUS_TX_REQUEST) == 0U)
		{
			/* The 8 data bytes of the message, all 0 to start with. */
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

			/* ...and if that worked, send the message. */
			if (CANstatus == CAN_NODE_STATUS_SUCCESS)
			{
				(void)CAN_NODE_MO_Transmit(&TestNode_LMO_01_Config);
			}
		}

#if USE_OS_DELAY
		/* Wait 200 ms before sending the next message. The thread is blocked
		 * while it waits, so it uses no CPU and other threads can run. */
		osDelay(BLOWER_TEST_PERIOD_MS);
#endif
	}
}
