/*
 * main.c
 *
 *  Created on: 2026 Sep 23 12:29:52
 *  Author: sover
 *
 *  Case Study 3 - RTOS Design #1: Round-Robin Scheduling
 *
 *  This version uses an RTOS (FreeRTOS, through the CMSIS-RTOS functions
 *  that DAVE gives us). Instead of a superloop calling the functions,
 *  BlowerSpeedCtrl and BlowerTest are now two separate threads (tasks).
 *  The RTOS scheduler decides which thread runs and when.
 *
 *  Both threads have the SAME priority, so the scheduler gives them turns
 *  one after the other. This is called round-robin.
 */

#include "DAVE.h"                 //Declarations from DAVE Code Generation (includes SFR declaration)
#include "BlowerSpeedCtrl.h"      // the blower controller thread
#include "BlowerTest.h"           // the tester thread

/* The priority of each thread.
 * Both are osPriorityNormal, which means they are equal, so they take turns.
 * For the starvation test, one of these was changed to osPriorityHigh for a
 * short while. When that happened the other thread never got to run. */
#define BLOWER_CTRL_PRIORITY   osPriorityNormal
#define BLOWER_TEST_PRIORITY   osPriorityNormal

/* How much stack memory each thread gets, in bytes.
 * Every thread needs its own stack to keep its local variables. */
#define THREAD_STACK_SIZE      1024U

/* These hold the ID number the RTOS gives each thread when it is created.
 * The ID can be used later to talk to the thread (we do not need to here). */
osThreadId tid_BlowerSpeedCtrlThread;          // assigned ID for thread 1
osThreadId tid_BlowerTestThread;               // assigned ID for thread 2

/* Thread definitions. Each one tells the RTOS:
 *   which function is the thread, its priority, how many copies (1),
 *   and how big its stack is. */
osThreadDef(runBlowerSpeedCtrl, BLOWER_CTRL_PRIORITY, 1, THREAD_STACK_SIZE);
#ifdef TESTMODE
/* The tester thread is only defined in test mode. */
osThreadDef(runBlowerTest, BLOWER_TEST_PRIORITY, 1, THREAD_STACK_SIZE);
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

  /* Set up all the DAVE apps: CAN nodes, LEDs, the RTOS, and the trace timer. */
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

  /* Get the RTOS kernel ready before making any threads.
   * (DAVE_Init may already have done this, but doing it again does no harm.) */
  osKernelInitialize();

  /* Create the blower controller thread. It does not start running yet,
   * it just gets added to the list of threads that are ready to run. */
  tid_BlowerSpeedCtrlThread = osThreadCreate(osThread(runBlowerSpeedCtrl), NULL);

#ifdef TESTMODE

  /* Trigger the Blower Test application periodically only if operating in test mode. */
  /* In test mode, also create the tester thread that sends the fake HVAC messages. */
  tid_BlowerTestThread = osThreadCreate(osThread(runBlowerTest), NULL);

#endif

  /* Start the RTOS scheduler. From here on the RTOS is in charge and
   * starts switching between the threads. If it works, this line never
   * comes back, so the code below it should never run. */
  osKernelStart();

  /* We only get here if the scheduler failed to start.
   * Sleep to save power and wait for an interrupt. */
  /* Placeholder for user application code. The while loop below can be replaced with user application code. */
  while(1U)
  {
    /* Enter sleep mode to reduce power.  Wake up on the next interrupt. */

    __WFI();
  }
}

/*
 *
 * Tick ISR for FreeRtos runtime tracing period if enabled.
 *
 * This interrupt is called every 50 us by the FreeRtosTraceTick TIMER app.
 * All it does is add 1 to a counter. FreeRTOS reads this counter to work
 * out how long each thread has been running, which is what fills in the
 * "Run Count" column in the Ozone FreeRTOS window. That is how the CPU load
 * was measured.
 *
 */

/* The counter. It is volatile because it changes inside an interrupt. */
volatile uint32_t g_stat_timer_ticks;

void FreeRtosTraceIsr( void )
{

  /* Increment the tick count used for FreeRTOS tracing. */
  /* Add one more 50 us tick to the count. */
  g_stat_timer_ticks++;
}
