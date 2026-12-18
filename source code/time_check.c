//time_check.c
#include <LPC21xx.h>
#include "lcd_defines.h"
#include "lcd.h"
#include "types.h"
#include "lab_defines.h"
#include "time_check.h"

// Starting time of device operation
u32 hr_start = 8;
u32 min_start = 30;

// Stopping time of device operation
u32 hr_stop = 20;
u32 min_stop = 1;

// Function to check whether the current time is within operating hours
// Returns 1 if time is inside operating hours, otherwise returns 0
u8 IsWithinTime(s32 hour, s32 min)
{
    // Check whether the current time is greater than or equal to start time
    // and less than stop time
    if((hour > hr_start ||
       (hour == hr_start && min >= min_start)) &&
       (hour <hr_stop ||
       (hour == hr_stop && min < min_stop)))
    {
        // Current time is within operating hours
        return 1;
    }

    // Current time is outside operating hours
    return 0;
}

// Function to check time boundary and control devices
void Check_Time_Boundary(s32 hour, s32 min)
{
    // Check whether the configured start time is greater than or equal to stop time
    if(hr_start > hr_stop ||
       (hr_start == hr_stop && min_start >= min_stop))
    {
        // Turn OFF both LEDs
        IOCLR0 = (1 << LED1) | (1 << LED2);

        // Clear LCD and display invalid boundary message
        CmdLCD(CLEAR_LCD);
        StrLCD("INVALID BOUNDARY");
    }

    // Check whether the current time is within operating hours
    else if(IsWithinTime(hour, min))
    {
        // Turn ON both LEDs
        IOSET0 = (1 << LED1) | (1 << LED2);

        // Clear LCD and display time allowed message
        CmdLCD(CLEAR_LCD);
        StrLCD("TIME ALLOWED");

        // Display device ON status on second LCD line
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("Dev1:ON Dev2:ON");
    }

    // Execute when current time is outside operating hours
    else
    {
        // Turn OFF both LEDs
        IOCLR0 = (1 << LED1) | (1 << LED2);

        // Clear LCD and display time over message
        CmdLCD(CLEAR_LCD);
        StrLCD("TIME OVER");

        // Display access declined message on second LCD line
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("ACCESS DECLINED");
    }
}

// Function to display configured start and stop times on LCD
void DisplayTimeBoundaries(void)
{
    // Move cursor to first LCD line
    CmdLCD(GOTO_LINE1_POS0);

    // Display START label
    StrLCD("START:");

    // Display starting hour in two-digit format
    charLCD((hr_start / 10) + '0');
    charLCD((hr_start % 10) + '0');

    // Display separator
    charLCD(':');

    // Display starting minutes in two-digit format
    charLCD((min_start / 10) + '0');
    charLCD((min_start % 10) + '0');

    // Move cursor to second LCD line
    CmdLCD(GOTO_LINE2_POS0);

    // Display STOP label
    StrLCD("STOP :");

    // Display stopping hour in two-digit format
    charLCD((hr_stop / 10) + '0');
    charLCD((hr_stop % 10) + '0');

    // Display separator
    charLCD(':');

    // Display stopping minutes in two-digit format
    charLCD((min_stop / 10) + '0');
    charLCD((min_stop % 10) + '0');
}