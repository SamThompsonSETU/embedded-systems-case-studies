/*
 * main.c
 *
 *  Created on: 2026 Sep 23 12:29:52
 *  Author: sover
 */

#include "DAVE.h"                 //Declarations from DAVE Code Generation (includes SFR declaration)
#include "BlowerSpeedCtrl.h"
#ifdef TESTMODE
#include "BlowerTest.h"
#endif

#define LOW_POWER   0

#ifdef TESTMODE
#define BLOWER_TEST_PERIOD_US   200000U

volatile uint32_t blowerTestTimerId;
volatile SYSTIMER_STATUS_t blowerTestTimerStatus;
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

#ifdef TESTMODE
  blowerTestTimerId = SYSTIMER_CreateTimer(BLOWER_TEST_PERIOD_US,
                                           SYSTIMER_MODE_PERIODIC,
                                           runBlowerTest,
                                           NULL);
  if (blowerTestTimerId != 0U)
  {
    /* Timer is created successfully. Start/Run Software Timer */
    blowerTestTimerStatus = SYSTIMER_StartTimer(blowerTestTimerId);
  }
#endif

#if LOW_POWER
#ifndef TESTMODE
  XMC_CAN_NODE_Disable(TestNode.node_ptr);
#endif
#endif

  /* Placeholder for user application code. The while loop below can be replaced with user application code. */
  while(1U)
  {
#if LOW_POWER
    __WFI();
#endif
  }
}
