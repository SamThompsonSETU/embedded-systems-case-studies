/*
 * BlowerSpeedCtrl.c
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Case Study 3 - the blower speed controller as an RTOS thread.
 *
 *  This does the same job as in Case Study 1 (check for a new HVAC message,
 *  take out the values, show the speed on the LEDs). The difference is that
 *  it is now a thread: it has its own while(1) loop inside it, and the RTOS
 *  decides when it gets to run.
 *
 *  If USE_OS_DELAY is 1, the thread waits 100 ms after each check. While it
 *  is waiting it is "blocked" and uses no CPU at all, so the RTOS can run
 *  other threads or the Idle task instead.
 */
#include "DAVE.h"               // gives us the DAVE apps (CAN nodes, LEDs) and the RTOS functions
#include "BlowerSpeedCtrl.h"    // the byte numbers, masks and timing settings

/* The latest values taken out of the HVAC message.
 * Static so only this file can change them, volatile so they show up in the debugger and uC/Probe. */
static volatile uint8_t inBlowerSpeedCmd;   // blower speed asked for (0 to 7)
static volatile uint8_t inRightTempCmd;     // right side temperature setting
static volatile uint8_t inLeftTempCmd;      // left side temperature setting

/* Turns the LEDs on and off to show the blower speed. It is written at the bottom of the file. */
static void setSignals(uint8_t blowerSpeed);

/* The thread function. The RTOS starts it once and it should never return.
 * argument is not used - it is only there because CMSIS-RTOS threads must look like this. */
void runBlowerSpeedCtrl(void const *argument)
{
	int32_t CANstatus;   // holds the status flags of the CAN message object
	uint8_t speed;       // a copy of the blower speed that we can check and limit

	(void)argument;   // tells the compiler we know argument is not used

	/* A thread must loop forever. If it ever returned, the program would crash. */
	while (1)
	{
		/* Check if a new CAN message is waiting in the receive message object. */
		CANstatus = CAN_NODE_MO_GetStatus(&BcmNode_LMO_01_Config);

		if (CANstatus & XMC_CAN_MO_STATUS_RX_PENDING)
		{
			/* Clear the flag so we only see it again for the next new message. */
			CAN_NODE_MO_ClearStatus(&BcmNode_LMO_01_Config, XMC_CAN_MO_RESET_STATUS_RX_PENDING);

			/* Copy the message out of the CAN hardware so we can read the bytes. */
			CAN_NODE_MO_Receive((CAN_NODE_LMO_t *)&BcmNode_LMO_01_Config);

			/* Take the three signals out of the message using their masks. */
			inLeftTempCmd    = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_LEFT_TEMP_BYTE]  & HVAC_TEMP_MASK;   // byte 4
			inRightTempCmd   = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_RIGHT_TEMP_BYTE] & HVAC_TEMP_MASK;   // byte 5
			inBlowerSpeedCmd = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_BLOWER_BYTE]     & HVAC_BLOWER_MASK; // byte 6

			/* Limit the speed to 7 (full speed). */
			speed = inBlowerSpeedCmd;
			if (speed > BLOWER_SPEED_MAX)
			{
				speed = BLOWER_SPEED_MAX;
			}

			/* Show the speed on the LEDs. */
			setSignals(speed);
		}

#if USE_OS_DELAY
		/* Wait 100 ms before checking again. During this time the thread is
		 * blocked and uses no CPU, so other threads and the Idle task can run.
		 * Without this line the thread would never stop and the CPU load would be 100%. */
		osDelay(BLOWER_CTRL_PERIOD_MS);
#endif
	}
}

/* Shows the blower speed (0 to 7) in binary on three LEDs.
 * The LEDs turn ON when the pin is LOW, so SetOutputLow = LED on. */
static void setSignals(uint8_t blowerSpeed)
{
	if (blowerSpeed & 0x01U) { DIGITAL_IO_SetOutputLow(&LED0); } else { DIGITAL_IO_SetOutputHigh(&LED0); }   // bit 0 -> LED0 (P4.0)
	if (blowerSpeed & 0x02U) { DIGITAL_IO_SetOutputLow(&LED1); } else { DIGITAL_IO_SetOutputHigh(&LED1); }   // bit 1 -> LED1 (P4.1)
	if (blowerSpeed & 0x04U) { DIGITAL_IO_SetOutputLow(&LED2); } else { DIGITAL_IO_SetOutputHigh(&LED2); }   // bit 2 -> LED2 (P4.2)
}
