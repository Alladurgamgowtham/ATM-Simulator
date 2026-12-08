//interrupt.c
// Include the required header file.
#include "types.h"
// Include the required header file.
#include "interrupt.h"
// Include the required header file.
#include "lcd.h"
// Include the required header file.
#include<lpc21xx.h>
// Declare the variable(s) used by this routine.
volatile int flag=0;
// Define a function and its parameter list.
void eint1_isr(void)__irq
{
    // Perform the operation or assignment in this statement.
    flag=1;
	//Set_date_time();
	// Configure or acknowledge the external interrupt controller.
	EXTINT=0x02;
	// Configure or acknowledge the external interrupt controller.
	VICVectAddr=0x00;
}
// Define a function and its parameter list.
void  Init_EINT1(void)
{
	// Configure the pin function using the pin-select register.
	PINSEL0&=((u32)~3<<6);
	// Configure the pin function using the pin-select register.
	PINSEL0|=eint1_pin_fun;
		//VICIntSelect &=~(1<<eint0_vic_chno);
	// Configure or acknowledge the external interrupt controller.
	VICIntEnable=1<<eint1_vic_chno;
	// Configure or acknowledge the external interrupt controller.
	VICVectCntl0=(1<<5)|eint1_vic_chno;
	// Configure or acknowledge the external interrupt controller.
	VICVectAddr0=(u32)eint1_isr;
	// Configure or acknowledge the external interrupt controller.
	EXTMODE =0x02;	 //Edge-triggering
	//EXTPOLAR |=0x00; //Rising edge
	// Configure or acknowledge the external interrupt controller.
	EXTINT=0x02;//clear pending interrupt
}
