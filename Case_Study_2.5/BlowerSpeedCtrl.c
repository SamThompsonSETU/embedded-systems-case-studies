/*
 * BlowerSpeedCtrl.c
 *
 *  Created on: 23 Sep 2026
 *      Author: sover
 */
#include "DAVE.h"
#include "BlowerSpeedCtrl.h"

#define PWM_LED_ACTIVE_LOW     0

#define PWM_DUTY_FULL          10000U

static const uint16_t blowerDutyTable[BLOWER_SPEED_MAX + 1U] =
{
	0U,
	1429U,
	2857U,
	4286U,
	5714U,
	7143U,
	8571U,
	10000U
};

static volatile uint8_t inBlowerSpeedCmd;
static volatile uint8_t inRightTempCmd;
static volatile uint8_t inLeftTempCmd;

static volatile uint16_t outBlowerDuty;

static void setSignals(uint8_t blowerSpeed);

void runBlowerSpeedCtrl(void)
{
	int32_t CANstatus;
	uint8_t speed;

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
}

static void setSignals(uint8_t blowerSpeed)
{
	uint32_t duty;

	if (blowerSpeed & 0x01U) { DIGITAL_IO_SetOutputLow(&LED0); } else { DIGITAL_IO_SetOutputHigh(&LED0); }
	if (blowerSpeed & 0x02U) { DIGITAL_IO_SetOutputLow(&LED1); } else { DIGITAL_IO_SetOutputHigh(&LED1); }
	if (blowerSpeed & 0x04U) { DIGITAL_IO_SetOutputLow(&LED2); } else { DIGITAL_IO_SetOutputHigh(&LED2); }

	outBlowerDuty = blowerDutyTable[blowerSpeed];

#if PWM_LED_ACTIVE_LOW
	duty = PWM_DUTY_FULL - outBlowerDuty;
#else
	duty = outBlowerDuty;
#endif
	(void)PWM_SetDutyCycle(&PWM_0, duty);
}
