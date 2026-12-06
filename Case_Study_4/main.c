/*
 * main.c
 *
 *  Created on: 2026 Sep 23 12:29:52
 *  Author: sover
 *
 *  Case Study 4 - RTOS Design #2: message passing + fixed priorities
 *
 *  What is new compared to Case Study 3:
 *    - The CAN message is now read by an interrupt (CanRxIsr.c), not polled.
 *    - The interrupt puts the HVAC settings into a message queue.
 *    - BlowerCtrl waits on that queue, so it has no CAN code in it any more.
 *    - The threads have different priorities, picked using Rate Monotonic
 *      Scheduling (RMS): the shorter the period, the higher the priority.
 *    - There is a new low-priority thread, PotMonitor, that reads the
 *      potentiometer knob using the ADC.
 */

#include "DAVE.h"                 //Declarations from DAVE Code Generation (includes SFR declaration)
#include "BlowerSpeedCtrl.h"      // the blower controller thread
#include "BlowerTest.h"           // the tester thread
#include "PotMonitor.h"           // the potentiometer thread

/* The ID numbers the RTOS gives each thread when it is created. */
osThreadId tid_BlowerSpeedCtrlThread;          // ID for the blower controller thread
osThreadId tid_BlowerTestThread;               // ID for the tester thread
osThreadId tid_PotMonitorThread;               // ID for the potentiometer thread

/* Thread definitions: function, priority, number of copies, stack size in bytes.
 * The priorities follow Rate Monotonic Scheduling (shortest period = highest priority):
 *   BlowerCtrl - must deal with each message within 100 ms -> High
 *   BlowerTest - runs every 200 ms                          -> Normal
 *   PotMonitor - runs every 250 ms                          -> BelowNormal (lowest) */
osThreadDef(runBlowerSpeedCtrl, osPriorityHigh, 1, 512);       // smaller stack (512) because it does less work now
#ifdef TESTMODE
osThreadDef(runBlowerTest, osPriorityNormal, 1, 1024);         // only exists in test mode
#endif
osThreadDef(runPotMonitor, osPriorityBelowNormal, 1, 512);

/* The message queue that carries the HVAC settings from the CAN interrupt
 * to the BlowerCtrl thread. It can hold up to 5 values, and each value is
 * one 32-bit number (all three settings packed together, see HvacSettings.h). */
osMessageQDef(message_q, 5, uint32_t);         // Declare a message queue
osMessageQId message_q_id;                     // Declare an ID for the message queue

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

  /* Set up all the DAVE apps: CAN nodes, LEDs, ADC, the CAN interrupt,
   * the RTOS and the trace timer. */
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

  /* Get the RTOS kernel ready before making any threads or queues. */
  osKernelInitialize();

  /* Create the blower controller thread first, because the queue needs its ID. */
  tid_BlowerSpeedCtrlThread = osThreadCreate(osThread(runBlowerSpeedCtrl), NULL);

  /* Create the message queue. The second part says which thread reads from it
   * (BlowerCtrl). Until this is done, message_q_id is NULL, and the CAN
   * interrupt checks for that so it does not use the queue too early. */
  message_q_id = osMessageCreate(osMessageQ(message_q), tid_BlowerSpeedCtrlThread);

#ifdef TESTMODE

  /* Trigger the Blower Test application periodically only if operating in test mode. */
  /* In test mode, create the tester thread that sends fake HVAC messages. */
  tid_BlowerTestThread = osThreadCreate(osThread(runBlowerTest), NULL);

#endif

  /* Create the potentiometer thread (the new feature in Case Study 4). */
  tid_PotMonitorThread = osThreadCreate(osThread(runPotMonitor), NULL);

  /* Start the RTOS scheduler. From now on the RTOS decides which thread runs.
   * If it works, this never comes back. */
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
 * It just adds 1 to a counter. FreeRTOS uses the counter to work out how
 * long each thread has run, which shows up as the "Run Count" in Ozone.
 *
 */

/* The counter. Volatile because it changes inside an interrupt. */
volatile uint32_t g_stat_timer_ticks;

void FreeRtosTraceIsr( void )
{

  /* Increment the tick count used for FreeRTOS tracing. */
  /* Add one more 50 us tick. */
  g_stat_timer_ticks++;
}
