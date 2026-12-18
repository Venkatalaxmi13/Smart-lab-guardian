
//rtc.c

// Header files
#include <lpc214x.h>
#include "lcd.h"
#include "lcd_defines.h"
#include "rtc.h"

/*
// System clock and peripheral clock Macros
#define FOSC 12000000
#define CCLK (FOSC*5)
#define PCLK (CCLK/4)

// RTC Prescaler Calculation Macros
// RTC requires 32.768 kHz clock for 1-second increment.
// PREINT and PREFRAC registers divide PCLK to generate 

// Calculate integer and fractional prescaler values
#define PREINT_VAL  ((int) ((PCLK / 32768) - 1))
#define PREFRAC_VAL (PCLK -((PREINT_VAL + 1) * 32768))

// RTC Control Register (CCR) Bit Definitions
// Bit 0: Enable RTC
#define RTC_ENABLE (1<<0)

// Bit 1: Reset RTC
#define RTC_RESET (1<<1)

// Bit 4: Select external clock source (LPC2148)
#define RTC_CLKSRC  (1<<4)
*/

// Function declarations
void RTC_Init(void);
void GetRTCTimeInfo(s32 *,s32 *,s32 *);
void DisplayRTCTime(u32,u32,u32);
void GetRTCDateInfo(s32 *,s32 *,s32 *);
void DisplayRTCDate(u32,u32,u32);

void SetRTCTimeInfo(u32,u32,u32);
void SetRTCDateInfo(u32,u32,u32);

void GetRTCDay(s32 *);
void DisplayRTCDay(u32);
void SetRTCDay(u32);

// Global variables to store RTC values
s32 hour,min,sec,date,month,year,day;

// Array containing names of weekdays
s8 week[][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};

// Enumeration for weekdays (0 to 6)
enum days{SUN,MON,TUE,WED,THU,FRI,SAT}; 

// Initialize the RTC
void RTC_Init(void)
{
    // Reset RTC counters
    CCR=1<<1;

    // Enable RTC and select external clock
    CCR=1<<0|1<<4;
}

// Read current time from RTC registers
void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
    // Store RTC time values using pointers
    *hour = HOUR;
    *minute = MIN;
    *second = SEC;
}

// Display time on LCD in HH:MM:SS format
void DisplayRTCTime(u32 hour, u32 minute, u32 second)
{
    // Move cursor to first line
    CmdLcd(GOTO_LINE1_POS0);

    // Display hours
    CharLcd((hour/10)+48);
    CharLcd((hour%10)+48);

    // Display separator
    CharLcd(':');

    // Display minutes
    CharLcd((minute/10)+0x30);
    CharLcd((minute%10)+0x30);

    // Display separator
    CharLcd(':');

    // Display seconds
    CharLcd((second/10)+'0');
    CharLcd((second%10)+'0');
}

// Read current date, month and year
void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
    // Store date information using pointers
    *date = DOM;
    *month = MONTH;
    *year = YEAR;
}

// Display date on LCD in DD/MM/YYYY format
void DisplayRTCDate(u32 date, u32 month, u32 year)
{
    // Move cursor to second line
    CmdLcd(GOTO_LINE2_POS0);

    // Display date
    CharLcd((date/10)+48);
    CharLcd((date%10)+48);

    // Display separator
    CharLcd('/');

    // Display month
    CharLcd((month/10)+0x30);
    CharLcd((month%10)+0x30);

    // Display separator
    CharLcd('/');

    // Display year
    U32Lcd(year);
}

// Set the RTC time
void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
    // Write time values into RTC registers
    HOUR = hour;
    MIN = minute;
    SEC = second;
}

// Set the RTC date
void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
    // Write date values into RTC registers
    DOM = date;
    MONTH = month;
    YEAR = year;
}

// Read the current weekday (0 = Sunday, 6 = Saturday)
void GetRTCDay(s32 *day)
{
    // Read weekday from DOW register
    *day = DOW;
}

// Display weekday on LCD
void DisplayRTCDay(u32 day)
{
    // Move cursor to first line, position 11
    CmdLcd(GOTO_LINE1_POS0+11);

    // Display weekday name from array
    StrLcd(week[day]);
}

// Set the weekday in RTC
void SetRTCDay(u32 day)
{
    // Write weekday into DOW register
    DOW = day;
}
