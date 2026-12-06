/*
 * BlowerSpeedCtrl.c
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Case Study 1 - the blower speed controller.
 *
 *  This is the main job of the BCM. It does three things:
 *    1. Sense - check if a new HVAC message (CAN ID 0x23A) has arrived.
 *    2. Plan  - take the blower speed and the two temperatures out of the message.
 *    3. Act   - show the blower speed on the three LEDs in binary.
 *
 *  In the superloop this function gets called over and over again.
 *  Most of the time there is no new message, so it just returns.
 */
#include "DAVE.h"               // gives us the DAVE apps (CAN nodes, LEDs)
#include "BlowerSpeedCtrl.h"    // the byte numbers and masks for the HVAC message

/* The latest values taken out of the HVAC message.
 * They are static so only this file can change them.
 * They are volatile so they can be watched in the debugger and in uC/Probe. */
static volatile uint8_t inBlowerSpeedCmd;   // blower speed asked for (0 to 7)
static volatile uint8_t inRightTempCmd;     // right side temperature setting
static volatile uint8_t inLeftTempCmd;      // left side temperature setting

/* Turns the LEDs on and off to show the blower speed. It is written at the bottom of the file. */
static void setSignals(uint8_t blowerSpeed);

void runBlowerSpeedCtrl(void)
{
	int32_t CANstatus;   // holds the status flags of the CAN message object
	uint8_t speed;       // a copy of the blower speed that we can check and limit

	/* Ask the CAN node for the status of the receive message object.
	 * This tells us, among other things, if a new message is waiting. */
	CANstatus = CAN_NODE_MO_GetStatus(&BcmNode_LMO_01_Config);

	/* RX_PENDING means a new message has arrived that we have not read yet.
	 * If it is not set, there is nothing to do, so we skip everything below. */
	if (CANstatus & XMC_CAN_MO_STATUS_RX_PENDING)
	{
		/* Clear the flag first, so next time we only see it again
		 * if another new message comes in. */
		CAN_NODE_MO_ClearStatus(&BcmNode_LMO_01_Config, XMC_CAN_MO_RESET_STATUS_RX_PENDING);

		/* Copy the message out of the CAN hardware into memory so we can read the bytes. */
		CAN_NODE_MO_Receive((CAN_NODE_LMO_t *)&BcmNode_LMO_01_Config);

		/* Take the three signals out of the message.
		 * Each one is in its own byte. The mask (&) throws away the bits
		 * we do not want, because other signals share the same byte. */
		inLeftTempCmd    = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_LEFT_TEMP_BYTE]  & HVAC_TEMP_MASK;   // byte 4, bits 0-5
		inRightTempCmd   = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_RIGHT_TEMP_BYTE] & HVAC_TEMP_MASK;   // byte 5, bits 0-5
		inBlowerSpeedCmd = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_BLOWER_BYTE]     & HVAC_BLOWER_MASK; // byte 6, bits 0-3

		/* The speed should be 0 to 7, but the mask lets through up to 15.
		 * So if a bad value comes in, it is limited to 7 (full speed). */
		speed = inBlowerSpeedCmd;
		if (speed > BLOWER_SPEED_MAX)
		{
			speed = BLOWER_SPEED_MAX;
		}

		/* Show the speed on the LEDs. */
		setSignals(speed);
	}
	/* If no new message came in, we just leave and get called again next time round the loop. */
}

/* Shows the blower speed (0 to 7) in binary on three LEDs.
 *   LED0 = bit 0 (worth 1), LED1 = bit 1 (worth 2), LED2 = bit 2 (worth 4)
 *   For example speed 5 = 101 in binary, so LED2 and LED0 are on.
 * The LEDs on this board turn ON when the pin is LOW, which is why
 * SetOutputLow is used to turn an LED on and SetOutputHigh to turn it off. */
static void setSignals(uint8_t blowerSpeed)
{
	if (blowerSpeed & 0x01U) { DIGITAL_IO_SetOutputLow(&LED0); } else { DIGITAL_IO_SetOutputHigh(&LED0); }   // bit 0 -> LED0 (P4.0)
	if (blowerSpeed & 0x02U) { DIGITAL_IO_SetOutputLow(&LED1); } else { DIGITAL_IO_SetOutputHigh(&LED1); }   // bit 1 -> LED1 (P4.1)
	if (blowerSpeed & 0x04U) { DIGITAL_IO_SetOutputLow(&LED2); } else { DIGITAL_IO_SetOutputHigh(&LED2); }   // bit 2 -> LED2 (P4.2)
}
