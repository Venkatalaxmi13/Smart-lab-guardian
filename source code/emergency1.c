//lcd.c                                                                                                                                                                                                                
#include "types.h"
#include <lpc21xx.h>
#include "defines.h"
#include "lcd_defines.h"
#include "delay.h"
#include "lcd.h"

// Function to write 8-bit data or command to LCD
void WriteLcd(u8 dat)
{
    // Write any byte to D0-D7
    //WRITEBYTE(IOPIN0,LCD_DATA,dat);

    // Clear the previous data from LCD data pins
    IOCLR0=(0XFF << LCD_DATA);

    // Send 8-bit data to LCD data pins
    IOSET0=((u32)dat<<LCD_DATA);

    // Select write operation
    IOCLR0=1<<LCD_RW;

    // Provide high-to-low pulse on Enable pin
    IOSET0=1<<LCD_EN;
    delay_us(1);
    IOCLR0=1<<LCD_EN;

    // Delay between bytes
    delay_ms(2);
}

// Function to send commands to LCD
void CmdLcd(u8 cmd)
{
    // Select command register
    IOCLR0=1<<LCD_RS;

    // Write command through LCD data pins
    WriteLcd(cmd);
}

// Function to display a single character on LCD
void CharLcd(u8 asciival)
{
    // Select data register
    IOSET0=1<<LCD_RS;

    // Send ASCII value to LCD
    WriteLcd(asciival);   
}

// Function to initialize LCD
void InitLcd(void)
{
    // Configure GPIO pins connected to LCD as output
    IODIR0|=((0XFF<<LCD_DATA)|(1<<LCD_RS)|(1<<LCD_RW)|(1<<LCD_EN));

    // Wait for LCD power-on initialization
    delay_ms(15);

    // Initialize LCD in 8-bit mode
    CmdLcd(0X30);
    delay_ms(4);
    delay_us(100);

    // Send initialization command again
    CmdLcd(0X30);
    delay_us(100);

    // Send initialization command for the third time
    CmdLcd(0X30);

    // Configure LCD for 8-bit mode and 2 lines
    CmdLcd(MODE_8BIT_2LINE);

    // Turn ON display with cursor blinking
    CmdLcd(DSP_ON_CUR_BLK);

    // Clear LCD display
    CmdLcd(CLEAR_LCD);

    // Shift cursor towards right
    CmdLcd(SHIFT_CUR_RIGHT);
}

// Function to display a string on LCD
void StrLcd(s8 *s)
{
    // Display characters until null character is encountered
    while(*s)
        CharLcd(*s++);
}

// Function to display an unsigned 32-bit integer on LCD
void U32Lcd(u32 n)
{
    u8 a[10];
    s32 i=0;

    // Check whether the number is zero
    if(n==0)
    {
        CharLcd('0');
    }
    else
    {
        // Extract individual digits and store them in reverse order
        while(n>0)
        {
            a[i]=(n%10)+48;
            n/=10;
            i++;
        }

        // Display digits in the correct order
        for(--i;i>=0;i--)
        {
            CharLcd(a[i]);
        }
    }
}

// Function to display a signed 32-bit integer on LCD
void S32Lcd(s32 sn)
{
    // Check whether the number is negative
    if(sn<0)
    {
        // Display negative sign
        CharLcd('-');

        // Convert negative number into positive
        sn=-sn;
    }

    // Display the number
    U32Lcd(sn);
}

// Function to display a floating-point number on LCD
void F32Lcd(f32 fN,u8 ndp)
{
    u32 n,i;

    // Check whether the number is negative
    if(fN<0.0)
    {
        // Display negative sign
        CharLcd('-');

        // Convert negative number into positive
        fN=-fN;
    }

    // Extract and display integer part
    n=fN;
    U32Lcd(n);

    // Display decimal point
    CharLcd('.');

    // Extract and display decimal digits
    for(i=0;i<ndp;i++)
    {
        fN=(fN-n)*10;
        n=fN;
        CharLcd(n+48);
    }
}

// Function to create custom characters in CGRAM
void BuildCGRAM(u8 *p,u8 nBytes)
{
    u32 i;

    // Go to CGRAM starting address
    CmdLcd(GOTO_CGRAM_START);

    // Select data register
    IOSET0=1<<LCD_RS;

    // Select write operation
    IOCLR0=1<<LCD_RW;

    // Write custom character data to CGRAM
    for(i=0;i<nBytes;i++)
    {
        WriteLcd(p[i]);
    }

    // Go back to DDRAM/display
    CmdLcd(GOTO_LINE1_POS0);
}                                                 