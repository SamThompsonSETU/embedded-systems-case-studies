/*
 * main.c
 *
 *  Created on: 2026 Sep 23 12:29:52
 *  Author: sover
 *
 *  Case Study 2 - Interrupt-driven design
 *
 *  This is where the program starts. The big difference from Case Study 1 is
 *  that main() does NOT call the blower functions any more:
 *    - runBlowerSpeedCtrl() is called by the CAN receive interrupt, only when
 *      a new HVAC message arrives (set up in the DAVE INTERRUPT app "CanIsr").
 *    - runBlowerTest() is called every 200 ms by a SysTick software timer
 *      (set up below), and only in test mode.
 *  So the main loop is empty. The CPU only does real work when an interrupt
 *  happens, which brings the CPU load down from 100% to about 0.02%.
 */

#include "DAVE.h"                 //Declarations from DAVE Code Generation (includes SFR declaration)
#include "BlowerSpeedCtrl.h"      // the blower controller (now run by the CAN interrupt)
#ifdef TESTMODE
#include "BlowerTest.h"           // the tester, only needed in test mode
#endif

/* Set this to 1 to save power:
 *   - the CPU goes to sleep in the main loop until the next interrupt (__WFI)
 *   - the TestNode CAN controller is switched off when not in test mode
 * Set it to 0 to leave the CPU spinning in the empty loop (easier to debug). */
#define LOW_POWER   0

#ifdef TESTMODE
/* The tester sends a fake HVAC message every 200 ms.
 * 200,000 us = 200 ms, which matches how often the real HVAC panel sends it. */
#define BLOWER_TEST_PERIOD_US   200000U

/* These are global and volatile so they can be checked in the debugger. */
volatile uint32_t blowerTestTimerId;               // the ID of the software timer (0 means it failed)
volatile SYSTIMER_STATUS_t blowerTestTimerStatus;  // whether the timer started OK
#endif

/**

 * @brief main() - Application entry point
 *
 * <b>Details of function</b><br>
 * This routine is the application entry point. It is invoked by the device startup code. It is responsible for
 * invoking the APP initialization dispatcher routine - DAVE_Init() and hosting the place-holder for user application
 * code.
 */

int main(void)
{
  DAVE_STATUS_t status;

  /* Set up all the DAVE apps: CAN nodes, LEDs, PWM, the CAN interrupt and SYSTIMER.
   * After this, the CAN interrupt is already switched on and ready. */
  status = DAVE_Init();           /* Initialization of DAVE APPs  */

  /* If the set-up failed, there is no point carrying on, so just stop here. */
  if (status != DAVE_STATUS_SUCCESS)
  {
    /* Placeholder for error handler code. The while loop below can be replaced with an user error handler. */
    XMC_DEBUG("DAVE APPs initialization failed\n");

    while(1U)
    {
      /* stuck here on purpose - something went wrong at start-up */
    }
  }

#ifdef TESTMODE
  /* Make a software timer that calls runBlowerTest() every 200 ms.
   * SYSTIMER uses SysTick, a timer built into the Cortex-M0 core, so none
   * of the CCU4 timers get used up for this.
   *   - BLOWER_TEST_PERIOD_US  : how often to call it (200 ms)
   *   - SYSTIMER_MODE_PERIODIC : keep calling it again and again (not just once)
   *   - runBlowerTest          : the function to call
   *   - NULL                   : no extra data passed to the function */
  blowerTestTimerId = SYSTIMER_CreateTimer(BLOWER_TEST_PERIOD_US,
                                           SYSTIMER_MODE_PERIODIC,
                                           runBlowerTest,
                                           NULL);
  /* If the timer was made OK (ID is not 0), start it running. */
  if (blowerTestTimerId != 0U)
  {
    /* Timer is created successfully. Start/Run Software Timer */
    blowerTestTimerStatus = SYSTIMER_StartTimer(blowerTestTimerId);
  }
#endif

#if LOW_POWER
#ifndef TESTMODE
  /* Not in test mode, so the TestNode is not needed.
   * Switch its CAN controller off to save a bit of power. */
  XMC_CAN_NODE_Disable(TestNode.node_ptr);
#endif
#endif

  /* The main loop. It does nothing on purpose.
   * All the real work happens in the interrupts. */
  /* Placeholder for user application code. The while loop below can be replaced with user application code. */
  while(1U)
  {
#if LOW_POWER
    /* __WFI = "Wait For Interrupt". The CPU goes to sleep here and only
     * wakes up when an interrupt happens (a CAN message or the SysTick timer).
     * After the interrupt is dealt with, it comes back here and sleeps again. */
    __WFI();
#endif
  }
}
