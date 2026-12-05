/*
 * PotMonitor.h
 *
 *  Case Study 4 - new low-priority task that polls the potentiometer
 *  (P2.5, on the ADC) and turns it into a cabin blower knob.
 */

#ifndef POTMONITOR_H_
#define POTMONITOR_H_

#include <stdint.h>

/* 250 ms (4 Hz): plenty for a knob turned by hand. It is the longest period
 * in the system, so under Rate Monotonic Scheduling it gets the lowest priority. */
#define POT_PERIOD_MS  250U

void runPotMonitor(void const *argument);

extern volatile uint16_t potRaw;      /* latest ADC result, 0..4095 */
extern volatile uint8_t  potPercent;  /* knob position, 0..100 % */
extern volatile uint8_t  potLevel;    /* knob position as a blower speed, 0..7 */

#endif /* POTMONITOR_H_ */
