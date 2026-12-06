/*
 * BlowerSpeedCtrl.c
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Case Study 2 - the blower speed controller, now run by an interrupt.
 *
 *  runBlowerSpeedCtrl() is the interrupt handler for the CAN receive
 *  interrupt (DAVE INTERRUPT app "CanIsr"). So it only runs when a new
 *  HVAC message has actually arrived, instead of being called over and
 *  over by a loop like in Case Study 1.
 *
 *  It does the same job as before (read the message, show the speed on
 *  the LEDs), and it also sets the PWM duty cycle so the fan speed follows
 *  the blower setting. The PWM output is on pin P1.2, which is wired to the
 *  MOSFET gate that switches the fan.
 */
#include "DAVE.h"               // gives us the DAVE apps (CAN nodes, LEDs, PWM)
#include "BlowerSpeedCtrl.h"    // the byte numbers and masks for the HVAC message

/* Set to 1 if the PWM output needs to be flipped (on when low, off when high).
 * It is 0 because the fan circuit turns on when the PWM pin is high. */
#define PWM_LED_ACTIVE_LOW     0

/* 100% duty cycle. The DAVE PWM app counts duty in steps of 0.01%,
 * so 10000 = 100.00%. */
#define PWM_DUTY_FULL          10000U

/* Look-up table: blower speed (0 to 7) -> PWM duty cycle.
 * The 8 speeds are spread out evenly from off to full:
 *   speed 0 = 0%, 1 = 14.29%, 2 = 28.57%, ... 7 = 100%
 * Each step is about 10000 / 7 = 1429.
 * const means it never changes, so it is kept in flash, not RAM. */
static const uint16_t blowerDutyTable[BLOWER_SPEED_MAX + 1U] =
{
	0U,       // speed 0 - off
	1429U,    // speed 1 - 14.3%
	2857U,    // speed 2 - 28.6%
	4286U,    // speed 3 - 42.9%
	5714U,    // speed 4 - 57.1%
	7143U,    // speed 5 - 71.4%
	8571U,    // speed 6 - 85.7%
	10000U    // speed 7 - 100% (full speed)
};

/* The latest values taken out of the HVAC message.
 * They are static so only this file can change them.
 * They are volatile so they can be watched in the debugger and in uC/Probe. */
static volatile uint8_t inBlowerSpeedCmd;   // blower speed asked for (0 to 7)
static volatile uint8_t inRightTempCmd;     // right side temperature setting
static volatile uint8_t inLeftTempCmd;      // left side temperature setting

/* The duty cycle that was last sent to the PWM (0 to 10000).
 * Kept so it can be checked in the debugger. */
static volatile uint16_t outBlowerDuty;

/* Sets the LEDs and the PWM. It is written at the bottom of the file. */
static void setSignals(uint8_t blowerSpeed);

/* This is the CAN receive interrupt handler.
 * The hardware calls it by itself when a new 0x23A message arrives. */
void runBlowerSpeedCtrl(void)
{
	int32_t CANstatus;   // holds the status flags of the CAN message object
	uint8_t speed;       // a copy of the blower speed that we can check and limit

	/* Check the status of the receive message object.
	 * We still check RX_PENDING here to be sure the interrupt really was
	 * for a new message. */
	CANstatus = CAN_NODE_MO_GetStatus(&BcmNode_LMO_01_Config);

	if (CANstatus & XMC_CAN_MO_STATUS_RX_PENDING)
	{
		/* Clear the flag so it is ready for the next message. */
		CAN_NODE_MO_ClearStatus(&BcmNode_LMO_01_Config, XMC_CAN_MO_RESET_STATUS_RX_PENDING);

		/* Copy the message out of the CAN hardware so we can read the bytes. */
		CAN_NODE_MO_Receive((CAN_NODE_LMO_t *)&BcmNode_LMO_01_Config);

		/* Take the three signals out of the message using their masks. */
		inLeftTempCmd    = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_LEFT_TEMP_BYTE]  & HVAC_TEMP_MASK;   // byte 4
		inRightTempCmd   = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_RIGHT_TEMP_BYTE] & HVAC_TEMP_MASK;   // byte 5
		inBlowerSpeedCmd = BcmNode_LMO_01_Config.mo_ptr->can_data_byte[HVAC_BLOWER_BYTE]     & HVAC_BLOWER_MASK; // byte 6

		/* Limit the speed to 7. This matters even more now, because the speed
		 * is used as a position in the table above, and anything bigger than 7
		 * would read past the end of the table. */
		speed = inBlowerSpeedCmd;
		if (speed > BLOWER_SPEED_MAX)
		{
			speed = BLOWER_SPEED_MAX;
		}

		/* Update the LEDs and the fan PWM. */
		setSignals(speed);
	}
}

/* Shows the blower speed on the LEDs and sets the fan PWM. */
static void setSignals(uint8_t blowerSpeed)
{
	uint32_t duty;   // the duty value that actually gets sent to the PWM app

	/* LEDs: show the speed in binary (LED on = pin low on this board).
	 *   LED0 = bit 0 (1), LED1 = bit 1 (2), LED2 = bit 2 (4) */
	if (blowerSpeed & 0x01U) { DIGITAL_IO_SetOutputLow(&LED0); } else { DIGITAL_IO_SetOutputHigh(&LED0); }   // bit 0 -> LED0 (P4.0)
	if (blowerSpeed & 0x02U) { DIGITAL_IO_SetOutputLow(&LED1); } else { DIGITAL_IO_SetOutputHigh(&LED1); }   // bit 1 -> LED1 (P4.1)
	if (blowerSpeed & 0x04U) { DIGITAL_IO_SetOutputLow(&LED2); } else { DIGITAL_IO_SetOutputHigh(&LED2); }   // bit 2 -> LED2 (P4.2)

	/* PWM: look up the duty cycle for this speed in the table. */
	outBlowerDuty = blowerDutyTable[blowerSpeed];

#if PWM_LED_ACTIVE_LOW
	/* If the output was active low, the duty would be flipped
	 * (for example 30% on becomes 70% on). Not used at the moment. */
	duty = PWM_DUTY_FULL - outBlowerDuty;
#else
	/* Normal case: send the duty cycle as it is. */
	duty = outBlowerDuty;
#endif
	/* Send the new duty cycle to the PWM app. The fan speed changes straight away.
	 * (void) means we are ignoring the value it returns. */
	(void)PWM_SetDutyCycle(&PWM_0, duty);
}
