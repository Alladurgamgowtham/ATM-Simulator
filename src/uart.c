// Include the required header file.
#include<lpc21xx.h>
// Include the required header file.
#include "types.h"
// Include the required header file.
#include "uart.h"
// Include the required header file.
#include "uart_defines.h"
// Define a function and its parameter list.
void UART0_Init(void)
{
	// Configure the pin function using the pin-select register.
	PINSEL0 &=~((3<<2)|(3<<0));
//	PINSEL0 |=(1<<TXD0_PIN_FUNC|1<<RXD0_PIN_FUNC);
// Configure the pin function using the pin-select register.
PINSEL0|=0x05;
	// Perform the operation or assignment in this statement.
	U0LCR=((1<<DLAB_BIT)|(_8BIT<<WORD_LEN_SEL_BITS));
	// Perform the operation or assignment in this statement.
	U0DLL=DIVISOR;
	// Perform the operation or assignment in this statement.
	U0DLM=DIVISOR>>8;
	// Perform the operation or assignment in this statement.
	U0LCR &=~(1<<DLAB_BIT);
}
// Define a function and its parameter list.
void UART0_Tx(u8 sDat)
{
	// Perform the operation or assignment in this statement.
	U0THR=sDat;
	// Repeat the following block while the condition remains true.
	while(((U0LSR>>TEMT_BIT)&1)==0);
}
/*void UART0_Rx(void)
{
	while(((U0LSR>>DR_BIT)&1)==0);
	return U0RBR;
}*/
// Define a function and its parameter list.
void U0_TxStr(char *s)
{

	// Repeat the following block while the condition remains true.
	while(*s)
	{
		// Transmit one byte through UART0.
		UART0_Tx(*s++);
	}
}
// Define a function and its parameter list.
void U0_TxU32(u32 n)
{
	// Declare the variable(s) used by this routine.
	s32 i=0;u8 a[10];
	// Check the condition before executing the following block.
	if(n==0)
	{
		// Transmit one byte through UART0.
		UART0_Tx('0');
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
	}
	// Run the loop using its initialization, condition and update expressions.
	for(--i;i>=0;i--)
	{
		// Transmit one byte through UART0.
		UART0_Tx(a[i]);
	}
}
// Define a function and its parameter list.
void U0_Tx32(s32 n)
{
	// Check the condition before executing the following block.
	if(n<0)
	{
		// Transmit one byte through UART0.
		UART0_Tx('-');
		// Perform the operation or assignment in this statement.
		n=-n;
	}
	// Transmit one byte through UART0.
	UART0_Tx(n);
}
// Define a function and its parameter list.
void U0_F32(f32 fn,u8 nDP)
{
	// Declare the variable(s) used by this routine.
	u32 n,i;
	// Check the condition before executing the following block.
	if(fn<0.0)
	{
		// Transmit one byte through UART0.
		UART0_Tx('-');
		// Perform the operation or assignment in this statement.
		fn=-fn;
	}
	// Perform the operation or assignment in this statement.
	n=fn;
	// Transmit one byte through UART0.
	UART0_Tx(n);
	// Transmit one byte through UART0.
	UART0_Tx('.');
	// Run the loop using its initialization, condition and update expressions.
	for(i=0;i<nDP;i++)
	{
		// Perform the operation or assignment in this statement.
		fn=(fn-n)*10;
		// Perform the operation or assignment in this statement.
		n=fn;
		// Transmit one byte through UART0.
		UART0_Tx(n+48);
	}
}
/*s8* U0_RxStr(void)
{
	static s8 rBuff[100];
	s8 t,i=0;
	while(1)
	{
		t=UART0_Rx();
		rBuff[i]=t;
		if((t=='\n')||(t=='\r'))
		{
			rBuff[i]='\0';
			break;
		}
		i++;
	}
	U0_TxStr("\n\r");
	return rBuff;
}*/
