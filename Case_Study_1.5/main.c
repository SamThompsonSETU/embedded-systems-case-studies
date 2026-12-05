/*
 * main.c
 *
 *  Created on: 2026 Sep 23 12:29:52
 *  Author: sover
 */

#include "DAVE.h"                 //Declarations from DAVE Code Generation (includes SFR declaration)
#include "BlowerSpeedCtrl.h"
#include "BlowerTest.h"

#define TIMING_NONE       0
#define TIMING_FUNCTIONS  1
#define TIMING_LOOP       2

#define TIMING_MODE       TIMING_LOOP

volatile uint32_t timerOverhead;
volatile uint32_t ctrlTime, ctrlWCET;
volatile uint32_t testTime, testWCET;
volatile uint32_t loopTime, loopWCET;
volatile uint32_t loopFreqHz;
volatile uint32_t nyquistHz;

#if TIMING_MODE != TIMING_NONE
static void stopwatchStart(void)
{
  TIMER_Stop(&TIMER_0);
  TIMER_Clear(&TIMER_0);
  TIMER_Start(&TIMER_0);
}

static uint32_t stopwatchRead(void)
{
  uint32_t t;
  TIMER_Stop(&TIMER_0);
  t = TIMER_GetTime(&TIMER_0);
  return (t > timerOverhead) ? (t - timerOverhead) : 0U;
}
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

  status = DAVE_Init();           /* Initialization of DAVE APPs  */

  if (status != DAVE_STATUS_SUCCESS)
  {
    /* Placeholder for error handler code. The while loop below can be replaced with an user error handler. */
    XMC_DEBUG("DAVE APPs initialization failed\n");

    while(1U)
    {
    }
  }

#if TIMING_MODE != TIMING_NONE
  timerOverhead = 0U;
  stopwatchStart();
  timerOverhead = stopwatchRead();
#endif

#if TIMING_MODE == TIMING_LOOP
  stopwatchStart();
#endif

  /* Placeholder for user application code. The while loop below can be replaced with user application code. */
  while(1U)
  {
#if TIMING_MODE == TIMING_LOOP
    static uint8_t firstPass = 1U;
    loopTime = stopwatchRead();
    stopwatchStart();
    if (firstPass)
    {
      firstPass = 0U;
    }
    else if (loopTime > loopWCET)
    {
      loopWCET   = loopTime;
      loopFreqHz = 100000000U / loopWCET;
      nyquistHz  = loopFreqHz / 2U;
    }
#endif

#if TIMING_MODE == TIMING_FUNCTIONS
    stopwatchStart();
    runBlowerSpeedCtrl();
    ctrlTime = stopwatchRead();
    if (ctrlTime > ctrlWCET) { ctrlWCET = ctrlTime; }
#else
    runBlowerSpeedCtrl();
#endif

#ifdef TESTMODE
#if TIMING_MODE == TIMING_FUNCTIONS
    stopwatchStart();
    runBlowerTest();
    testTime = stopwatchRead();
    if (testTime > testWCET) { testWCET = testTime; }
#else
    runBlowerTest();
#endif
#endif
  }
}
