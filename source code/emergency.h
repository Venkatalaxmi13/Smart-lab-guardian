/*******************************************
Program: emergency.h
Controller: LPC2148 (ARM7)

Purpose:
To declare emergency-related status flags
and the emergency alert function.
********************************************/

// Include header file for data types
#include "types.h"

/*================ External Status Flags ================*/

// External volatile flag indicating RTC button press
extern volatile u8 rtc_button;

// External volatile flag indicating emergency activation
extern volatile u8 emergency;

/*================ Emergency Function Declaration ================*/

// Function to activate emergency alert
void emergencyAlert(void);
