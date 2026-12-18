// lcd_defines.h

// LCD Command Definitions

#define CLEAR_LCD            0X01  // Clears the LCD display
#define RET_CUR_HOME         0X02  // Returns cursor to home position

// Cursor Movement Commands
#define SHIFT_CUR_RIGHT      0X06  // Moves cursor to the right
#define SHIFT_CUR_LEFT       0X07  // Moves cursor to the left

// Display ON/OFF Commands
#define DSP_OFF              0X08  // Turns OFF the LCD display
#define DSP_0N_CUR_OFF       0X0C  // Turns ON display and turns OFF cursor
#define DSP_ON_CUR_ON        0X0E  // Turns ON display and cursor
#define DSP_ON_CUR_BLK       0X0F  // Turns ON display with blinking cursor

// Display Shift Commands
#define SHIFT_DSP_LEFT       0X10  // Shifts the entire display to the left
#define SHIFT_DSP_RIGHT      0X14  // Shifts the entire display to the right

// LCD Operating Modes
#define MODE_8BIT_1LINE      0X30  // 8-bit mode, single-line display
#define MODE_4BIT_1LINE      0X20  // 4-bit mode, single-line display
#define MODE_8BIT_2LINE      0X38  // 8-bit mode, two-line display
#define MODE_4BIT_2LINE      0X28  // 4-bit mode, two-line display

// LCD Cursor Position Commands
#define GOTO_LINE1_POS0      0X80  // Moves cursor to line 1, position 0
#define GOTO_LINE2_POS0      0XC0  // Moves cursor to line 2, position 0
#define GOTO_LINE3_POS0      0X94  // Moves cursor to line 3, position 0
#define GOTO_LINE4_POS0      0XD4  // Moves cursor to line 4, position 0

// CGRAM Command
#define GOTO_CGRAM_START     0X40  // Sets the starting address of CGRAM

// LCD Pin Connections to LPC21xx

#define LCD_DATA 8   // LCD data pins D0-D7 connected to P0.8-P0.15
#define LCD_RS   16  // Register Select pin connected to P0.16
#define LCD_RW   17  // Read/Write pin connected to P0.17
#define LCD_EN   18  // Enable pin connected to P0.18
