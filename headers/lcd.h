//lcd.h
// Include the required header file.
#include "types.h"
// Define a function and its parameter list.
void WriteLCD(u16 byte);
// Define a function and its parameter list.
void CmdLCD(u16 cmd);
// Define a function and its parameter list.
void InitLCD(void);
// Define a function and its parameter list.
void CharLCD(u16 asciiVal);
// Define a function and its parameter list.
void StrLCD(char *);
// Define a function and its parameter list.
void U32LCD(u32);
// Define a function and its parameter list.
void S32LCD(s32);
// Define a function and its parameter list.
void F32LCD(f32,u16 nDP);
