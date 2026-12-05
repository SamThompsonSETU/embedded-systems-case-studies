/*
 * BlowerSpeedCtrl.c
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 *
 *  Case Study 4: BlowerCtrl no longer touches the CAN node. It just waits for
 *  new HVAC settings on the message queue, unpacks them and sets the outputs.
 */
#include "DAVE.h"
#include "BlowerSpeedCtrl.h"

/* Latest HVAC settings received (visible in uC/Probe and Ozone) */
static volatile uint8_t inBlowerSpeedCmd;
static volatile uint8_t inRightTempCmd;
static volatile uint8_t inLeftTempCmd;

static void setSignals(uint8_t blowerSpeed);

void runBlowerSpeedCtrl(void const *argument)
{
	osEvent event;
	uint32_t msg;
	uint8_t speed;

	(void)argument;		/* no thread parameter used */

	while (1)
	{
		/* Wait (thread is blocked, using no CPU) until the CAN Rx ISR
		 * puts new HVAC settings on the queue. */
		event = osMessageGet(message_q_id, osWaitForever);

		if (event.status == osEventMessage)
		{
			msg = event.value.v;

			inLeftTempCmd    = HVAC_UNPACK_LEFT(msg);
			inRightTempCmd   = HVAC_UNPACK_RIGHT(msg);
			inBlowerSpeedCmd = HVAC_UNPACK_BLOWER(msg);

			speed = inBlowerSpeedCmd;
			if (speed > BLOWER_SPEED_MAX)
			{
				speed = BLOWER_SPEED_MAX;
			}

			setSignals(speed);
		}
	}
}

static void setSignals(uint8_t blowerSpeed)
{
	if (blowerSpeed & 0x01U) { DIGITAL_IO_SetOutputLow(&LED0); } else { DIGITAL_IO_SetOutputHigh(&LED0); }
	if (blowerSpeed & 0x02U) { DIGITAL_IO_SetOutputLow(&LED1); } else { DIGITAL_IO_SetOutputHigh(&LED1); }
	if (blowerSpeed & 0x04U) { DIGITAL_IO_SetOutputLow(&LED2); } else { DIGITAL_IO_SetOutputHigh(&LED2); }
}
