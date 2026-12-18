// mainprog.c

#include <LPC21xx.h>
#include "lcd_defines.h"
#include "lcd.h"
#include "delay.h"
#include "kpm.h"
#include "types.h"
#include "kpm_defines.h"
#include "EXINT.h"
#include "rtc.h"
#include "IR_Receiver.h"
#include "lab_defines.h"
#include "time_check.h"
#include "emergency.h"

// Function prototype for external interrupt initialization
void InitEINT(void);

// Enumeration for the days of the week
enum days {SUN, MON, TUE, WED, THU, FRI, SAT};

int main(void)
{
    // Variables used to store the keypad and IR remote inputs
    u8 lastkey;
    u8 ir_received;

    // Variable to store the entered password
    u32 pwd;

    // Variables to store IR remote address, command and toggle values
    u32 address = 0, command = 0, toggle = 0;

    // Variables to store RTC time
    s32 hour, min, sec;

    // Variables to store RTC date
    s32 date, day, month, year;

    // Variables to maintain the ON/OFF status of both devices
    u8 led1_status = 0;
    u8 led2_status = 0;

    // Initialize RTC, LCD, LEDs, keypad and external interrupts
    RTC_Init();
    InitLCD();
    InitLED();
    InitKPM();
    InitEINT();

    /* Optional code to set the RTC time, date and day
       SetRTCTimeInfo(15,10,0);
       SetRTCDateInfo(2,12,2026);
       SetRTCDay(WED);
    */

    // Display the welcome message on the LCD
    StrLCD("WELCOME SMART");
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("LAB GUARDIAN");

    // Wait for 2 seconds
    delay_s(2);

    // Clear LCD and read the current RTC time
    CmdLCD(CLEAR_LCD);
    GetRTCTimeInfo(&hour, &min, &sec);

    // Display the current time
    DisplayRTCTime(hour, min, sec);

    // Read and display the current RTC date
    GetRTCDateInfo(&date, &month, &year);
    DisplayRTCDate(date, month, year);

    // Read and display the current day
    GetRTCDay(&day);
    DisplayRTCDay(day);

    // Wait for 1 second
    delay_s(1);

password:

    // Initialize password variable before taking keypad input
    pwd = 0;

    // Clear LCD and ask the user to enter the password
    CmdLCD(CLEAR_LCD);
    StrLCD("PASSWORD:");

    // Read the password entered through the keypad
    ReadNum2(&pwd, &lastkey);

    // Clear LCD after receiving the password
    CmdLCD(CLEAR_LCD);

    // Check whether the entered password matches 9999
    if(pwd == 9999)
    {
        // Display password success message
        StrLCD("PASSWORD MATCH");
        delay_s(1);

        // Read current RTC time and check the operating time boundary
        GetRTCTimeInfo(&hour, &min, &sec);
        Check_Time_Boundary(hour, min);

        // Check whether the current time is within operating hours
        // 1 means devices are allowed to be ON
        led1_status = IsWithinTime(hour, min);
        led2_status = led1_status;

        delay_s(1);
    }
    else
    {
        // Display password failure message
        StrLCD("PASSWORD FAIL");
        delay_s(2);

        // Ask for the password again
        goto password;
    }

    // Main program loop
    while(1)
    {
        // Read the current RTC time continuously
        GetRTCTimeInfo(&hour, &min, &sec);

        // Check whether the operating time has ended
        if(!IsWithinTime(hour, min))
        {
            // Switch OFF both devices
            IOCLR0 = (1 << LED1) | (1 << LED2);

            // Update the software status of both devices
            led1_status = 0;
            led2_status = 0;

            // Display operating-hours completion message
            CmdLCD(CLEAR_LCD);
            StrLCD("THESE ARE NOT");
            CmdLCD(GOTO_LINE2_POS0);
            StrLCD("OPERATING HOURS");

            delay_s(2);

            // Ask the user to enter the password again
            goto password;
        }

        // Clear LCD before displaying the device status
        CmdLCD(CLEAR_LCD);

        // Display Device 1 status
        if(led1_status == 1)
        {
            CmdLCD(GOTO_LINE1_POS0);
            StrLCD("D1:ON ");
        }
        else
        {
            CmdLCD(GOTO_LINE1_POS0);
            StrLCD("D1:OFF");
        }

        // Display Device 2 status
        if(led2_status == 1)
        {
            CmdLCD(GOTO_LINE1_POS0 + 8);
            StrLCD("D2:ON ");
        }
        else
        {
            CmdLCD(GOTO_LINE1_POS0 + 8);
            StrLCD("D2:OFF");
        }

        // Initialize IR received flag
        ir_received = 0;

        // Wait until a valid IR remote command is received
        while((ir_received = readTSOP(&address, &command, &toggle)) == 0)
        {
            // Check whether the emergency interrupt has occurred
            if(emergency == 1)
            {
                // Clear emergency flag
                emergency = 0;

                // Turn OFF devices, activate buzzer and display emergency alert
                emergencyAlert();

                // Keep emergency alert displayed for 3 seconds
                delay_s(3);

                // Turn OFF the buzzer
                IOCLR0 = (1 << BUZZER);

                // Update both device statuses as OFF
                led1_status = 0;
                led2_status = 0;

                // Exit the waiting loop and return to the main display
                break;
            }

            // Check whether the RTC button interrupt has occurred
            if(rtc_button == 1)
            {
                // Clear RTC button flag
                rtc_button = 0;

                // Open the RTC menu
                RTC_Menu();

                // Read current time after returning from RTC menu
                GetRTCTimeInfo(&hour, &min, &sec);

                // Update operating time boundary information
                Check_Time_Boundary(hour, min);

                // Update device statuses according to the operating time
                led1_status = IsWithinTime(hour, min);
                led2_status = led1_status;

                delay_s(1);

                // Exit the waiting loop and redraw the main screen
                break;
            }

            // Continuously read RTC time while waiting for IR input
            GetRTCTimeInfo(&hour, &min, &sec);

            // Check whether the operating time has ended
            if(!IsWithinTime(hour, min))
            {
                // Exit the waiting loop when stop time is reached
                break;
            }
        }

        // Process the received IR remote command
        if(ir_received == 1)
        {
            // Check whether remote button 1 is pressed
            if(KEY_1_PRESSED)
            {
                // Toggle Device 1
                if(led1_status == 0)
                    IOSET0 = (1 << LED1);  // Turn ON Device 1
                else
                    IOCLR0 = (1 << LED1);  // Turn OFF Device 1

                // Change Device 1 software status
                led1_status = led1_status ^ 1;
            }

            // Check whether remote button 2 is pressed
            else if(KEY_2_PRESSED)
            {
                // Toggle Device 2
                if(led2_status == 0)
                    IOSET0 = (1 << LED2);  // Turn ON Device 2
                else
                    IOCLR0 = (1 << LED2);  // Turn OFF Device 2

                // Change Device 2 software status
                led2_status = led2_status ^ 1;
            }

            // Check whether the time display button is pressed
            else if(TIME_KEY_PRESSED)
            {
                // Clear LCD
                CmdLCD(CLEAR_LCD);

                // Read and display current RTC time
                GetRTCTimeInfo(&hour, &min, &sec);
                DisplayRTCTime(hour, min, sec);

                // Read and display current RTC date
                GetRTCDateInfo(&date, &month, &year);
                DisplayRTCDate(date, month, year);

                // Display time and date for 3 seconds
                delay_s(3);
            }

            // Check whether the time-boundary display button is pressed
            else if(TIME_BOUNDARY_KEY_PRESSED)
            {
                // Clear LCD
                CmdLCD(CLEAR_LCD);

                // Display the configured operating time boundaries
                DisplayTimeBoundaries();

                // Keep the boundary information displayed for 3 seconds
                delay_s(3);
            }
        }
    }
}
