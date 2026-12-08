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
	Initlcd();                        
	delay_ms(100); 
	Initkpm();                      
	Init_ADC();
	set_external_interrupt();            
	RTC_INIT();
    RTC_INTERUPT();                   
	while(1)                            
	{

		display_time();
		Read_ADC(ADC_ChanNo,&dVAL,&eAR);
		Read_adc_time_lights(dVAL);
		if(external_int==1)                   
		{
			external_int_occur();             
			set_alarm();                      
			external_int=0;
		}		
	}
}



