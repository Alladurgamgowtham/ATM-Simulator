//RTC.c
// Include the required header file.
#include<lpc21xx.h>
// Include the required header file.
#include<stdio.h>
// Include the required header file.
#include "types.h"
// Include the required header file.
#include "lcd_defines.h"
// Include the required header file.
#include "lcd.h"
// Include the required header file.
#include "rtc.h"
// Include the required header file.
#include "kpm.h"
// Include the required header file.
#include "atm_run.h"
// Include the required header file.
#include<stdlib.h>
// Include the required header file.
#include "delay.h"
//void atm_login(void);
// Define a function and its parameter list.
void InitRTC(void)
{		 
	// Continue the implementation of this routine.
	CCR=0x02;//Reset RTC
	//CCR|=(1<<4);
	//PREINT=0x1C8;
	//PREFRAC=0x61C0;
	/*SEC=30;
	MIN=22;
	HOUR=6;
	DOM=16;
	MONTH=10;
	YEAR=2026;*/
	// Continue the implementation of this routine.
	CCR=0x11;//Start RTC
}
// Define a function and its parameter list.
void set_Hour()
{
	// Declare the variable(s) used by this routine.
	u32 hour;
	// Send a command to control the LCD.
	CmdLCD(0x01);
// Mark a label that can be used as a jump destination.
chg:StrLCD("set Hour");
    // Perform the operation or assignment in this statement.
    hour=set_number();
	// Check the condition before executing the following block.
	if(hour>0 && hour<24)
	{
	   // Update the corresponding RTC register.
	   HOUR=hour;
	   // Send a command to control the LCD.
	   CmdLCD(GOTO_LINE2_POS0);
	   // Display the supplied text on the LCD.
	   StrLCD("Updated");
	   // Wait for the specified time interval.
	   delay_s(1);
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	}
	// Execute this alternative block when the preceding condition is false.
	else
	{ 
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Display the supplied text on the LCD.
	   StrLCD("Invalid Hour");
	   // Wait for the specified time interval.
	   delay_ms(500);
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Jump to the specified label.
	   goto chg;
	}
}
// Define a function and its parameter list.
void set_Min()
{
	// Declare the variable(s) used by this routine.
	u32 min;
	// Send a command to control the LCD.
	CmdLCD(0x01);
// Mark a label that can be used as a jump destination.
chg:StrLCD("set Min");
    // Perform the operation or assignment in this statement.
    min=set_number();
	// Check the condition before executing the following block.
	if(min>0 && min<60)
	{
	   // Update the corresponding RTC register.
	   MIN=min;
	   // Send a command to control the LCD.
	   CmdLCD(GOTO_LINE2_POS0);
	   // Display the supplied text on the LCD.
	   StrLCD("Updated");
	   // Wait for the specified time interval.
	   delay_s(1);
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	}
	// Execute this alternative block when the preceding condition is false.
	else
	{ 
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Display the supplied text on the LCD.
	   StrLCD("Invalid Min");
	   // Wait for the specified time interval.
	   delay_ms(500);
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Jump to the specified label.
	   goto chg;
	}
}
// Define a function and its parameter list.
void set_Sec()
{
	// Declare the variable(s) used by this routine.
	u32 sec;
	// Send a command to control the LCD.
	CmdLCD(0x01);
// Mark a label that can be used as a jump destination.
chg:StrLCD("set sec");
    // Perform the operation or assignment in this statement.
    sec=set_number();
	// Check the condition before executing the following block.
	if(sec>0 && sec<60)
	{
	   // Update the corresponding RTC register.
	   SEC=sec;
	   // Send a command to control the LCD.
	   CmdLCD(GOTO_LINE2_POS0);
	   // Display the supplied text on the LCD.
	   StrLCD("Updated");
	   // Wait for the specified time interval.
	   delay_s(1);
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	}
	// Execute this alternative block when the preceding condition is false.
	else
	{ 
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Display the supplied text on the LCD.
	   StrLCD("Invalid Sec");
	   // Wait for the specified time interval.
	   delay_ms(500);
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Jump to the specified label.
	   goto chg;
	}
}
// Define a function and its parameter list.
void set_Day()
{
    // Declare the variable(s) used by this routine.
    u32 date;
	// Send a command to control the LCD.
	CmdLCD(0x01);
// Mark a label that can be used as a jump destination.
chg:StrLCD("Set Date");
	// Perform the operation or assignment in this statement.
	date=set_number();
	// Check the condition before executing the following block.
	if(date>0&&date<=31)
	{
	     // Update the corresponding RTC register.
	     DOM=date;
		 // Send a command to control the LCD.
		 CmdLCD(GOTO_LINE2_POS0);
		 // Display the supplied text on the LCD.
		 StrLCD("Updated");
		 // Wait for the specified time interval.
		 delay_s(1);
		 // Send a command to control the LCD.
		 CmdLCD(0x01);
    }
	// Execute this alternative block when the preceding condition is false.
	else
	{ 
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Display the supplied text on the LCD.
	   StrLCD("Invalid Date");
	   // Wait for the specified time interval.
	   delay_ms(500);
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Jump to the specified label.
	   goto chg;
	}
}
// Define a function and its parameter list.
void set_Month()
{
   // Declare the variable(s) used by this routine.
   u32 month;
	// Send a command to control the LCD.
	CmdLCD(0x01);
// Mark a label that can be used as a jump destination.
chg:StrLCD("Set month");
	// Perform the operation or assignment in this statement.
	month=set_number();
	// Check the condition before executing the following block.
	if(month>0&&month<13)
	{
	     // Update the corresponding RTC register.
	     MONTH=month;
		 // Send a command to control the LCD.
		 CmdLCD(GOTO_LINE2_POS0);
		 // Display the supplied text on the LCD.
		 StrLCD("Updated");
		 // Wait for the specified time interval.
		 delay_s(1);
		 // Send a command to control the LCD.
		 CmdLCD(0x01);
    }
	// Execute this alternative block when the preceding condition is false.
	else
	{ 
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Display the supplied text on the LCD.
	   StrLCD("Invalid month");
	   // Wait for the specified time interval.
	   delay_ms(500);
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Jump to the specified label.
	   goto chg;
	}
}			 
// Define a function and its parameter list.
void set_Year()
{
   // Declare the variable(s) used by this routine.
   u32 year;
	// Send a command to control the LCD.
	CmdLCD(0x01);
// Mark a label that can be used as a jump destination.
chg:StrLCD("Set year");
	// Perform the operation or assignment in this statement.
	year=set_number();
	// Check the condition before executing the following block.
	if(year>2025 && year<3000)
	{
	     // Update the corresponding RTC register.
	     YEAR=year;
		 // Send a command to control the LCD.
		 CmdLCD(GOTO_LINE2_POS0);
		 // Display the supplied text on the LCD.
		 StrLCD("Updated");
		 // Wait for the specified time interval.
		 delay_s(1);
		 // Send a command to control the LCD.
		 CmdLCD(0x01);
    }
	// Execute this alternative block when the preceding condition is false.
	else
	{ 
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Display the supplied text on the LCD.
	   StrLCD("Invalid Year");
	   // Wait for the specified time interval.
	   delay_ms(500);
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
	   // Jump to the specified label.
	   goto chg;
	}
}
// Define a function and its parameter list.
void set_Date()
{
     // Declare the variable(s) used by this routine.
     u32 n;
     // Send a command to control the LCD.
     CmdLCD(0x01);
	 // Repeat the following block while the condition remains true.
	 while(1)
	 {
	  		// Display the supplied text on the LCD.
	  		StrLCD("1:DATE 2:MONTH");
			// Send a command to control the LCD.
			CmdLCD(GOTO_LINE2_POS0);
			// Display the supplied text on the LCD.
			StrLCD("3:YEAR 4:Exit");
			// Read the keypad and obtain the pressed key value.
			n=KeyScan();
			// Wait for the specified time interval.
			delay_ms(500);
			// Select a branch based on the expression value.
			switch(n)
			{
			    // Handle this matching case value.
			    case 1:set_Day();
					   // Exit the current loop or switch statement.
					   break;
				// Handle this matching case value.
				case 2:set_Month();
						// Exit the current loop or switch statement.
						break;
				// Handle this matching case value.
				case 3:set_Year();
						// Exit the current loop or switch statement.
						break;
				// Handle this matching case value.
				case 4:CmdLCD(0x01);
				       // Return the specified value to the calling function.
				       return;
			}
	 }
}
// Define a function and its parameter list.
void set_Time()
{
     // Declare the variable(s) used by this routine.
     u32 n;
     // Send a command to control the LCD.
     CmdLCD(0x01);
	 // Repeat the following block while the condition remains true.
	 while(1)
	 {
	  		// Display the supplied text on the LCD.
	  		StrLCD("1:HOUR 2:MIN");
			// Send a command to control the LCD.
			CmdLCD(GOTO_LINE2_POS0);
			// Display the supplied text on the LCD.
			StrLCD("3:SEC 4:Exit");
			// Read the keypad and obtain the pressed key value.
			n=KeyScan();
			// Wait for the specified time interval.
			delay_ms(500);
			// Select a branch based on the expression value.
			switch(n)
			{
			    // Handle this matching case value.
			    case 1:set_Hour();
					   // Exit the current loop or switch statement.
					   break;
				// Handle this matching case value.
				case 2:set_Min();
						// Exit the current loop or switch statement.
						break;
				// Handle this matching case value.
				case 3:set_Sec();
						// Exit the current loop or switch statement.
						break;
				// Handle this matching case value.
				case 4:CmdLCD(0x01);	
				       // Return the specified value to the calling function.
				       return;
			}
	 }
}
// Define a function and its parameter list.
void RTC_Read(s32 *s,s32 *m,s32 *h,s32 *d,s32 *M,s32 *y)
{
	*s=SEC;
	*m=MIN;
	*h=HOUR;
	*d=DOM;
	*M=MONTH;
	*y=YEAR;
}
// Define a function and its parameter list.
void Display_RTC(void)
{
	// Declare the variable(s) used by this routine.
	s32 sec,min,hour;
	// Declare the variable(s) used by this routine.
	s32 day,month,year;
    // Declare the variable(s) used by this routine.
    char line[17];
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Read the current RTC date and time values.
	RTC_Read(&sec,&min,&hour,&day,&month,&year);
	// Send a command to control the LCD.
	CmdLCD(GOTO_LINE1_POS0);
	// Format data as text and store it in the destination buffer.
	sprintf(line,"DATE:%02u/%02u/%04u",day,month,year);
	// Display the supplied text on the LCD.
	StrLCD(line);
	// Send a command to control the LCD.
	CmdLCD(GOTO_LINE2_POS0);
	// Format data as text and store it in the destination buffer.
	sprintf(line,"TIME:%02u:%02u:%02u",hour,min,sec);
	// Display the supplied text on the LCD.
	StrLCD(line);
}
// Define a function and its parameter list.
void Set_date_time(void)
{
	// Declare the variable(s) used by this routine.
	u32 val;
   // Send a command to control the LCD.
   CmdLCD(0x01);
   // Repeat the following block while the condition remains true.
   while(1)
   {
        // Send a command to control the LCD.
        CmdLCD(GOTO_LINE1_POS0);
   		// Display the supplied text on the LCD.
   		StrLCD("1:Date 2:Time 3:EXIT");
		// Read the keypad and obtain the pressed key value.
		val=KeyScan();
		// Wait for the specified time interval.
		delay_ms(500);
		// Select a branch based on the expression value.
		switch(val)
		{
		   // Handle this matching case value.
		   case 1:set_Date();
		   		 // Exit the current loop or switch statement.
		   		 break;
		   // Handle this matching case value.
		   case 2:set_Time();
		   		// Exit the current loop or switch statement.
		   		break;
		   // Handle this matching case value.
		   case 3:CmdLCD(0x01);
		          // Return the specified value to the calling function.
		          return;
		}
   }
}
