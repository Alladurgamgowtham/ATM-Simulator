//lcd.c
// Include the required header file.
#include "lcd_defines.h"
// Include the required header file.
#include "defines.h"
// Include the required header file.
#include "types.h"
// Include the required header file.
#include "delay.h"
// Include the required header file.
#include<lpc21xx.h>

// Define a function and its parameter list.
void WriteLCD(u8 byte)
{
        //select write operation
        // Clear the selected GPIO output bit(s) low.
        IOCLR0=1<<LCD_RW;
        //place any byte on data pins d0 to d7
        // Execute this function call or statement.
        WRITEBYTE(IOPIN0,LCD_DATA,byte);
        //provide high to low pulse for latching
        // Set the selected GPIO output bit(s) high.
        IOSET0=1<<LCD_EN;
        // Wait for the specified time interval.
        delay_us(1);
        // Clear the selected GPIO output bit(s) low.
        IOCLR0=1<<LCD_EN;
        // Wait for the specified time interval.
        delay_ms(2);
}
// Define a function and its parameter list.
void CmdLCD(u8 cmd)
{
        //select cmd register
        // Clear the selected GPIO output bit(s) low.
        IOCLR0=1<<LCD_RS;
        //write any cmd to lcd
        // Execute this function call or statement.
        WriteLCD(cmd);
}

// Define a function and its parameter list.
void InitLCD(void)
{
        //cfg lcd connection gpio output pins
        //WRITEBYTE(IODIR0,LCD_DATA,0xFF);
        //SETBIT(IODIR0,LCD_RS);
        //SETBIT(IODIR0,LCD_RW);
        //SETBIT(IODIR0,LCD_EN);
        // Configure the selected GPIO pin direction.
        IODIR0|=(0xFF<<LCD_DATA)|(1<<LCD_RS)|
                // Execute this function call or statement.
                (1<<LCD_RW)|(1<<LCD_EN);
        //power on delay
        // Wait for the specified time interval.
        delay_ms(15);
        // Send a command to control the LCD.
        CmdLCD(0x30);
        // Wait for the specified time interval.
        delay_ms(4);
        // Wait for the specified time interval.
        delay_us(100);
        // Send a command to control the LCD.
        CmdLCD(0x30);
        // Wait for the specified time interval.
        delay_us(100);
        // Send a command to control the LCD.
        CmdLCD(0x30);
        // Send a command to control the LCD.
        CmdLCD(MODE_8BIT_2LINE);
        // Send a command to control the LCD.
        CmdLCD(DSP_ON_CUR_OFF);
        // Send a command to control the LCD.
        CmdLCD(CLEAR_LCD);
        // Send a command to control the LCD.
        CmdLCD(SHIFT_CUR_RIGHT);
}

// Define a function and its parameter list.
void CharLCD(u8 asciiVal)
{
        //select data register
        // Set the selected GPIO output bit(s) high.
        IOSET0=1<<LCD_RS;
        //write to ddram via data register
        // Execute this function call or statement.
        WriteLCD(asciiVal);
}

// Define a function and its parameter list.
void StrLCD(char *s)
{
        // Repeat the following block while the condition remains true.
        while(*s)
                // Display one character on the LCD.
                CharLCD(*s++);
}

// Define a function and its parameter list.
void U32LCD(u32 n)
{
        // Declare the variable(s) used by this routine.
        s32 i=0; u8 a[10];
        // Check the condition before executing the following block.
        if(n==0)
        {
                // Display one character on the LCD.
                CharLCD('0');
        }
  // Execute this alternative block when the preceding condition is false.
  else
        {
                // Repeat the following block while the condition remains true.
                while(n>0)
                {
                        // Perform the operation or assignment in this statement.
                        a[i++]=(n%10)+48;
                        // Perform the operation or assignment in this statement.
                        n/=10;
                }
                // Run the loop using its initialization, condition and update expressions.
                for(--i;i>=0;i--)
                {
                        // Display one character on the LCD.
                        CharLCD(a[i]);
                }
        }
}

// Define a function and its parameter list.
void S32LCD(s32 n)
{
        // Check the condition before executing the following block.
        if(n<0)
        {
                // Display one character on the LCD.
                CharLCD('-');
                // Perform the operation or assignment in this statement.
                n=-n;
        }
        // Display an unsigned integer value on the LCD.
        U32LCD(n);
}

// Define a function and its parameter list.
void F32LCD(f32 fn,u8 nDP)
{
   // Declare the variable(s) used by this routine.
   u32 n,i;
         // Check the condition before executing the following block.
         if(fn<0.0)
         {
                 // Display one character on the LCD.
                 CharLCD('-');
                 // Perform the operation or assignment in this statement.
                 fn=-fn;
         }
   		  // Perform the operation or assignment in this statement.
   		  n=fn;
  		  // Display an unsigned integer value on the LCD.
  		  U32LCD(n);
          // Display one character on the LCD.
          CharLCD('.');
         // Run the loop using its initialization, condition and update expressions.
         for(i=0;i<nDP;i++)
         {
                // Perform the operation or assignment in this statement.
                fn=(fn-n) * 10;
                // Perform the operation or assignment in this statement.
                n=fn;
			    // Display one character on the LCD.
			    CharLCD(n+48);
         }
}
	     
