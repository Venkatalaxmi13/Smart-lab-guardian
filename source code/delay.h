/*******************************************
Program: delay.h
Controller: LPC2148 (ARM7)

Purpose:
To declare delay functions used to generate
delays in microseconds, milliseconds and seconds.
********************************************/

// Include header file for data types
#include "types.h"

/*================ Delay Function Declarations ================*/

// Function to generate delay in microseconds
void delay_us(u32 dlyUS);

// Function to generate delay in milliseconds
void delay_ms(u32 dlyMS);

// Function to generate delay in seconds
void delay_s(u32 dlyS);
