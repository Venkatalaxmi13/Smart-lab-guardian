// timecheck.h

#include "types.h"  // Includes user-defined data types (u8, u32, s32)

// External Time Boundary Variables
// These variables are declared here and defined in timecheck.c

extern u32 hr_start;   // Stores the starting hour
extern u32 min_start;  // Stores the starting minute
extern u32 hr_stop;    // Stores the stopping hour
extern u32 min_stop;   // Stores the stopping minute

// Time Checking Functions

u8 IsWithinTime(s32 hour, s32 min);
// Checks whether the given hour and minute are within the allowed time range

void Check_Time_Boundary(s32 hour, s32 min);
// Checks the current time against the configured time boundaries

void DisplayTimeBoundaries(void);
// Displays the configured start and stop time on the LCD
