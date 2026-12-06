/*
 * BlowerSpeedCtrl.c
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Case Study 4 - the blower speed controller thread.
 *
 *  This thread has NO CAN code in it any more. The CAN interrupt
 *  (CanRxIsr.c) reads the message and puts the settings on a message queue.
 *  This thread just sits and waits on the queue. When a new value arrives,
 *  it unpacks the settings and shows the speed on the LEDs.
 *
 *  While it is waiting it is blocked and uses no CPU at all, which is why
 *  the CPU load in Case Study 4 is so low (about 0.03%).
 */
#include "DAVE.h"               // gives us the DAVE apps (LEDs) and the RTOS functions
#include "BlowerSpeedCtrl.h"    // includes HvacSettings.h (the message format and the queue)

/* The latest HVAC settings received.
 * Static so only this file can change them, volatile so they show in the debugger and uC/Probe. */
static volatile uint8_t inBlowerSpeedCmd;   // blower speed (0 to 7)
static volatile uint8_t inRightTempCmd;     // right temperature
static volatile uint8_t inLeftTempCmd;      // left temperature

/* Turns the LEDs on and off to show the blower speed. It is written at the bottom of the file. */
static void setSignals(uint8_t blowerSpeed);

/* The thread function. The RTOS starts it once and it never returns.
 * argument is not used. */
void runBlowerSpeedCtrl(void const *argument)
{
	osEvent event;    // what we get back from the queue (a status and the value)
	uint32_t msg;     // the packed 32-bit value with all three settings in it
	uint8_t speed;    // a copy of the blower speed that we can check and limit

	(void)argument;   // tells the compiler we know argument is not used

	/* A thread must loop forever. */
	while (1)
	{
		/* Wait here until something is put on the queue.
		 * osWaitForever means wait as long as it takes. The thread is blocked
		 * while it waits, so it uses no CPU. The CAN interrupt wakes it up by
		 * putting a new value on the queue. */
		event = osMessageGet(message_q_id, osWaitForever);

		/* Check we really got a message (and not some other result). */
		if (event.status == osEventMessage)
		{
			/* Get the 32-bit value out of the event. */
			msg = event.value.v;

			/* Unpack the three settings from the one number.
			 * The macros are in HvacSettings.h. */
			inLeftTempCmd    = HVAC_UNPACK_LEFT(msg);     // bits 16-23
			inRightTempCmd   = HVAC_UNPACK_RIGHT(msg);    // bits 8-15
			inBlowerSpeedCmd = HVAC_UNPACK_BLOWER(msg);   // bits 0-7

			/* Limit the speed to 7 (full speed). */
			speed = inBlowerSpeedCmd;
			if (speed > BLOWER_SPEED_MAX)
			{
				speed = BLOWER_SPEED_MAX;
			}

			/* Show the speed on the LEDs. */
			setSignals(speed);
		}
		/* Then go back round and wait for the next message. */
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
