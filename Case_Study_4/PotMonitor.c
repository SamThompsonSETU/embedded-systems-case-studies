/*
 * PotMonitor.c
 *
 *  Case Study 4 - low-priority potentiometer task.
 *  Every 250 ms it reads the pot on P2.5 (the ADC converts it continuously)
 *  and maps the knob position to a blower speed 0..7. In test mode that speed
 *  becomes the simulated HVAC command, so turning the knob runs the whole
 *  chain: BlowerTest -> CAN loopback -> CAN Rx ISR -> message queue ->
 *  BlowerCtrl -> LEDs.
 */
#include "DAVE.h"
#include "PotMonitor.h"
#include "HvacSettings.h"
#include "BlowerTest.h"

#define ADC_FULL_SCALE        4095U                                 /* 12-bit conversion */
#define POT_LEVELS            (BLOWER_SPEED_MAX + 1U)               /* 8 blower speeds */
#define POT_COUNTS_PER_LEVEL  ((ADC_FULL_SCALE + 1U) / POT_LEVELS)  /* 512 counts each */
#define POT_HYSTERESIS        40U   /* counts - stops the level flickering at a boundary */

volatile uint16_t potRaw;
volatile uint8_t  potPercent;
volatile uint8_t  potLevel;

/* Only move to a new level once the reading is clearly outside the current band */
static uint8_t potToLevel(uint16_t adc, uint8_t currentLevel)
{
	uint32_t lower = (uint32_t)currentLevel * POT_COUNTS_PER_LEVEL;
	uint32_t upper = lower + POT_COUNTS_PER_LEVEL - 1U;

	if ((((uint32_t)adc + POT_HYSTERESIS) < lower) || ((uint32_t)adc > (upper + POT_HYSTERESIS)))
	{
		return (uint8_t)(adc / POT_COUNTS_PER_LEVEL);
	}

	return currentLevel;
}

void runPotMonitor(void const *argument)
{
	uint8_t newLevel;
	uint8_t firstPass = 1U;

	(void)argument;		/* no thread parameter used */

	while (1)
	{
		/* The ADC converts P2.5 continuously, so just read the latest result */
		potRaw     = (uint16_t)(ADC_MEASUREMENT_GetResult(&ADC_MEASUREMENT_Pot_handle) & ADC_FULL_SCALE);
		potPercent = (uint8_t)(((uint32_t)potRaw * 100U) / ADC_FULL_SCALE);

		if (firstPass)
		{
			newLevel = (uint8_t)(potRaw / POT_COUNTS_PER_LEVEL);
		}
		else
		{
			newLevel = potToLevel(potRaw, potLevel);
		}

		/* onChange: only act when the knob moves to a new level. That also
		 * leaves uC/Probe free to change the speed while the knob is still. */
		if (firstPass || (newLevel != potLevel))
		{
			potLevel  = newLevel;
			firstPass = 0U;

#ifdef TESTMODE
			BlowerTest_SetBlowerSpeed(potLevel);
#endif
		}

		osDelay(POT_PERIOD_MS);
	}
}
