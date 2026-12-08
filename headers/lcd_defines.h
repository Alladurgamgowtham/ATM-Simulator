//lcd_defines.h
//HD44780 Commands 
// Define CLEAR_LCD for reuse in the program.
#define CLEAR_LCD            0x01 
// Define RET_CUR_HOME for reuse in the program.
#define RET_CUR_HOME         0x02 
// Define SHIFT_CUR_RIGHT for reuse in the program.
#define SHIFT_CUR_RIGHT      0x06 
// Define SHIFT_CUR_LEFT for reuse in the program.
#define SHIFT_CUR_LEFT       0x07 
// Define DSP_OFF for reuse in the program.
#define DSP_OFF              0x08 
// Define DSP_ON_CUR_OFF for reuse in the program.
#define DSP_ON_CUR_OFF       0x0c 
// Define DSP_ON_CUR_ON for reuse in the program.
#define DSP_ON_CUR_ON        0x0E 
// Define DSP_ON_CUR_BLINK for reuse in the program.
#define DSP_ON_CUR_BLINK     0x0F 
// Define SHIFT_DISP_LEFT for reuse in the program.
#define SHIFT_DISP_LEFT      0x10 
// Define SHIFT_DISP_RIGHT for reuse in the program.
#define SHIFT_DISP_RIGHT     0x14 
// Define MODE_8BIT_1LINE for reuse in the program.
#define MODE_8BIT_1LINE      0x30 
// Define MODE_4BIT_1LINE for reuse in the program.
#define MODE_4BIT_1LINE      0x20 
// Define MODE_8BIT_2LINE for reuse in the program.
#define MODE_8BIT_2LINE      0x38 
// Define MODE_4BIT_2LINE for reuse in the program.
#define MODE_4BIT_2LINE      0x28 
// Define GOTO_LINE1_POS0 for reuse in the program.
#define GOTO_LINE1_POS0      0x80 
// Define GOTO_LINE2_POS0 for reuse in the program.
#define GOTO_LINE2_POS0      0xC0
// Define GOTO_LINE2_POS1 for reuse in the program.
#define GOTO_LINE2_POS1      0xC1
// Define GOTO_LINE3_POS0 for reuse in the program.
#define GOTO_LINE3_POS0      0x94 
// Define GOTO_LINE4_POS0 for reuse in the program.
#define GOTO_LINE4_POS0      0xD4 
// Define GOTO_CGRAM_START for reuse in the program.
#define GOTO_CGRAM_START     0x40

//lcd connection pins
// Define LCD_DATA for reuse in the program.
#define LCD_DATA 8//@p0.8 to p0.15
// Define LCD_RS for reuse in the program.
#define LCD_RS   16//@p0.16
// Define LCD_RW for reuse in the program.
#define LCD_RW   18//@p0.17
// Define LCD_EN for reuse in the program.
#define LCD_EN   17//@p0.18
