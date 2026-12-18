// Initializations.c

#include<LPC21xx.h>
#include "EXINT.h"
#include "lab_defines.h"

// Pin function selection for external interrupts
#define EINT0_PIN_FUNC 0x0000000C
#define EINT1_PIN_FUNC 0x000000C0

// Initialize LEDs and Buzzer
void InitLED()
{
        // Configure LED1, LED2 and BUZZER pins as output
        IODIR0|=1<<LED1|1<<LED2|1<<BUZZER;

        // Initially turn OFF both LEDs and Buzzer
        IOCLR0|=1<<LED1|1<<LED2|1<<BUZZER;
}

// Initialize External Interrupts EINT0 and EINT1
void InitEINT()
{
        // Clear the function selection bits of EINT0 and EINT1 pins
        PINSEL0&=~(3<<(1*2));
        PINSEL0&=~(3<<(3*2));

        // Select external interrupt functions for the pins
        PINSEL0|=EINT0_PIN_FUNC;
        PINSEL0|=EINT1_PIN_FUNC;

        // Configure EINT0 and EINT1 as edge-triggered interrupts
        EXTMODE=1<<0|1<<1;

        // Configure both interrupts for falling-edge detection
        EXTPOLAR&=~(1<<0|1<<1);

        // Configure EINT0 and EINT1 as IRQ interrupts
        VICIntSelect&=~((1<<14)|(1<<15));

        // Enable and assign EINT0 interrupt to VIC slot 0
        VICVectCntl0=(1<<5)|14;

        // Assign EINT0 ISR address to VIC slot 0
        VICVectAddr0=(unsigned)eint0_isr;

        // Enable and assign EINT1 interrupt to VIC slot 1
        VICVectCntl1=(1<<5)|15;

        // Assign EINT1 ISR address to VIC slot 1
        VICVectAddr1=(unsigned)eint1_isr;

        // Enable EINT0 and EINT1 interrupts in VIC
        VICIntEnable|=(1<<14)|(1<<15);
}
