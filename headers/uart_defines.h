//uart_defines.h
// Define TXD0_PIN_FUNC for reuse in the program.
#define TXD0_PIN_FUNC 0
// Define RXD0_PIN_FUNC for reuse in the program.
#define RXD0_PIN_FUNC 1
// Define BAUD for reuse in the program.
#define BAUD 9600
// Define FOSC for reuse in the program.
#define FOSC 12000000
// Define CCLK for reuse in the program.
#define CCLK 5*FOSC
// Define PCLK for reuse in the program.
#define PCLK (CCLK/4)
// Define DIVISOR for reuse in the program.
#define DIVISOR (PCLK/(16*BAUD))
//defines for UxLCR sfr's
// Define _8BIT for reuse in the program.
#define _8BIT 3
// Define DLAB_BIT for reuse in the program.
#define DLAB_BIT 7
// Define WORD_LEN_SEL_BITS for reuse in the program.
#define WORD_LEN_SEL_BITS 0
//define for UxLSR sfr's
// Define TEMT_BIT for reuse in the program.
#define TEMT_BIT 6
// Define DR_BIT for reuse in the program.
#define DR_BIT 0
