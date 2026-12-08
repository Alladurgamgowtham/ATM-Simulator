// Include the required header file.
#include<lpc21xx.h>
// Include the required header file.
#include<stdio.h>
// Include the required header file.
#include<string.h>
// Include the required header file.
#include "transaction_history.h"
// Include the required header file.
#include "lcd.h"
// Include the required header file.
#include "rtc.h"
// Include the required header file.
#include "types.h"
// Include the required header file.
#include "uart.h"

// Define MAX_HISTORY for reuse in the program.
#define MAX_HISTORY 10
// Create a type alias for the declared data type.
typedef struct
{
	// Declare the variable(s) used by this routine.
	u32	acc_no;
	// Declare the variable(s) used by this routine.
	char type[20];
	// Declare the variable(s) used by this routine.
	u32 amnt;
	// Declare the variable(s) used by this routine.
	u32 day;
	// Declare the variable(s) used by this routine.
	u32 month;
	// Declare the variable(s) used by this routine.
	u32 year;
	// Declare the variable(s) used by this routine.
	u32 hour;
	// Declare the variable(s) used by this routine.
	u32 min;
	// Declare the variable(s) used by this routine.
	u32 sec;
// Execute this function call or statement.
}History;
// Declare the variable(s) used by this routine.
History h[MAX_HISTORY];
// Declare the variable(s) used by this routine.
u32 h_cnt=0;
// Define a function and its parameter list.
void Add_History(u32 acc_no,char *type,u32 amnt)
{
	// Declare the variable(s) used by this routine.
	u32 i;
	// Check the condition before executing the following block.
	if(h_cnt==MAX_HISTORY)
	{
	 	// Run the loop using its initialization, condition and update expressions.
	 	for(i=0;i<MAX_HISTORY-1;i++)
		{
			// Perform the operation or assignment in this statement.
			h[i]=h[i+1];
		}
		// Perform the operation or assignment in this statement.
		h_cnt=MAX_HISTORY-1;
	}
	// Perform the operation or assignment in this statement.
	i=h_cnt;
	// Perform the operation or assignment in this statement.
	h[i].acc_no=acc_no;
	// Execute this function call or statement.
	strncpy(h[i].type,type,sizeof(h[i].type)-1);
	// Perform the operation or assignment in this statement.
	h[i].type[sizeof(h[i].type)-1]='\0';
	// Perform the operation or assignment in this statement.
	h[i].amnt=amnt;
	// Perform the operation or assignment in this statement.
	h[i].day=DOM;
	// Perform the operation or assignment in this statement.
	h[i].month=MONTH;
	// Perform the operation or assignment in this statement.
	h[i].year=YEAR;
	// Perform the operation or assignment in this statement.
	h[i].hour=HOUR;
	// Perform the operation or assignment in this statement.
	h[i].min=MIN;
	// Perform the operation or assignment in this statement.
	h[i].sec=SEC;
	// Perform the operation or assignment in this statement.
	h_cnt++;
}
// Define a function and its parameter list.
void Display_History(void)
{
	// Declare the variable(s) used by this routine.
	u32 i;
	// Declare the variable(s) used by this routine.
	char buffer[150];
	// Transmit the supplied text through UART0.
	U0_TxStr("\r\n=======================================================================\r\n");
	// Transmit the supplied text through UART0.
	U0_TxStr("Transaction History\r\n");
	// Check the condition before executing the following block.
	if(h_cnt==0)
	{
		// Format data as text and store it in the destination buffer.
		sprintf(buffer,"NO TRANSACTION AVAILABLE\r\n");
		// Transmit the supplied text through UART0.
		U0_TxStr(buffer);
		// Return the specified value to the calling function.
		return;
	}
	// Run the loop using its initialization, condition and update expressions.
	for(i=0;i<h_cnt;i++)
	{
			// Format data as text and store it in the destination buffer.
			sprintf(buffer,"[%02u-%02u-%04u/%02u:%02u:%02u] ACC:%u  Transaction:%s  Amount:Rs.%u\r\n",
			// Execute this function call or statement.
			h[i].day,h[i].month,h[i].year,h[i].hour,h[i].min,h[i].sec,h[i].acc_no,h[i].type,h[i].amnt);
			// Transmit the supplied text through UART0.
			U0_TxStr(buffer);
	}
	// Transmit the supplied text through UART0.
	U0_TxStr("\r\n=======================================================================\r\n");
}
