
/*******************************************************************************
 * File Name    : ext_proj.c
 * Description  : External Interrupt Configuration and User Interface
 *                for RTC Time, Date and Street Light Scheduling.
 *
 * Description:
 * 1. Configures External Interrupt 0 (EINT0).
 * 2. Enables the corresponding interrupt in the VIC.
 * 3. Handles the external interrupt through an ISR.
 * 4. Allows the user to update RTC time, date and street light schedules.
 ******************************************************************************/

#include "header_files.h"
#include "header.h"
#include "EXT_defines.h"
#include "uart0_defines.h"

/*******************************************************************************
 * GLOBAL VARIABLES
 ******************************************************************************/

volatile u32 external_int = 0, flag = 0;

extern s32 start_hour, end_hour, start_min, end_min;


/*******************************************************************************
 * Function Name : external_ISR
 * Description   : External Interrupt 0 Service Routine.
 *
 * Operation:
 * 1. Sets the external interrupt flag to indicate an interrupt occurrence.
 * 2. Clears the pending External Interrupt 0 flag.
 * 3. Resets the VICVectAddr register to indicate completion of ISR execution.
 ******************************************************************************/

void external_ISR(void) __irq
{
    external_int = 1;

    EXTINT = EXT0_INT_CLR;

    VICVectAddr = 0;
}


/*******************************************************************************
 * Function Name : set_external_interrup
 * Description   : Configures External Interrupt 0 and its VIC settings.
 *
 * Operation:
 * 1. Configures the corresponding pin for EINT0 functionality.
 * 2. Clears any previously pending external interrupt.
 * 3. Configures the interrupt for edge-sensitive triggering.
 * 4. Selects IRQ mode for the corresponding VIC interrupt channel.
 * 5. Enables the interrupt channel in the VIC.
 * 6. Assigns the ISR to VIC vector slot 3.
 ******************************************************************************/

void set_external_interrupt(void)
{
    /* Configure the interrupt pin for EINT0 functionality. */
    PINSEL1 &= ~(3 << ((20-16) * 2));
    PINSEL1 |= PIN_EXT_FUNC;

    /* Clear any pending External Interrupt 0 request. */
    EXTINT = EXT0_INT_CLR;

    /* Configure External Interrupt 0 for edge-sensitive triggering. */
    EXTMODE = EXT0_MODE_EDG_SEN;

    /* Configure the VIC interrupt channel in IRQ mode. */
    VICIntSelect &= ~(1 << EXT0_CHAN_NO);

    /* Enable External Interrupt 0 in the VIC. */
    VICIntEnable |= (1 << EXT0_CHAN_NO);

    /* Enable vector slot 3 and assign priority to the interrupt channel. */
    VICVectCntl3 = 0x20 | EXT0_CHAN_NO;

    /* Register the External Interrupt 0 service routine. */
    VICVectAddr3 = (unsigned int)external_ISR;
}


/*******************************************************************************
 * Function Name : external_int_occur
 * Description   : Provides a user interface for updating RTC parameters
 *                 and street light operating schedules.
 *
 * User Options:
 * 1. Update RTC time (Hours, Minutes and Seconds).
 * 2. Update RTC date (Year, Month, Date and Day of Week).
 * 3. Configure street light ON and OFF schedules.
 * 4. Exit the configuration menu.
 *
 * Validation:
 * Input values are checked against their respective valid ranges before
 * updating the corresponding RTC registers or scheduling variables.
 ******************************************************************************/

void external_int_occur(void)
{     
    s32 choice1=0,quitflag = 0;
    while (1)
    {
        /* Display the RTC configuration menu on the LCD. */
        Cmdlcd(CLEAR_LCD);
        Cmdlcd(GOTO_LINE1_POS0);
        Strlcd("1.TIME");

        Cmdlcd(GOTO_LINE1_POS0 + 8);
        Strlcd("2.DATE");

        Cmdlcd(GOTO_LINE2_POS0);
        Strlcd("3.LI_TIME");

        Cmdlcd(GOTO_LINE2_POS0 + 10);
        Strlcd("4.QUIT");

        /* Read the user's menu selection. */
        choice1 = ReadNum();
        switch (choice1)
        {
            /*******************************************************************
             * CASE 1: RTC TIME CONFIGURATION
             *
             * Reads and validates hours, minutes and seconds.
             * Updates the corresponding RTC registers after validation.
             *******************************************************************/

            case 1:
            {
			set_time();
            }
            break;


            /*******************************************************************
             * CASE 2: RTC DATE CONFIGURATION
             *
             * Reads and validates the year, month, date and day of the week.
             * Updates the RTC date registers with the validated values.
             *******************************************************************/

            case 2:
            {
               set_date();
            }
            break;


            /*******************************************************************
             * CASE 3: STREET LIGHT SCHEDULE CONFIGURATION
             *
             * Reads and validates the ON and OFF time boundaries.
             * The scheduling variables are updated for use by the RTC-based
             * street light control logic.
             *******************************************************************/

            case 3:
            {
                set_lights_time();
            }
            break;


            /*******************************************************************
             * CASE 4: EXIT CONFIGURATION MENU
             *
             * Sets the exit flag to terminate the configuration menu.
             *******************************************************************/

            case 4:
            {
                quitflag = 1;
            }
            break;


            /*******************************************************************
             * DEFAULT: INVALID MENU SELECTION
             *
             * Displays an error message when the entered option is invalid.
             *******************************************************************/

            default:
            {
                Cmdlcd(CLEAR_LCD);
                Cmdlcd(GOTO_LINE1_POS0);
                Strlcd("INVALID OPTION");
                delay_s(1);
                Cmdlcd(CLEAR_LCD);
            }
        }

        /* Exit the configuration menu when the user selects option 4. */
        if (quitflag == 1)
        {
            break;
        }
    }
}

