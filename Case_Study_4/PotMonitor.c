/*
 * PotMonitor.c
 *
 *  Created on: 3 Dec 2026
 *      Author: sover
 *
 *  Case Study 4 - the potentiometer thread (the new feature).
 *
 *  The potentiometer is the little knob on the board, connected to pin P2.5.
 *  The ADC turns the knob position into a number from 0 to 4095 (12 bits).
 *  Every 250 ms this thread reads that number and turns it into a blower
 *  speed from 0 to 7, so the knob works like the fan dial in the car.
 *
 *  In test mode, the knob speed is given to BlowerTest as the fake blower
 *  speed. So turning the knob tests the whole chain:
 *    knob -> ADC -> PotMonitor -> BlowerTest -> CAN loopback -> CAN interrupt
 *    -> message queue -> BlowerCtrl -> LEDs
 *
 *  It has the lowest priority because it has the longest period (250 ms),
 *  and a knob turned by hand does not need a fast response.
 */
#include "DAVE.h"           // gives us the DAVE ADC app and the RTOS functions
#include "PotMonitor.h"     // this file's own header (and the 250 ms period)
#include "HvacSettings.h"   // for BLOWER_SPEED_MAX
#include "BlowerTest.h"     // so we can set the fake blower speed

#define ADC_FULL_SCALE        4095U                                 /* biggest number a 12-bit ADC can give (2^12 - 1) */
#define POT_LEVELS            (BLOWER_SPEED_MAX + 1U)               /* 8 blower speeds (0 to 7) */
#define POT_COUNTS_PER_LEVEL  ((ADC_FULL_SCALE + 1U) / POT_LEVELS)  /* 4096 / 8 = 512 ADC counts for each speed */
#define POT_HYSTERESIS        40U   /* counts - stops the level flickering at a boundary */

/* These are global and volatile so they can be watched in the debugger and uC/Probe. */
volatile uint16_t potRaw;       // the raw ADC reading, 0 to 4095
volatile uint8_t  potPercent;   // the knob position as a percentage, 0 to 100
volatile uint8_t  potLevel;     // the knob position as a blower speed, 0 to 7

/* Works out the new level, but only moves to a new level once the reading is
 * clearly outside the current level's band.
 *
 * Why: if the knob sits right on the line between two levels, the ADC reading
 * jitters a tiny bit up and down, and the level would keep flicking between
 * the two. The 40-count margin (hysteresis) stops that. */
static uint8_t potToLevel(uint16_t adc, uint8_t currentLevel)
{
	/* The range of ADC readings that belong to the current level. */
	uint32_t lower = (uint32_t)currentLevel * POT_COUNTS_PER_LEVEL;   // bottom of the band
	uint32_t upper = lower + POT_COUNTS_PER_LEVEL - 1U;              // top of the band

	/* Only change level if the reading is more than 40 counts below the bottom
	 * of the band, or more than 40 counts above the top of it. */
	if ((((uint32_t)adc + POT_HYSTERESIS) < lower) || ((uint32_t)adc > (upper + POT_HYSTERESIS)))
	{
		/* Clearly in a different band, so work out the new level. */
		return (uint8_t)(adc / POT_COUNTS_PER_LEVEL);
	}

	/* Still close to the current band, so stay where we are. */
	return currentLevel;
}

/* The thread function. argument is not used. */
void runPotMonitor(void const *argument)
{
	uint8_t newLevel;          // the level worked out this time
	uint8_t firstPass = 1U;    // 1 the first time round, so we always set a level at the start

	(void)argument;   // tells the compiler we know argument is not used

	/* A thread must loop forever. */
	while (1)
	{
		/* The ADC is set to keep converting all the time in the background,
		 * so we just read the latest result. The "& ADC_FULL_SCALE" keeps only
		 * the 12 result bits. */
		potRaw     = (uint16_t)(ADC_MEASUREMENT_GetResult(&ADC_MEASUREMENT_Pot_handle) & ADC_FULL_SCALE);

		/* Turn the reading into a percentage (0 to 100) for uC/Probe. */
		potPercent = (uint8_t)(((uint32_t)potRaw * 100U) / ADC_FULL_SCALE);

		if (firstPass)
		{
			/* First time: there is no "current level" yet, so just divide. */
			newLevel = (uint8_t)(potRaw / POT_COUNTS_PER_LEVEL);
		}
		else
		{
			/* After that: use the hysteresis function so the level does not flicker. */
			newLevel = potToLevel(potRaw, potLevel);
		}

		/* "onChange": only do something if the knob has moved to a new level.
		 * This also means that while the knob is not being touched, uC/Probe
		 * can still change the speed without the knob fighting it. */
		if (firstPass || (newLevel != potLevel))
		{
			potLevel  = newLevel;   // remember the new level
			firstPass = 0U;         // not the first pass any more

#ifdef TESTMODE
			/* In test mode, use the knob as the fake blower speed that BlowerTest sends. */
			BlowerTest_SetBlowerSpeed(potLevel);
#endif
		}

		/* Wait 250 ms before reading the knob again. The thread is blocked
		 * while it waits, so it uses no CPU. 4 readings a second is plenty
		 * for a knob turned by hand. */
		osDelay(POT_PERIOD_MS);
	}
}
