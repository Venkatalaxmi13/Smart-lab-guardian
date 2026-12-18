// LCD.h

#include "types.h"  // Includes user-defined data types (u8, s8, u32, s32, f32)

// Function declarations for LCD operations

void WriteLCD(u8 dat);       // Sends data to the LCD
void CmdLCD(u8 cmd);         // Sends a command to the LCD
void charLCD(u8 asciival);   // Displays a single character on the LCD
void InitLCD(void);          // Initializes the LCD

void StrLCD(s8 *);           // Displays a string on the LCD
void U32LCD(u32);            // Displays an unsigned 32-bit integer
void S32LCD(s32);            // Displays a signed 32-bit integer
void F32LCD(f32,u8);         // Displays a floating-point number with specified precision

void BuildCGRAM(u8 *,u8);    // Creates custom characters in LCD CGRAM
