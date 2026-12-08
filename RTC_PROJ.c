
/**
 * @file    rtc_proj.c
 * @brief   RTC initialization, time display, and alarm management.
 *
 * @details This module configures the Real-Time Clock (RTC), initializes
 *          the system date and time, manages RTC alarm interrupts, and
 *          controls street lights based on predefined ON/OFF timings.
 *
 *          The RTC alarm interrupt is used to switch the street lights
 *          ON and OFF at the configured start and end times.
 *
 * @author  Project Development Team
 * @date    13-Nov-2026
 */

//header_files.h
#include <lpc214x.h>
#include "defines.h"
#include "delay.h"
#include "types.h"
#include "LCD.h"
#include "LCD_defines.h"
#include "RTC_defines.h"

#include "header.h"

/*=============================================================================
 * GLOBAL VARIABLES
 *============================================================================*/

/**
 * @brief Street-light operating schedule.
 *
 * @details
 * start_hour : Hour at which street lights are switched ON.
 * end_hour   : Hour at which street lights are switched OFF.
 * start_min  : Minute component of the ON time.
 * end_min    : Minute component of the OFF time.
 * alarm      : Indicates the next expected RTC alarm action.
 *
 * @note Time values are configured in 24-hour format.
 */
u32 start_hour = 19;
u32 end_hour   = 6;
u32 start_min  = 0;
u32 end_min    = 30;
u32 alarm      = 0;

/**
 * @brief External flag used to indicate an RTC-related update request.
 *
 * @details This flag is set by another module and checked by set_alarm()
 *          to update the RTC alarm configuration.
 */
extern volatile u32 flag;

/**
 * @brief Abbreviated names of the days of the week.
 *
 * @details The array index corresponds to the RTC day-of-week value.
 *          Index 0 represents Sunday and index 6 represents Saturday.
 */

/*=============================================================================
 * FUNCTION DEFINITIONS
 *============================================================================*/


void RTC_ISR(void) __irq
{

    if (ILR & 0x02)
    {
        /* Clear the RTC alarm interrupt pending flag. */
        ILR = 0x02;

        if (alarm == 0)
        {
            ALHOUR = end_hour;
            ALMIN  = end_min;

            /* Update the alarm state. */
            alarm = 1;
        }
        else
        {
            /* Switch street lights OFF. */

            /* Configure the next alarm for street-light ON time. */
            ALHOUR = start_hour;
            ALMIN  = start_min;

            /* Update the alarm state. */
            alarm = 0;
        }
    }

    /* Signal completion of the interrupt service to the VIC. */
    VICVectAddr = 0;
}


void RTC_INTERUPT(void)
{
   
    /* Clear pending RTC interrupt flags. */
    ILR = CLR_INT;

    /* Disable counter increment interrupts. */
    CIIR = 0x00;

    /* Enable RTC interrupt in the VIC. */
    VICIntEnable|= 1 << 13;

    /* Configure RTC interrupt as an IRQ interrupt. */
    VICIntSelect &= ~(1 << 13);

    /* Enable vectored interrupt slot 0 for RTC interrupt channel 13. */
    VICVectCntl0 = 0x20 | 13;

    /* Register the RTC interrupt service routine. */
    VICVectAddr0 = (unsigned long)RTC_ISR;

}

 void RTC_INIT(void)
 {
	CCR = CLK_ENABLE|CLK_CLSRC;
	set_alarm();
	AMR = 0XF9;
	flag=1;
 }

/**
 * @brief Updates the RTC alarm based on the external update flag.
 *
 * @details Checks whether the external flag is set. If set, determines
 *          the appropriate next alarm time based on the current RTC hour
 *          and the configured street-light operating schedule.
 *
 *          If the current time falls outside the scheduled ON period,
 *          the alarm is configured for the next ON time.
 *
 *          Otherwise, the alarm is configured for the OFF time.
 *
 *          After updating the alarm registers, the external flag is cleared.
 *
 * @param None
 *
 * @return None
 *
 * @note The current implementation evaluates the operating schedule
 *       using the hour field only.
 */
void set_alarm(void)
{
    if (flag == 1)
    {
	  if(start_hour>end_hour)
	  {
       start_great_end();
	  }
	  else if(end_hour>start_hour)
	  {
		end_great_start();		
	  }
        flag = 0;
   }
}


void start_great_end(void)
{
	if (HOUR > end_hour && HOUR < start_hour)
        {
            ALHOUR = start_hour;
            ALMIN  = start_min;
            alarm = 0;
        }
	else if((HOUR>=start_hour && MIN>start_min) || (HOUR<start_hour && HOUR < end_hour) ||
	         (HOUR <= end_hour && MIN<end_min))
	    {
		 	ALHOUR = end_hour;
		 	ALMIN = end_min;
			alarm = 1;
	    }
    else if(HOUR>=end_hour && HOUR<start_hour && MIN>end_min)
        {
            ALHOUR = start_hour;
            ALMIN  = start_min;
            alarm = 0;
        }
}

void end_great_start(void)
{
	if((HOUR<end_hour && HOUR<start_hour) || HOUR>end_hour && HOUR>start_hour)
	{
		ALHOUR = start_hour;
		ALMIN = start_min;
		alarm=0;
	}
	else if ((HOUR>=start_hour && MIN>=start_min) || (HOUR<end_hour && HOUR>start_hour)
	         || (HOUR<=end_hour && MIN<end_min))
	{
		ALHOUR = end_hour;
		ALMIN = end_min;
		alarm =1; 
	}
}
