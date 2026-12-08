//interrupt.h
// Define a function and its parameter list.
void eint1_isr(void)__irq;
// Define a function and its parameter list.
void  Init_EINT1(void);
// Define eint1_pin_fun for reuse in the program.
#define eint1_pin_fun 0x000000c0
// Define eint1_vic_chno for reuse in the program.
#define eint1_vic_chno 15
// Declare a variable that is defined in another source file.
extern volatile int flag;
