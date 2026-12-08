//kpm.c
// Include the required header file.
#include <LPC21xx.h>
// Include the required header file.
#include "defines.h"
// Include the required header file.
#include "types.h"
// Include the required header file.
#include "kpm_defines.h"
// Include the required header file.
#include "lcd.h"
// Include the required header file.
#include "lcd_defines.h"
// Include the required header file.
#include "delay.h"
// Define MAX for reuse in the program.
#define MAX 100000
// Declare a variable that is defined in another source file.
extern u32 kpmLUT[][4];
// Declare the variable(s) used by this routine.
u32 row,col,keyV;
// Define a function and its parameter list.
u32 ColScan(void)
{
	// Declare the variable(s) used by this routine.
	u32 status;
	// Perform the operation or assignment in this statement.
	status=READNIBBLE(IOPIN1,COL0);
	// Return the specified value to the calling function.
	return ((status<15) ? 0 : 1);
}
// Define a function and its parameter list.
u32 RowCheck(void)
{
	// Declare the variable(s) used by this routine.
	u32 r;
	// Run the loop using its initialization, condition and update expressions.
	for(r=0;r<=3;r++)
	{
		// Execute this function call or statement.
		WRITENIBBLE(IOPIN1,ROW0,~(1<<r));
		// Check the condition before executing the following block.
		if(ColScan()==0)
		{
			// Exit the current loop or switch statement.
			break;		  
		}
	}														
	// Execute this function call or statement.
	WRITENIBBLE(IOPIN1,ROW0,0);
	// Return the specified value to the calling function.
	return r;
}
// Define a function and its parameter list.
u32 ColCheck(void)
{
	// Declare the variable(s) used by this routine.
	u32 c;
	// Run the loop using its initialization, condition and update expressions.
	for(c=0;c<=3;c++)
	{
		// Check the condition before executing the following block.
		if(READBIT(IOPIN1,COL0+c)==0)
			// Exit the current loop or switch statement.
			break;
	}
	// Return the specified value to the calling function.
	return c;
}
// Define a function and its parameter list.
u32 KeyScan(void)

{
	 // Repeat the following block while the condition remains true.
	 while(ColScan());
   // Perform the operation or assignment in this statement.
   row=RowCheck();
   // Perform the operation or assignment in this statement.
   col=ColCheck();
   //delay_ms(200);
   // Perform the operation or assignment in this statement.
   keyV=kpmLUT[row][col];
   // while(ColScan());
   // Return the specified value to the calling function.
   return keyV; 	
}
// Define a function and its parameter list.
void InitKPM(void)
{
	//all rows grounded(output)
	// Configure the selected GPIO pin direction.
	IODIR1|=15<<ROW0;
	//all cols high (input)
	//IODIR1 &=~(15<<COL0); //default
}
// Declare the variable(s) used by this routine.
u32 kpmLUT[4][4]= 
{
	// Continue the implementation of this routine.
	{1,2,3,'A'},
	// Continue the implementation of this routine.
	{4,5,6,'B'},
	// Continue the implementation of this routine.
	{7,8,9,'C'},
	// Continue the implementation of this routine.
	{'*',0,'#','D'}
}; 
// Define a function and its parameter list.
u32 Read_Password()
{
	// Declare the variable(s) used by this routine.
	u32 num=0,val,digit=0,i=0;
	// Repeat the following block while the condition remains true.
	while(1)
	{
	    // Read the keypad and obtain the pressed key value.
	    val=KeyScan();
		// Repeat the following block while the condition remains true.
		while(ColScan()==0);
		// Check the condition before executing the following block.
		if(val>=0 && val<=9)
		{
			// Send a command to control the LCD.
			CmdLCD(GOTO_LINE2_POS0+(i++));
			// Display one character on the LCD.
			CharLCD('*');
			// Check the condition before executing the following block.
			if(digit<MAX)
			{
			  // Perform the operation or assignment in this statement.
			  num=num*10+val;
			  // Perform the operation or assignment in this statement.
			  digit++;
			}
		}
		// Check this alternative condition when the previous condition is false.
		else if(val==35)
		{
		  // Check the condition before executing the following block.
		  if(digit>0)
		   // Return the specified value to the calling function.
		   return num;
		   //CmdLCD(0x01);
		}
		// Check this alternative condition when the previous condition is false.
		else if(val==42)
		{
			// Check the condition before executing the following block.
			if(digit>0)
			{
			    // Perform the operation or assignment in this statement.
			    digit--;
				// Perform the operation or assignment in this statement.
				i--;
		    	// Perform the operation or assignment in this statement.
		    	num=num/10;
			    // Send a command to control the LCD.
			    CmdLCD(GOTO_LINE2_POS0+i);
			    // Display the supplied text on the LCD.
			    StrLCD(" ");
				// Send a command to control the LCD.
				CmdLCD(GOTO_LINE2_POS0+i);
			}
		}
	}
}
/*u32 get_number()
{
		u32 num=0,i=0,val,digit=0;
		for(i=0;i<4;i++)
		{	
		   val=KeyScan();
		   if(val>=0 && val<=9)
		   {
		      CmdLCD(GOTO_LINE2_POS0+i);
		       U32LCD(val);
		       num=num*10+val;
			   digit++;
		   }
		   else if(val==35)
		   {
		     return num;
		   }
		   else if(val==42)
		   {
		    if(digit>0)
			{
			    digit--;
				i--;
		    	num=num/10;
			    CmdLCD(GOTO_LINE2_POS0+i);
			    StrLCD(" ");
				CmdLCD(GOTO_LINE2_POS0+i);
			}
		   }
		}
}*/
// Define a function and its parameter list.
u32 transaction_amnt()
{
	// Declare the variable(s) used by this routine.
	u32 num=0,val,digit=0,i=0;
	// Repeat the following block while the condition remains true.
	while(1)
	{
	  	// Read the keypad and obtain the pressed key value.
	  	val=KeyScan();
		// Repeat the following block while the condition remains true.
		while(ColScan()==0);
		// Check the condition before executing the following block.
		if(val>=0 && val<=9)
		{
			// Send a command to control the LCD.
			CmdLCD(GOTO_LINE2_POS0+(i++));
			// Display an unsigned integer value on the LCD.
			U32LCD(val);
			// Check the condition before executing the following block.
			if(digit<MAX)
			{
			  // Perform the operation or assignment in this statement.
			  num=num*10+val;
			  // Perform the operation or assignment in this statement.
			  digit++;
			}
		}
		// Check this alternative condition when the previous condition is false.
		else if(val==35)
		{
		  // Check the condition before executing the following block.
		  if(digit>0)
		   {
		      // Check the condition before executing the following block.
		      if(num==0)
			  {
                // Send a command to control the LCD.
                CmdLCD(GOTO_LINE2_POS0);
				// Display the supplied text on the LCD.
				StrLCD("                 ");
				// Send a command to control the LCD.
				CmdLCD(GOTO_LINE2_POS0);
				// Display the supplied text on the LCD.
				StrLCD("Invalid!......");
				// Wait for the specified time interval.
				delay_s(1);
			      // Jump to the specified label.
			      goto e;
			  }
			  // Check the condition before executing the following block.
			  if(num%100!=0)
			  {
			    // Send a command to control the LCD.
			    CmdLCD(GOTO_LINE2_POS0);
				// Display the supplied text on the LCD.
				StrLCD("                 ");
				// Send a command to control the LCD.
				CmdLCD(GOTO_LINE2_POS0);
				// Display the supplied text on the LCD.
				StrLCD("Invalid!......");
				// Wait for the specified time interval.
				delay_s(1);   
				   // Jump to the specified label.
				   goto e;
			  }
		      // Return the specified value to the calling function.
		      return num;
		   }
		}
		// Check this alternative condition when the previous condition is false.
		else if(val==42)
		{
		  	// Check the condition before executing the following block.
		  	if(digit>0)
			{
			    // Perform the operation or assignment in this statement.
			    digit--;
				// Perform the operation or assignment in this statement.
				i--;
		    	// Perform the operation or assignment in this statement.
		    	num=num/10;
			    // Send a command to control the LCD.
			    CmdLCD(GOTO_LINE2_POS0+i);
			    // Display the supplied text on the LCD.
			    StrLCD(" ");
				// Send a command to control the LCD.
				CmdLCD(GOTO_LINE2_POS0+i);
			}
		}
		// Execute this alternative block when the preceding condition is false.
		else
		{
		   // Mark a label that can be used as a jump destination.
		   e:num=0;
		     // Perform the operation or assignment in this statement.
		     digit=0;
			 // Send a command to control the LCD.
			 CmdLCD(GOTO_LINE2_POS0);
			 // Display the supplied text on the LCD.
			 StrLCD("                  ");
		}
	}
}
// Define a function and its parameter list.
u32 set_number()
{
	// Declare the variable(s) used by this routine.
	u32 num=0,val,digit=0,i=0;
	// Repeat the following block while the condition remains true.
	while(1)
	{
	    // Read the keypad and obtain the pressed key value.
	    val=KeyScan();
		// Repeat the following block while the condition remains true.
		while(ColScan()==0);
		// Check the condition before executing the following block.
		if(val>=0 && val<=9)
		{
			// Send a command to control the LCD.
			CmdLCD(GOTO_LINE2_POS0+(i++));
			// Display an unsigned integer value on the LCD.
			U32LCD(val);
			// Check the condition before executing the following block.
			if(digit<MAX)
			{
			  // Perform the operation or assignment in this statement.
			  num=num*10+val;
			  // Perform the operation or assignment in this statement.
			  digit++;
			}
		}
		// Check this alternative condition when the previous condition is false.
		else if(val==35)
		{
		  // Check the condition before executing the following block.
		  if(digit>0)
		   // Return the specified value to the calling function.
		   return num;
		   //CmdLCD(0x01);
		}
		// Check this alternative condition when the previous condition is false.
		else if(val==42)
		{
			// Check the condition before executing the following block.
			if(digit>0)
			{
			    // Perform the operation or assignment in this statement.
			    digit--;
				// Perform the operation or assignment in this statement.
				i--;
		    	// Perform the operation or assignment in this statement.
		    	num=num/10;
			    // Send a command to control the LCD.
			    CmdLCD(GOTO_LINE2_POS0+i);
			    // Display the supplied text on the LCD.
			    StrLCD(" ");
				// Send a command to control the LCD.
				CmdLCD(GOTO_LINE2_POS0+i);
			}
		}
	}
}
