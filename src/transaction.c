// Include the required header file.
#include "lcd.h"
// Include the required header file.
#include "lcd_defines.h"
// Include the required header file.
#include "kpm.h"
// Include the required header file.
#include "types.h"
// Include the required header file.
#include "transaction.h"
// Include the required header file.
#include "transaction_history.h"
// Include the required header file.
#include "delay.h"
// Include the required header file.
#include "rtc.h"
// Include the required header file.
#include "uart.h"
// Include the required header file.
#include<lpc21xx.h>
// Include the required header file.
#include<stdio.h>

// Declare the variable(s) used by this routine.
u32 Bal,amnt;;
// Declare the variable(s) used by this routine.
s32 sec,min,hour;
// Declare the variable(s) used by this routine.
s32 day,month,year;
// Declare the variable(s) used by this routine.
char log[200];
// Define a function and its parameter list.
void Balance(u32 acc_no)
{
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Execute this function call or statement.
	Display_RTC();
	// Wait for the specified time interval.
	delay_ms(1000);
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Send a command to control the LCD.
	CmdLCD(GOTO_LINE1_POS0);
    // Display the supplied text on the LCD.
    StrLCD("Available Bal..");
	// Send a command to control the LCD.
	CmdLCD(GOTO_LINE2_POS0);
    // Display an unsigned integer value on the LCD.
    U32LCD(Bal);
	// Wait for the specified time interval.
	delay_s(2);
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Read the current RTC date and time values.
	RTC_Read(&sec,&min,&hour,&day,&month,&year);
	// Transmit the supplied text through UART0.
	U0_TxStr("\r\n=======================================================================\r\n");
	// Format data as text and store it in the destination buffer.
	sprintf(log,"Account Number:%u\r\n",acc_no);
	// Transmit the supplied text through UART0.
	U0_TxStr(log); 
	// Format data as text and store it in the destination buffer.
	sprintf(log,"Date          :%02u-%02u-%04u\r\n",day,month,year);
	// Transmit the supplied text through UART0.
	U0_TxStr(log);
	// Format data as text and store it in the destination buffer.
	sprintf(log,"Time          :%02u:%02u:%02u\r\n",hour,min,sec);
	// Transmit the supplied text through UART0.
	U0_TxStr(log);
	// Transmit the supplied text through UART0.
	U0_TxStr("Transaction      :Balance Enquiry\r\n");
	// Format data as text and store it in the destination buffer.
	sprintf(log,"Balance       :%u",Bal);
	// Transmit the supplied text through UART0.
	U0_TxStr(log);
	// Transmit the supplied text through UART0.
	U0_TxStr("\r\n=======================================================================\r\n");
	//sprintf(log,"[%02u-%02u-%04u/%02u:%02u:%02u] ACC:%u :BALANCE Rs.%u/-\r\n",day,month,year,hour,min,sec,acc_no,Bal);
	//U0_TxStr(log);
}
// Define a function and its parameter list.
void Withdraw(u32 acc_no)
{
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Execute this function call or statement.
	Display_RTC();
	// Wait for the specified time interval.
	delay_ms(1000);	
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Display the supplied text on the LCD.
	StrLCD("Avbl 100 200 500 Rs");
	// Wait for the specified time interval.
	delay_s(1);
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Send a command to control the LCD.
	CmdLCD(GOTO_LINE1_POS0);
	// Display the supplied text on the LCD.
	StrLCD("Enter Amnt");
	// Perform the operation or assignment in this statement.
	amnt=transaction_amnt();
	// Repeat the following block while the condition remains true.
	while(ColScan()==0);
	// Check the condition before executing the following block.
	if(amnt<=Bal)
	{
	    //u8 log[200];
		// Perform the operation or assignment in this statement.
		Bal-=amnt;
		// Send a command to control the LCD.
		CmdLCD(0x01);
		// Send a command to control the LCD.
		CmdLCD(GOTO_LINE1_POS0);
		// Display the supplied text on the LCD.
		StrLCD("Withdraw success");
		// Wait for the specified time interval.
		delay_s(2);
		// Store the completed transaction in the history.
		Add_History(acc_no,"WITHDRAW",amnt);
	    // Send a command to control the LCD.
	    CmdLCD(0x01);
		// Read the current RTC date and time values.
		RTC_Read(&sec,&month,&year,&day,&hour,&min);
		// Transmit the supplied text through UART0.
		U0_TxStr("\r\n=======================================================================\r\n");
		// Format data as text and store it in the destination buffer.
		sprintf(log,"Account Number:%u\r\n",acc_no);
		// Transmit the supplied text through UART0.
		U0_TxStr(log);
		// Format data as text and store it in the destination buffer.
		sprintf(log,"Date          :%02u-%02u-%04u\r\n",day,month,year);
		// Transmit the supplied text through UART0.
		U0_TxStr(log);
		// Format data as text and store it in the destination buffer.
		sprintf(log,"Time          :%02u:%02u:%02u\r\n",hour,min,sec);
		// Transmit the supplied text through UART0.
		U0_TxStr(log);
		// Transmit the supplied text through UART0.
		U0_TxStr("Transaction      :Cash Withdrawal\r\n");
		// Format data as text and store it in the destination buffer.
		sprintf(log,"Withdraw Amount:%u\r\n",amnt);
		// Transmit the supplied text through UART0.
		U0_TxStr(log);
		// Format data as text and store it in the destination buffer.
		sprintf(log,"Total Balance  :%u",Bal);
		// Transmit the supplied text through UART0.
		U0_TxStr(log);
		// Transmit the supplied text through UART0.
		U0_TxStr("\r\n=======================================================================\r\n");
		//sprintf(log,"[%02u-%02u-%04u/%02u:%02u:%02u] &min,&hour,&day,ACC:%u :WITHDRAW: Rs.%u BALANCE: Rs.%u\r\n",day,month,year,hour,min,sec,acc_no,amnt,Bal);
		//U0_TxStr(log);

	}
	// Execute this alternative block when the preceding condition is false.
	else
	{
		// Send a command to control the LCD.
		CmdLCD(0x01);
	    // Send a command to control the LCD.
	    CmdLCD(GOTO_LINE1_POS0);
		// Display the supplied text on the LCD.
		StrLCD("Insufficient Bal..");
		// Set the selected GPIO output bit(s) high.
		IOSET0=1<<2;
		// Wait for the specified time interval.
		delay_ms(1000);
		// Clear the selected GPIO output bit(s) low.
		IOCLR0=1<<2;
		//delay_ms(500);
		//delay_s(2);
		// Send a command to control the LCD.
		CmdLCD(0x01);

		
	}
}


// Define a function and its parameter list.
void Deposit(u32 acc_no)
{
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Execute this function call or statement.
	Display_RTC();
	// Wait for the specified time interval.
	delay_ms(1000);
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Display the supplied text on the LCD.
	StrLCD("Avbl 100 200 500 Rs");
	// Wait for the specified time interval.
	delay_s(1);
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Send a command to control the LCD.
	CmdLCD(GOTO_LINE1_POS0);
	// Display the supplied text on the LCD.
	StrLCD("Enter Amnt");
	// Perform the operation or assignment in this statement.
	amnt=transaction_amnt();
	// Repeat the following block while the condition remains true.
	while(ColScan()==0);
	// Perform the operation or assignment in this statement.
	Bal+=amnt;
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Send a command to control the LCD.
	CmdLCD(GOTO_LINE1_POS0);
	// Display the supplied text on the LCD.
	StrLCD("Deposit success");
	// Wait for the specified time interval.
	delay_s(2);
	// Store the completed transaction in the history.
	Add_History(acc_no,"DEPOSIT",amnt);
	// Send a command to control the LCD.
	CmdLCD(0x01);
    // Read the current RTC date and time values.
    RTC_Read(&sec,&min,&hour,&day,&month,&year);
	// Transmit the supplied text through UART0.
	U0_TxStr("\r\n=======================================================================\r\n");
	// Format data as text and store it in the destination buffer.
	sprintf(log,"Account Number:%u\r\n",acc_no);
	// Transmit the supplied text through UART0.
	U0_TxStr(log);
	// Format data as text and store it in the destination buffer.
	sprintf(log,"Date          :%02u-%02u-%04u\r\n",day,month,year);
	// Transmit the supplied text through UART0.
	U0_TxStr(log);
	// Format data as text and store it in the destination buffer.
	sprintf(log,"Time          :%02u:%02u:%02u\r\n",hour,min,sec);
	// Transmit the supplied text through UART0.
	U0_TxStr(log);
	// Transmit the supplied text through UART0.
	U0_TxStr("Transaction      :Cash Deposit\r\n");
	// Format data as text and store it in the destination buffer.
	sprintf(log,"Deposit Amount:%u\r\n",amnt);
	// Transmit the supplied text through UART0.
	U0_TxStr(log);
	// Format data as text and store it in the destination buffer.
	sprintf(log,"Total Balance :%u\r\n",Bal);
	// Transmit the supplied text through UART0.
	U0_TxStr(log);
	// Transmit the supplied text through UART0.
	U0_TxStr("\r\n=======================================================================\r\n");

	//sprintf(log,"[%02u-%02u-%04u/%02u:%02u:%02u] ACC:%u DEPOSIT: Rs.%u BALANCE: Rs.%u\r\n",day,month,year,hour,min,sec,acc_no,amnt,Bal);
	//U0_TxStr(log);
}
