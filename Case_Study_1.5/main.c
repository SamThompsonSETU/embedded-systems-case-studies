/*
 * main.c
 *
 *  Created on: 2026 Sep 23 12:29:52
 *  Author: sover
 *
 *  Case Study 1 - Superloop design (polling)
 *
 *  This is where the program starts. After setting everything up, it goes
 *  into one big loop that never ends (the "superloop"). Every time round the
 *  loop it calls the blower controller, and in test mode it also calls the
 *  blower tester. Nothing else happens, so the CPU is busy 100% of the time.
 *
 *  This file also has some extra code to measure how long things take,
 *  using a DAVE TIMER app like a stopwatch.
 */

#include "DAVE.h"                 //Declarations from DAVE Code Generation (includes SFR declaration)
#include "BlowerSpeedCtrl.h"      // the blower controller (reads the CAN message, sets the LEDs)
#include "BlowerTest.h"           // the tester (sends fake CAN messages in test mode)

/* These are the three timing modes. Only one is used at a time.
 *   TIMING_NONE      - no timing at all, the program just runs normally
 *   TIMING_FUNCTIONS - time each function on its own (BlowerSpeedCtrl and BlowerTest)
 *   TIMING_LOOP      - time one full trip round the main loop
 */
#define TIMING_NONE       0
#define TIMING_FUNCTIONS  1
#define TIMING_LOOP       2

/* Change this line to pick which timing mode to use. */
#define TIMING_MODE       TIMING_LOOP

/* These variables hold the timing results so they can be read in the debugger.
 * They are volatile so the compiler does not remove them or keep them in a register.
 * All the times are in units of 0.01 us (so 100 = 1 us), because that is what
 * TIMER_GetTime() gives back.
 */
volatile uint32_t timerOverhead;          // how long the stopwatch calls take by themselves
volatile uint32_t ctrlTime, ctrlWCET;     // last time and worst time for runBlowerSpeedCtrl()
volatile uint32_t testTime, testWCET;     // last time and worst time for runBlowerTest()
volatile uint32_t loopTime, loopWCET;     // last time and worst time for one pass of the loop
volatile uint32_t loopFreqHz;             // how many times per second the loop runs (worst case)
volatile uint32_t nyquistHz;              // the Nyquist frequency, which is half the loop frequency

/* The stopwatch functions only get built if timing is turned on. */
#if TIMING_MODE != TIMING_NONE

/* Start the stopwatch from zero.
 * First stop the timer, then clear it back to 0, then start it again. */
static void stopwatchStart(void)
{
  TIMER_Stop(&TIMER_0);     // stop the timer
  TIMER_Clear(&TIMER_0);    // set the timer count back to 0
  TIMER_Start(&TIMER_0);    // start counting again
}

/* Stop the stopwatch and read how much time has gone by.
 * The time the stopwatch itself takes (timerOverhead) is taken away,
 * so we only get the time of the code we actually wanted to measure. */
static uint32_t stopwatchRead(void)
{
  uint32_t t;
  TIMER_Stop(&TIMER_0);           // stop the timer so the value does not keep changing
  t = TIMER_GetTime(&TIMER_0);    // read the time (in 0.01 us units)
  /* Take away the overhead, but never go below 0 */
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

  /* Set up all the DAVE apps (CAN nodes, LEDs, timer, clock).
   * This has to happen before anything else. */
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

#if TIMING_MODE != TIMING_NONE
  /* Measure how long the stopwatch takes when there is nothing between
   * start and read. This is the "overhead" and it gets taken away from
   * every other measurement. It is set to 0 first so stopwatchRead()
   * does not take anything away this one time. */
  timerOverhead = 0U;
  stopwatchStart();
  timerOverhead = stopwatchRead();
#endif

#if TIMING_MODE == TIMING_LOOP
  /* Start the stopwatch before the loop begins, so the first
   * pass of the loop has something to measure. */
  stopwatchStart();
#endif

  /* This is the superloop. It runs forever. */
  /* Placeholder for user application code. The while loop below can be replaced with user application code. */
  while(1U)
  {
#if TIMING_MODE == TIMING_LOOP
    /* ---- Timing one full pass of the loop ---- */
    /* firstPass is static so it keeps its value between loops.
     * It starts at 1 and becomes 0 after the first pass. */
    static uint8_t firstPass = 1U;

    loopTime = stopwatchRead();   // how long the last pass of the loop took
    stopwatchStart();             // start timing the next pass straight away

    if (firstPass)
    {
      /* The very first reading is ignored because it includes the
       * time from before the loop started, so it is not a fair loop time. */
      firstPass = 0U;
    }
    else if (loopTime > loopWCET)
    {
      /* This is the slowest loop seen so far, so save it as the worst case. */
      loopWCET   = loopTime;

      /* Work out the loop frequency. The time is in 0.01 us units, so
       * 1 second = 100,000,000 units. Frequency = 1 / time. */
      loopFreqHz = 100000000U / loopWCET;

      /* The Nyquist frequency is half of the loop frequency. */
      nyquistHz  = loopFreqHz / 2U;
    }
#endif

#if TIMING_MODE == TIMING_FUNCTIONS
    /* ---- Timing runBlowerSpeedCtrl() on its own ---- */
    stopwatchStart();                 // start the stopwatch
    runBlowerSpeedCtrl();             // run the blower controller
    ctrlTime = stopwatchRead();       // see how long it took
    if (ctrlTime > ctrlWCET) { ctrlWCET = ctrlTime; }   // keep the worst (longest) time
#else
    /* Normal case: just run the blower controller. It checks if a new
     * CAN message has come in and updates the LEDs if it has. */
    runBlowerSpeedCtrl();
#endif

#ifdef TESTMODE
    /* The tester only runs in test mode (TESTMODE is set in the project settings). */
#if TIMING_MODE == TIMING_FUNCTIONS
    /* ---- Timing runBlowerTest() on its own ---- */
    stopwatchStart();                 // start the stopwatch
    runBlowerTest();                  // run the tester
    testTime = stopwatchRead();       // see how long it took
    if (testTime > testWCET) { testWCET = testTime; }   // keep the worst (longest) time
#else
    /* Normal case: just run the tester. It sends a fake HVAC message
     * using the values from the uC/Probe sliders. */
    runBlowerTest();
#endif
#endif
  }
}
