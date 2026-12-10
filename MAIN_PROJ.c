/*@briefly This module is developed to automative street lights 
 *
 *=============discription================================================================================
 *1.In this main functin mainly focus on reading the ADC values from the ADC pheripheral
 *2.without any human (rarely or nor frequently) updating the lights ON or OFF based on time and darkness
 *3.Uses the external interrupt
 *4.Uses RTC interrupt for the time scheduling
 *5.Configured the pins to do perticular task as required
 *
 *
 *
 *=========================================================================================================*/
 
/*=========================================
INCLUDE the header files
==========================================*/

//header_files.h
#include <lpc21xx.h>
#include "defines.h"
#include "delay.h"
#include "types.h"
#include "ADC.h"
#include "LCD.h"
#include "LCD_defines.h"
#include "kpm.h"
#include "kpm_defines.h"
#include "RTC_defines.h"
#include "header.h"  


#define ADC_ChanNo         1

/*===================================================
GLOBAL VARIBLES 
==================================================*/
extern volatile u32 external_int;

main()

{
	
	u16 dVAL; f32 eAR;               
	IODIR1 |=0XF<<STREET_LIGHTS;  
	//initial the lcd for display 
	Initlcd();                        
	delay_ms(100); 
	//initlize the KEYPAD for the inputs 
	Initkpm();    
	//initlize the ADC peripheral to capture the analog voltage 
	Init_ADC();
	//set external interrupt 
	set_external_interrupt();     
	//set the rtc intilization 
	RTC_INIT();
	//set the rtc interrupt in RTC
    RTC_INTERUPT();                   
	while(1)                            
	{
        //display the time and date all other details on lcd
		display_time();
		//read the voltage and digital values from the read_adc function 
		Read_ADC(ADC_ChanNo,&dVAL,&eAR);
		//update the leds based on time and ldr values 
		Read_adc_time_lights(dVAL);
		//if eternal interrupt occurs
		if(external_int==1)                   
		{
			//if any modifications are placed it shows the menu based 
			//options to the user to modify date,time and time boundaries 
			external_int_occur();      
			//set the RTC interrupt based on time change and time boundaries 
			set_alarm();                      
			external_int=0;
		}		
	}
}



