// Include the required header file.
#include "lcd.h"
// Include the required header file.
#include "lcd_defines.h"
// Include the required header file.
#include "kpm.h"
// Include the required header file.
#include "delay.h"
// Include the required header file.
#include "transaction.h"
// Include the required header file.
#include "transaction_history.h"
// Include the required header file.
#include "uart.h"
// Include the required header file.
#include "interrupt.h"
// Include the required header file.
#include "rtc.h"
// Include the required header file.
#include "atm_run.h"
// Include the required header file.
#include "types.h"

// Define ACC_NO for reuse in the program.
#define ACC_NO 1111
// Define MAX for reuse in the program.
#define MAX 3
// Include the required header file.
#include<stdio.h>
// Include the required header file.
#include<lpc21xx.h>
//extern volatile int flag;

// Declare a variable that is defined in another source file.
extern s32 sec,min,hour;
// Declare a variable that is defined in another source file.
extern s32 day,month,year;
// Declare a variable that is defined in another source file.
extern char log[200];
//volatile unsigned char flag=0;

// Declare the variable(s) used by this routine.
u32 PIN=3333;
// Declare the variable(s) used by this routine.
u32 acc_num,pin,cnt=0,val;

// Define a function and its parameter list.
int atm_login()
{
	// Configure the selected GPIO pin direction.
	IODIR0|=1<<2;
	// Clear the selected GPIO output bit(s) low.
	IOCLR0=1<<2;
	// Repeat the following block while the condition remains true.
	while(1)
	{
	   // Display the supplied text on the LCD.
	   StrLCD("Welcome!....");
	   // Send a command to control the LCD.
	   CmdLCD(GOTO_LINE2_POS0);
	   // Display the supplied text on the LCD.
	   StrLCD("ATM SIMULATOR!...");
	   // Wait for the specified time interval.
	   delay_s(1);
		// Repeat the following block while the condition remains true.
		while(1)
		{
		    // Execute this function call or statement.
		    Display_RTC();
			// Check the condition before executing the following block.
			if(flag==1)
	   		{
	       		// Execute this function call or statement.
	       		Set_date_time();
		   		// Perform the operation or assignment in this statement.
		   		flag=0;
	   		}
			// Wait for the specified time interval.
			delay_s(2);
			// Exit the current loop or switch statement.
			break;
		}
	    // Send a command to control the LCD.
	    CmdLCD(0x01);
// Mark a label that can be used as a jump destination.
acc:   CmdLCD(GOTO_LINE1_POS0);
	    // Display the supplied text on the LCD.
	    StrLCD("Enter Account No");
		// Perform the operation or assignment in this statement.
		acc_num=set_number();
		// Send a command to control the LCD.
		CmdLCD(0x01);
		// Check the condition before executing the following block.
		if(ACC_NO!=acc_num)
		// Send a command to control the LCD.
		{	CmdLCD(GOTO_LINE1_POS0);
			// Display the supplied text on the LCD.
			StrLCD("INVALID ACC NO");
			// Wait for the specified time interval.
			delay_s(3);
			// Send a command to control the LCD.
			CmdLCD(0x01);
			// Jump to the specified label.
			goto acc;
		}
		// Execute this alternative block when the preceding condition is false.
		else 
		{
		    // Send a command to control the LCD.
		    CmdLCD(0x01);
// Mark a label that can be used as a jump destination.
pwd:	    CmdLCD(GOTO_LINE1_POS0);
	    	// Display the supplied text on the LCD.
	    	StrLCD("Enter Pin");
		    // Read the password digits entered through the keypad.
		    pin=Read_Password();
			// Send a command to control the LCD.
			CmdLCD(0x01);
			// Check the condition before executing the following block.
			if(pin==PIN)
			{
			  // Send a command to control the LCD.
			  CmdLCD(GOTO_LINE1_POS0);
			  // Display the supplied text on the LCD.
			  StrLCD("LOGIN SUCCESS");
			  // Read the current RTC date and time values.
			  RTC_Read(&sec,&min,&hour,&day,&month,&year);
			  // Transmit the supplied text through UART0.
			  U0_TxStr("\r\n=======================================================================\r\n");
			  // Format data as text and store it in the destination buffer.
			  sprintf(log,"[%02u-%02u-%04u/%02u:%02u:%02u] ACC:%u :LOGIN SUCCESS\r\n",day,month,year,hour,min,sec,acc_num);
		   	  // Transmit the supplied text through UART0.
		   	  U0_TxStr(log);
			  // Transmit the supplied text through UART0.
			  U0_TxStr("\r\n=======================================================================\r\n");
			  // Wait for the specified time interval.
			  delay_s(2);
			  // Send a command to control the LCD.
			  CmdLCD(0x01);
			   // Return the specified value to the calling function.
			   return 1;
			}
			// Execute this alternative block when the preceding condition is false.
			else
			{
			   // Send a command to control the LCD.
			   CmdLCD(GOTO_LINE1_POS0);
			   // Display the supplied text on the LCD.
			   StrLCD("INVALID PASSWORD");
			   // Wait for the specified time interval.
			   delay_s(2);
			   // Send a command to control the LCD.
			   CmdLCD(0x01);
			   // Perform the operation or assignment in this statement.
			   cnt++;
			   // Check the condition before executing the following block.
			   if(cnt==MAX)
			   {
			     // Send a command to control the LCD.
			     CmdLCD(GOTO_LINE1_POS0);
			     // Display the supplied text on the LCD.
			     StrLCD("TRY AFTER 24Hrs!..");
				 // Set the selected GPIO output bit(s) high.
				 IOSET0=1<<2;
				 // Wait for the specified time interval.
				 delay_ms(500);
				 // Clear the selected GPIO output bit(s) low.
				 IOCLR0=1<<2;
				 //delay_ms(500);
				 // Send a command to control the LCD.
				 CmdLCD(0x01);	
			   }
			   // Execute this alternative block when the preceding condition is false.
			   else
			   {
			   		// Jump to the specified label.
			   		goto pwd;
			   }	
			}		 
		}
	}		
}
// Define a function and its parameter list.
void change_pin()
{
    // Declare the variable(s) used by this routine.
    u32 old_pin,new_pin;
	// Send a command to control the LCD.
	CmdLCD(0x01);
// Mark a label that can be used as a jump destination.
old:StrLCD("Enter old pin");
    // Read the password digits entered through the keypad.
    old_pin=Read_Password();
    // Check the condition before executing the following block.
    if(old_pin==PIN)
    {
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
       // Display the supplied text on the LCD.
       StrLCD("Enter new pin");
       // Read the password digits entered through the keypad.
       new_pin=Read_Password();
       // Perform the operation or assignment in this statement.
       PIN=new_pin;
       // Send a command to control the LCD.
       CmdLCD(0x01);
	   // Read the current RTC date and time values.
	   RTC_Read(&sec,&min,&hour,&day,&month,&year);
	   // Transmit the supplied text through UART0.
	   U0_TxStr("\r\n=======================================================================\r\n");
	   // Format data as text and store it in the destination buffer.
	   sprintf(log,"[%02u-%02u-%04u/%02u:%02u:%02u] ACC:%u :PIN CHANGED SUCCESSFULLY\r\n",day,month,year,hour,min,sec,ACC_NO);
	   // Transmit the supplied text through UART0.
	   U0_TxStr(log);
	   // Transmit the supplied text through UART0.
	   U0_TxStr("\r\n=======================================================================\r\n");
       // Display the supplied text on the LCD.
       StrLCD("chg successful");
    
    }
    // Execute this alternative block when the preceding condition is false.
    else
    {
       // Send a command to control the LCD.
       CmdLCD(0x01);
       // Display the supplied text on the LCD.
       StrLCD("Invalid Pin");
	   // Send a command to control the LCD.
	   CmdLCD(0x01);
       // Jump to the specified label.
       goto old;
    }

}
// Define a function and its parameter list.
void atm_menu()
{
			  // Repeat the following block while the condition remains true.
			  while(1)
			  {
			  		// Check the condition before executing the following block.
			  		if(flag==1)
	 				{
	    				// Execute this function call or statement.
	    				Set_date_time();
						// Perform the operation or assignment in this statement.
						flag=0;
	 				}
			         // Send a command to control the LCD.
			         CmdLCD(GOTO_LINE1_POS0);
					 // Display the supplied text on the LCD.
					 StrLCD("1.BAL 2.WDL 3.DEP");
					 // Send a command to control the LCD.
					 CmdLCD(GOTO_LINE2_POS0);
					 // Display the supplied text on the LCD.
					 StrLCD("4.PIN CHG 5.TRF 6.EX");
					 // Wait for the specified time interval.
					 delay_s(1);
			  		 // Read the keypad and obtain the pressed key value.
			  		 val=KeyScan();
					 // Send a command to control the LCD.
					 CmdLCD(0x01);
					 // Repeat the following block while the condition remains true.
					 while(ColScan()==0);
					 // Select a branch based on the expression value.
					 switch(val)
					 {
					 	// Handle this matching case value.
					 	case 1:Balance(ACC_NO);
						       // Exit the current loop or switch statement.
						       break;
						// Handle this matching case value.
						case 2:Withdraw(ACC_NO);
							   // Exit the current loop or switch statement.
							   break;
						// Handle this matching case value.
						case 3:Deposit(ACC_NO);
							   // Exit the current loop or switch statement.
							   break;
						// Handle this matching case value.
						case 4:change_pin();
							   // Exit the current loop or switch statement.
							   break;
						// Handle this matching case value.
						case 5:Display_History();
							   // Exit the current loop or switch statement.
							   break;
						// Handle this matching case value.
						case 6:break;	
					 }
					 // Check the condition before executing the following block.
					 if(val==6)
					 {
					   	// Read the current RTC date and time values.
					   	RTC_Read(&sec,&min,&hour,&day,&month,&year);
						// Transmit the supplied text through UART0.
						U0_TxStr("\r\n=======================================================================\r\n");
			  			// Format data as text and store it in the destination buffer.
			  			sprintf(log,"[%02u-%02u-%04u/%02u:%02u:%02u] ACC:%u :LOGOUT\r\n",day,month,year,hour,min,sec,ACC_NO);
		   	  			// Transmit the supplied text through UART0.
		   	  			U0_TxStr(log);
						// Send a command to control the LCD.
						CmdLCD(0x01);
						// Transmit the supplied text through UART0.
						U0_TxStr("\r\n=======================================================================\r\n");
						// Display the supplied text on the LCD.
						StrLCD("THANK YOU!.....");
						// Transmit the supplied text through UART0.
						U0_TxStr("THANK YOU!...........\r\n\r\n");
						// Wait for the specified time interval.
						delay_s(1);
						// Send a command to control the LCD.
						CmdLCD(0x01);
					 	// Exit the current loop or switch statement.
					 	break;
					 }
					// Check the condition before executing the following block.
					if(flag==1)
	   				{
	       				// Execute this function call or statement.
	       				Set_date_time();
		   				// Perform the operation or assignment in this statement.
		   				flag=0;
	   				}
			  }
}
// Define a function and its parameter list.
void atm_run()
{
  // Repeat the following block while the condition remains true.
  while(1)
  {
     // Check the condition before executing the following block.
     if(flag==1)
	 {
	    // Execute this function call or statement.
	    Set_date_time();
		// Perform the operation or assignment in this statement.
		flag=0;
	 }
	// Check the condition before executing the following block.
	if(atm_login())
	{
		// Execute this function call or statement.
		atm_menu();
    }
  }
}
