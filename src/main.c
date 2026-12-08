//main.c
// Include the required header file.
#include "lcd.h"
// Include the required header file.
#include "kpm.h"
// Include the required header file.
#include "uart.h"
// Include the required header file.
#include "rtc.h"
// Include the required header file.
#include "atm_run.h"
// Include the required header file.
#include "delay.h"
// Include the required header file.
#include "interrupt.h"
// Define a function and its parameter list.
int main()
{
	// Execute this function call or statement.
	InitKPM();
	// Execute this function call or statement.
	InitLCD();
	// Execute this function call or statement.
	InitRTC();
	// Execute this function call or statement.
	Init_EINT1();
	// Execute this function call or statement.
	UART0_Init();
	// Transmit the supplied text through UART0.
	U0_TxStr("=============================ATM SIMULATOR==================================\r\n\r\n");
	// Transmit the supplied text through UART0.
	U0_TxStr("ATM Initialising!....................\r\n");
	// Wait for the specified time interval.
	delay_s(1);
	// Transmit the supplied text through UART0.
	U0_TxStr("Initialising Completed!....\r\n\r\n");
	// Transmit the supplied text through UART0.
	U0_TxStr("\r\n=======================================================================\r\n");
	// Send a command to control the LCD.
	CmdLCD(0x01);
	// Execute this function call or statement.
	atm_run();
}
