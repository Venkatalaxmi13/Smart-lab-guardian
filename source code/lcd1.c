Program: lcd.c
Controller: LPC2148 (ARM7)

Purpose:
To interface a 16x2 LCD with LPC2148 and
perform LCD operations such as displaying
characters, strings, integers, floating-point
numbers and custom characters.
********************************************/

// Include required header files
#include "types.h"
#include <LPC21xx.h>
#include "defines.h"
#include "lcd_defines.h"
#include "delay.h"
#include "LCD.h"

/*================ LCD Write Function ================*/

/*
Function: WriteLCD()

Purpose:
To send one byte of data or command to the LCD.

Parameter:
dat - 8-bit data or command to be sent to LCD.
*/
void WriteLCD(u8 dat )
{
    // Clear the previous data present on LCD data pins D0-D7
    IOCLR0=(0XFF << LCD_DATA);

    // Place the given byte on LCD data pins
    // WRITEBYTE(IOPIN0,LCD_DATA,dat );
    IOSET0=((u32)dat<<LCD_DATA);

    // Select write operation
    IOCLR0 =1<<LCD_RW;

    // Generate HIGH-to-LOW pulse on Enable pin
    IOSET0=1<<LCD_EN;
    delay_us(1);
    IOCLR0=1<<LCD_EN;

    // Provide delay between two LCD operations
    delay_ms(2);
}

/*================ LCD Command Function ================*/

/*
Function: CmdLCD()

Purpose:
To send a command instruction to the LCD.

Parameter:
cmd - Command instruction to be sent.
*/
void CmdLCD(u8 cmd)
{
    // Select LCD command register
    IOCLR0=1<<LCD_RS;

    // Write the command to LCD
    // WRITE CMDS VIA REG
    WriteLCD(cmd);
}

/*================ LCD Character Function ================*/

/*
Function: charLCD()

Purpose:
To display a single character on the LCD.

Parameter:
asciiVal - ASCII value of the character to display.
*/
void charLCD(u8 asciiVal)
{
    // Select LCD data register
    IOSET0=1<<LCD_RS;

    // Write the character to LCD
    WriteLCD(asciiVal);
}

/*================ LCD Initialization Function ================*/

/*
Function: InitLCD()

Purpose:
To configure LCD pins as output and initialize
the LCD in 8-bit, 2-line mode.
*/
void InitLCD(void)
{
    // Configure LCD data pins, RS, RW and EN pins as output
    IODIR0=((0xFF<<LCD_DATA)|(1<<LCD_RS)|(1<<LCD_RW)|(1<<LCD_EN));

    // Wait for LCD power-on initialization
    delay_ms(15);

    // Send initialization commands
    CmdLCD(0x30);
    delay_ms(4);
    delay_us(100);

    CmdLCD(0x30);
    delay_us(100);

    CmdLCD(0x30);

    // Configure LCD in 8-bit, 2-line mode
    CmdLCD(MODE_8BIT_2LINE);

    // Turn ON display, cursor and blinking
    CmdLCD(DSP_ON_CUR_BLK);

    // Clear the LCD display
    CmdLCD(CLEAR_LCD);

    // Shift cursor position to the right
    CmdLCD(SHIFT_CUR_RIGHT);
}

/*================ LCD String Display Function ================*/

/*
Function: StrLCD()

Purpose:
To display a string on the LCD.

Parameter:
s - Pointer to the string to be displayed.
*/
void StrLCD(s8 *s)
{
    // Display each character until null character is reached
    while(*s)
        charLCD(*s++);
}

/*================ Unsigned Integer Display Function ================*/

/*
Function: U32LCD()

Purpose:
To display an unsigned integer on the LCD.

Parameter:
n - Unsigned integer value to be displayed.
*/
void U32LCD(u32 n)
{
    // Array to store individual digits
    u8 a[10];

    // Variable used as array index
    s32 i=0;

    // Check whether the number is zero
    if(n==0)
    {
        charLCD('0');
    }
    else
    {
        // Extract digits one by one in reverse order
        while(n>0)
        {
            a[i]=(n%10)+48;
            n/=10;
            i++;
        }

        // Display digits in correct order
        for(--i;i>=0;i--)
        {
            charLCD(a[i]);
        }
    }
}

/*================ Signed Integer Display Function ================*/

/*
Function: S32LCD()

Purpose:
To display a signed integer on the LCD.

Parameter:
sn - Signed integer value to be displayed.
*/
void S32LCD(s32 sn)
{
    // Check whether the number is negative
    if(sn<0)
    {
        // Display minus sign
        charLCD('-');

        // Convert negative value into positive value
        sn=-sn;
    }

    // Display the integer value
    U32LCD(sn);
}

/*================ Floating Point Display Function ================*/

/*
Function: F32LCD()

Purpose:
To display a floating-point number on the LCD.

Parameters:
fN  - Floating-point number to be displayed.
nDP - Number of digits to display after decimal point.
*/
void F32LCD(f32 fN,u8 nDP)
{
    u32 n,i;

    // Check whether the floating-point number is negative
    if(fN<0.0)
    {
        // Display minus sign
        charLCD('-');

        // Convert negative value into positive value
        fN=-fN;
    }

    // Extract and display the integer part
    n=fN;
    U32LCD(n);

    // Display decimal point
    charLCD('.');

    // Extract and display digits after decimal point
    for(i=0;i<nDP;i++)
    {
        fN=(fN-n)*10;
        n=fN;
        charLCD(n+48);
    }
}

/*================ Custom Character Function ================*/

/*
Function: BuildCGRAM()

Purpose:
To store custom character pattern data in LCD CGRAM.

Parameters:
p      - Pointer to custom character pattern.
nbytes - Number of bytes in the character pattern.
*/
void BuildCGRAM(u8 *p,u8 nbytes)
{
    u32 i;

    // Set LCD address to the beginning of CGRAM
    CmdLCD(GOTO_CGRAM_START);

    // Select LCD data register
    IOSET0=1<<LCD_RS;

    // Select write operation
    IOCLR0=1<<LCD_RW;

    // Write custom character pattern bytes into CGRAM
    for(i=0;i<nbytes;i++)
    {
        WriteLCD(p[i]);
    }

    // Return to DDRAM and set cursor to first position of line 1
    CmdLCD(GOTO_LINE1_POS0);
}
