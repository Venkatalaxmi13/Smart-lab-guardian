
// EXINT.c

// Header file for LPC21xx microcontroller registers
#include <LPC21xx.h>

// Header file containing user-defined data types
#include "types.h"

// Header file for external interrupt declarations
#include "EXINT.h"

// Access the emergency flag declared in another source file
extern volatile u8 emergency;

// Access the RTC button flag declared in another source file
extern volatile u8 rtc_button;

// External Interrupt 0 Service Routine
// __irq indicates that this function is an interrupt service routine
void eint0_isr(void) __irq
{
    // Set emergency flag when external interrupt 0 occurs
    // The main program checks this flag and executes emergencyAlert()
    emergency = 1;

    // Clear External Interrupt 0 flag
    // Writing 1 to bit 0 of EXTINT clears the interrupt
    EXTINT = 1 << 0;

    // Inform the VIC (Vectored Interrupt Controller)
    // that the interrupt service routine has completed
    VICVectAddr = 0;
}

// External Interrupt 1 Service Routine
// __irq indicates that this function is an interrupt service routine
void eint1_isr(void) __irq
{
    // Set RTC button flag when external interrupt 1 occurs
    // The main program checks this flag and opens the RTC menu
    rtc_button = 1;

    // Clear External Interrupt 1 flag
    // Writing 1 to bit 1 of EXTINT clears the interrupt
    EXTINT = 1 << 1;

    // Inform the VIC that the interrupt service routine has completed
    VICVectAddr = 0;
}
