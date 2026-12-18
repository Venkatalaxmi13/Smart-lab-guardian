/*******************************************
Program: EXINT.h
Controller: LPC2148 (ARM7)

Purpose:
To declare external interrupt service routines
for EINT0 and EINT1 and the RTC menu function.
********************************************/

// Include header file for data types
#include "types.h"

/*================ External Interrupt Function Declarations ================*/

// Interrupt service routine for external interrupt EINT0
void eint0_isr(void) __irq;

// Interrupt service routine for external interrupt EINT1
void eint1_isr(void) __irq;

/*================ RTC Menu Function Declaration ================*/

// Function to display and handle the RTC menu
void RTC_Menu(void);
