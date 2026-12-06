/*
 * PotMonitor.h
 *
 *  Created on: 3 Dec 2026
 *      Author: sover
 *
 *  Header file for the potentiometer thread. This thread reads the knob on
 *  pin P2.5 with the ADC and turns it into a blower speed (0 to 7).
 */

/* This stops the file being included twice by mistake. */
#ifndef POTMONITOR_H_
#define POTMONITOR_H_

#include <stdint.h>   // for uint8_t and uint16_t

/* How often the knob is read, in ms. 250 ms = 4 times a second, which is
 * plenty for a knob turned by hand. It is the longest period of all the
 * threads, so under Rate Monotonic Scheduling it gets the lowest priority. */
#define POT_PERIOD_MS  250U

/* The potentiometer thread. The RTOS starts it, not main(). */
void runPotMonitor(void const *argument);

/* These are made in PotMonitor.c. "extern" lets other files read them. */
extern volatile uint16_t potRaw;      /* latest ADC result, 0..4095 */
extern volatile uint8_t  potPercent;  /* knob position, 0..100 % */
extern volatile uint8_t  potLevel;    /* knob position as a blower speed, 0..7 */

#endif /* POTMONITOR_H_ */
