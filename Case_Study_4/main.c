/*
 * main.c
 *
 *  Created on: 2026 Sep 23 12:29:52
 *  Author: sover
 *
 *  Case Study 4 - RTOS Design #2: message passing + Rate Monotonic priorities
 *  - A CAN Rx ISR (CanRxIsr.c) replaces polling. It puts the HVAC settings on
 *    a message queue.
 *  - BlowerCtrl waits on that queue, so it has no CAN dependencies.
 *  - A new low-priority PotMonitor task polls the potentiometer on the ADC.
 */

#include "DAVE.h"                 //Declarations from DAVE Code Generation (includes SFR declaration)
#include "BlowerSpeedCtrl.h"
#include "BlowerTest.h"
#include "PotMonitor.h"

/* Rate Monotonic Scheduling: the shorter the period, the higher the priority.
 *   BlowerCtrl  - 100 ms deadline (woken by CAN frames)  -> osPriorityHigh
 *   BlowerTest  - 200 ms period                          -> osPriorityNormal
 *   PotMonitor  - 250 ms period                          -> osPriorityBelowNormal */

osThreadId tid_BlowerSpeedCtrlThread;          // assigned ID for thread 1
osThreadId tid_BlowerTestThread;               // assigned ID for thread 2
osThreadId tid_PotMonitorThread;               // assigned ID for thread 3

// Thread definitions: function, priority, # of instances, stack size (bytes)
osThreadDef(runBlowerSpeedCtrl, osPriorityHigh, 1, 512);
#ifdef TESTMODE
osThreadDef(runBlowerTest, osPriorityNormal, 1, 1024);
#endif
osThreadDef(runPotMonitor, osPriorityBelowNormal, 1, 512);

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

  status = DAVE_Init();           /* Initialization of DAVE APPs  */

  if (status != DAVE_STATUS_SUCCESS)
  {
    /* Placeholder for error handler code. The while loop below can be replaced with an user error handler. */
    XMC_DEBUG("DAVE APPs initialization failed\n");

    while(1U)
    {
    }
  }

  /* Make sure the kernel is initialised before creating threads
   * (harmless if DAVE_Init() has already done it). */
  osKernelInitialize();

  tid_BlowerSpeedCtrlThread = osThreadCreate(osThread(runBlowerSpeedCtrl), NULL);

  /* Message queue from the CAN Rx ISR to the receiving thread, BlowerCtrl */
  message_q_id = osMessageCreate(osMessageQ(message_q), tid_BlowerSpeedCtrlThread);

#ifdef TESTMODE

  /* Trigger the Blower Test application periodically only if operating in test mode. */

  tid_BlowerTestThread = osThreadCreate(osThread(runBlowerTest), NULL);

#endif

  tid_PotMonitorThread = osThreadCreate(osThread(runPotMonitor), NULL);

  osKernelStart();                /* Start the scheduler - does not return if successful */

  /* Only reached if the scheduler failed to start */
  while(1U)
  {
    /* Enter sleep mode to reduce power.  Wake up on the next interrupt. */

    __WFI();
  }
}

/*
 *
 * Tick ISR for FreeRtos runtime tracing period if enabled.
 * Called every 50 us by the FreeRtosTraceTick timer via FreeRtosTraceTickIsr.
 *
 */

volatile uint32_t g_stat_timer_ticks;

void FreeRtosTraceIsr( void )
{

  /* Increment the tick count used for FreeRTOS tracing. */

  g_stat_timer_ticks++;
}
