/*
 * BlowerTest.c
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Case Study 2 - the blower tester.
 *
 *  This pretends to be the HVAC panel in the car. It builds a fake HVAC
 *  message (CAN ID 0x23A) and sends it from TestNode. In loopback mode the
 *  message goes straight to BcmNode inside the chip, which then sets off the
 *  CAN receive interrupt, just like a real message from the car would.
 *
 *  In Case Study 2 this function is called every 200 ms by a SysTick
 *  software timer (see main.c), instead of every time round a loop.
 *
 *  The whole file is only built in test mode (TESTMODE set in the project
 *  settings). In a normal build none of this code ends up in the program,
 *  which saves about 1 KB of flash.
 */
#ifdef TESTMODE

#include "DAVE.h"               // gives us the DAVE apps (CAN nodes)
#include "BlowerTest.h"         // this file's own header
#include "BlowerSpeedCtrl.h"    // the byte numbers and masks for the HVAC message

/* The fake values to send. These are linked to sliders in uC/Probe,
 * so moving a slider changes what gets sent.
 * They are volatile so uC/Probe can change them while the program runs. */
static volatile uint8_t simBlowerSpeedCmd;   // fake blower speed (0 to 7)
static volatile uint8_t simRightTempCmd;     // fake right temperature
static volatile uint8_t simLeftTempCmd;      // fake left temperature

/* args is not used. It is only there because the SYSTIMER app expects
 * the function it calls to take one pointer. */
void runBlowerTest(void *args)
{
	int32_t CANstatus;   // the result of updating the message data
	uint8_t can_data_arr[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};   // the 8 data bytes, all 0 to start with
	uint8_t speed;       // a copy of the fake speed that we can check and limit

	(void)args;   // tells the compiler we know args is not used, so it does not warn us

	/* If the last message is still waiting to be sent, skip this turn. */
	if (CAN_NODE_MO_GetStatus(&TestNode_LMO_01_Config) & XMC_CAN_MO_STATUS_TX_REQUEST)
	{
		return;   // the timer will call us again in 200 ms
	}

	/* Limit the fake speed to 7, the same way the real controller does. */
	speed = simBlowerSpeedCmd;
	if (speed > BLOWER_SPEED_MAX)
	{
		speed = BLOWER_SPEED_MAX;
	}

	/* Put each value into the right byte of the message. */
	can_data_arr[HVAC_LEFT_TEMP_BYTE]  = simLeftTempCmd  & HVAC_TEMP_MASK;     // byte 4
	can_data_arr[HVAC_RIGHT_TEMP_BYTE] = simRightTempCmd & HVAC_TEMP_MASK;     // byte 5
	can_data_arr[HVAC_BLOWER_BYTE]     = speed & HVAC_BLOWER_MASK;             // byte 6

	/* Copy the 8 bytes into the CAN message object in the hardware. */
	CANstatus = CAN_NODE_MO_UpdateData(&TestNode_LMO_01_Config, can_data_arr);

	/* If that worked, send the message. */
	if (CANstatus == CAN_NODE_STATUS_SUCCESS)
	{
		(void)CAN_NODE_MO_Transmit(&TestNode_LMO_01_Config);
	}
}

#endif   /* TESTMODE */
