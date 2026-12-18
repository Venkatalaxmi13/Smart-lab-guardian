//edit_rtc1.c
#include <LPC21xx.h>
#include "kpm.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "delay.h"
#include "lcd_defines.h"
#include "types.h"
#include "rtc.h"

// Function declarations
void RTC_Menu(void);
void Edit_RTC(void);
void Time_Boundary(void);
void SetTime(u8 option);
u32 AskNum(s8 *str);
void Edit_Time(u8 option);
void Edit_Date(u8 option);

// External variables declared in time_check.c
extern u32 hr_start;
extern u32 min_start;
extern u32 hr_stop;
extern u32 min_stop;

// Function to display the main RTC menu
void RTC_Menu(void)
{
    u8 n;

    while(1)
    {
        // Clear LCD and display menu options
        CmdLCD(CLEAR_LCD);
        StrLCD("1.Time_Boundary");
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("2.Edit_RTC 3.Exit");

        // Read the keypad input
        n = KeyScan();
        delay_ms(200);

        // Perform operation based on selected option
        switch(n)
        {
            // Select time boundary menu
            case '1': Time_Boundary();
                      break;

            // Select RTC editing menu
            case '2': Edit_RTC();
                      break;
					  
					  
            // Exit RTC menu
            case '3': return;
        }
    }
}

// Function to display start and stop time boundary menu
void Time_Boundary(void)
{
    u8 n;

    while(1)
    {
        // Display time boundary options
        CmdLCD(CLEAR_LCD);
        StrLCD("1.start");
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("2.stop 3.exit");

        // Read keypad input
        n = KeyScan();
        delay_ms(200);

        // Select start time, stop time or exit
        switch(n)
        {
            // Set starting time
            case '1': SetTime(1);
			 break;

            // Set stopping time
            case '2': SetTime(2);
                      break;

            // Return to previous menu
            case '3': return;
        }
    }
}

// Function to set start or stop time
void SetTime(u8 option)
{
    u8 n, hour, min;

    while(1)
    {
        // Clear LCD
        CmdLCD(CLEAR_LCD);

        // Display selected time boundary
        if(option == 1)
            StrLCD("START TIME");
        else
            StrLCD("STOP TIME");
			
        // Display time editing options
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("1.hr 2.min 3.ex");

        // Read keypad input
        n = KeyScan();
        delay_ms(200);

        // Perform operation based on selected option
        switch(n)
        {
            // Set hour
            case '1':
                hour = AskNum("Enter hour:");

                // Check whether entered hour is valid
                if(hour < 24)
                {
                    // Update starting hour
                    if(option == 1)
                        hr_start = hour;
						
                    // Update starting hour
                    if(option == 1)
                        hr_start = hour;

                    // Update stopping hour
                    else
                        hr_stop = hour;

                    // Display update confirmation
                    CmdLCD(CLEAR_LCD);
                    StrLCD("Hour Updated");
                }
                else
                {
                    // Display invalid hour message
                    CmdLCD(CLEAR_LCD);
                    StrLCD("Invalid Hour");
                }
                break;

           case '2':
                 min = AskNum("Enter min:");


                // Check whether entered minutes are valid
                if(min < 60)
                {
                    // Update starting minutes
                    if(option == 1)
                        min_start = min;

                    // Update stopping minutes
                    else
                        min_stop = min;

                    // Display update confirmation
                    CmdLCD(CLEAR_LCD);
                    StrLCD("Min Updated");
                }
                else
                {
                    // Display invalid minute message
                    CmdLCD(CLEAR_LCD);
                    StrLCD("Invalid Min");
                }
                break;

            // Exit time setting menu
            case '3':
                return;
        }
		
        // Delay before displaying the menu again
        delay_s(1);
    }
}

// Function to display RTC editing menu
void Edit_RTC(void)
{
    u8 n;

    while(1)
    {
        // Clear LCD and display RTC editing options
        CmdLCD(CLEAR_LCD);
        StrLCD("1.h 2.m 3.s 4.d");
        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("5.M 6.y 7.D 8.e");

        // Read keypad input
        n = KeyScan();
        delay_ms(200);

        // Select the RTC parameter to edit
        switch(n)
        {
            // Edit hour
            case '1': Edit_Time(1);
                      break;

            // Edit minute
            case '2': Edit_Time(2);
                      break;

            // Edit second
            case '3': Edit_Time(3);
                      break;
					  
            // Edit date
            case '4': Edit_Date(4);
                      break;

            // Edit month
            case '5': Edit_Date(5);
                      break;

            // Edit year
            case '6': Edit_Date(6);
                      break;

            // Edit day of week
            case '7': Edit_Date(7);
                      break;

            // Exit RTC editing menu
            case '8': return;
        }
    }
}

// Function to edit RTC hour, minute or second
void Edit_Time(u8 option)
{
    u8 hour,min,sec;

    // Edit hour
    if(option == 1)
    {
        // Read hour from keypad
        hour= AskNum("Enter hour:");

        // Validate hour value
        if(hour < 24)
        {
            // Update RTC hour register
            HOUR = hour;
            CmdLCD(CLEAR_LCD);
            StrLCD("HOUR UPDATED");
        }
        else
        {
            // Display invalid hour message
            CmdLCD(CLEAR_LCD);
            StrLCD("Invalid Hour");
        }
    }

            // Update RTC minute register
            MIN = min;
            CmdLCD(CLEAR_LCD);
            StrLCD("MIN UPDATED");
        }
        else
        {
            // Display invalid minute message
            CmdLCD(CLEAR_LCD);
            StrLCD("Invalid Min");
        }
    }

    // Edit second
    else if(option == 3)
    {
        // Read second from keypad
        sec = AskNum("Enter sec:");

        // Validate second value
        if(sec < 60)
        {
            // Update RTC second register
            SEC = sec;
            CmdLCD(CLEAR_LCD);
            StrLCD("SEC UPDATED");
        }
        else
        {
            // Display invalid second message
            CmdLCD(CLEAR_LCD);
            StrLCD("Invalid Sec");
        }
    }
	// Delay to display update message
    delay_s(1);
}

// Function to edit RTC date, month, year or day
void Edit_Date(u8 option)
{
    u32 date,month,year,day;

    // Edit date of month
    if(option == 4)
    {
        // Read date from keypad
        date = AskNum("Enter date:");

        // Validate date
        if(date >= 1 && date<= 31)
        {
            // Update RTC date register
            DOM = date;
            CmdLCD(CLEAR_LCD);
            StrLCD("DATE UPDATED");
        }
        else
        {
            // Display invalid date message
            CmdLCD(CLEAR_LCD);
            StrLCD("Invalid Date");
        }
    }

    // Edit month
    else if(option == 5)
    {
	
        // Read month from keypad
        month = AskNum("Enter month:");

        // Validate month
        if(month >= 1 && month <= 12)
        {
            // Update RTC month register
            MONTH = month;
            CmdLCD(CLEAR_LCD);
            StrLCD("MONTH UPDATED");
        }
        else
        {
            // Display invalid month message
            CmdLCD(CLEAR_LCD);
            StrLCD("Invalid Month");
        }
    }

    // Edit year
    else if(option == 6)
    {
	
        // Read year from keypad
        year = AskNum("Enter year:");

        // Validate year
        if(year >= 2000 && year <= 2099)
        {
            // Update RTC year register
            YEAR = year;
            CmdLCD(CLEAR_LCD);
            StrLCD("YEAR UPDATED");
        }
        else
        {
            // Display invalid year message
            CmdLCD(CLEAR_LCD);
            StrLCD("Invalid Year");
        }
    }

    // Edit day of the week
    else if(option == 7)
    {
	 // Read day from keypad
        day = AskNum("Enter day:");

        // Validate day value (0 to 6)
        if(day <= 6)
        {
            // Update RTC day register
            DOW = day;
            CmdLCD(CLEAR_LCD);
            StrLCD("DAY UPDATED");
        }
        else
        {
            // Display invalid day message
            CmdLCD(CLEAR_LCD);
            StrLCD("Invalid Day");
        }
    }

    // Delay to display update message
    delay_s(1);
}

// Function to read a number from keypad after displaying a message
u32 AskNum(s8 *str)
{
    // Clear LCD and display the input message
    CmdLCD(CLEAR_LCD);
    StrLCD(str);

    // Read and return number entered through keypad
    return ReadNum();
}
