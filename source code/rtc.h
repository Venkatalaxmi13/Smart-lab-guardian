// rtc.h

#include "types.h"  // Includes user-defined data types

// RTC Initialization
void RTC_Init(void);  // Initializes the Real-Time Clock

// RTC Time Functions
void GetRTCTimeInfo(s32 *,s32 *,s32 *);  // Reads hour, minute and second from RTC
void DisplayRTCTime(u32,u32,u32);        // Displays hour, minute and second

// RTC Date Functions
void GetRTCDateInfo(s32 *,s32 *,s32 *);  // Reads date, month and year from RTC
void DisplayRTCDate(u32,u32,u32);        // Displays date, month and year

// RTC Time and Date Setting Functions
void SetRTCTimeInfo(u32,u32,u32);        // Sets hour, minute and second
void SetRTCDateInfo(u32,u32,u32);        // Sets date, month and year

// RTC Day Functions
void GetRTCDay(s32 *);  // Reads the current day from RTC
void DisplayRTCDay(u32); // Displays the day
void SetRTCDay(u32);     // Sets the day in RTC
