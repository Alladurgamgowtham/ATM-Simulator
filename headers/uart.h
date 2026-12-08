//uart.h
// Include the required header file.
#include "types.h"
// Define a function and its parameter list.
void UART0_Init(void);
// Define a function and its parameter list.
void UART0_Tx(u8 sDat);
// Define a function and its parameter list.
void UART0_Rx(void);
//secondary drives
// Define a function and its parameter list.
void U0_TxStr(char *);
// Define a function and its parameter list.
void U0_TxU32(u32);
// Define a function and its parameter list.
void U0_TxS32(s32);
// Define a function and its parameter list.
void U0_TxF32(f32,u8);
// Execute this function call or statement.
s8* U0_RxStr(void);
