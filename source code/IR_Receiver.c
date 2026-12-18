// IR_Receiver.c

/*******************************************
Program: IR Remote Receiver using RC5 Protocol
Controller: LPC2148 (ARM7)

Purpose:
Receive infrared signals through TSOP receiver,
decode RC5 protocol frames, extract address,
command and toggle information, and filter
duplicate remote-control commands.
********************************************/

// Header file for LPC214x register definitions
#include <LPC214x.h>
#include "delay.h"
#include "defines.h"

// Header file for IR receiver pin definitions and function declarations
#include "IR_Receiver.h"


/*================ DUPLICATE FILTER =================*/

// Store the information of the last accepted IR frame
unsigned int last_address = 0;          // Address of the last accepted frame
unsigned int last_command = 0;          // Command of the last accepted frame
unsigned int last_toggle  = 0;          // Toggle bit of the last accepted frame
unsigned char previous_key_valid = 0;   // Flag: 1 once a frame has been stored


/*================ EDGE / IDLE HELPERS ================*/

/*
   Wait until the line changes from the specified level.
   Returns 1 if an edge is detected within max_us.
   Returns 0 if no edge is detected within the time limit.
*/

static unsigned char WaitEdge(unsigned int lvl, unsigned int max_us)
{
    unsigned int t = 0;                 // Elapsed time in microseconds, starts at 0

    // Continue checking until the maximum waiting time is reached
    while(t < max_us)
    {
        // Check whether the TSOP output has changed from the given level
        if(RC5_PIN != lvl)
            return 1;                   // Edge detected successfully

        // Wait for one polling interval
        delay_us(STEP_US);

        // Update elapsed waiting time
        t += STEP_US;
    }

    return 0;                           // No edge detected within the time limit
}


/*
   Wait until the TSOP output remains HIGH for 4 ms.
   HIGH idle condition indicates that the IR frame has ended.
*/

static void WaitIdle(void)
{
    unsigned int t = 0;                 // Time for which the line remains HIGH
    unsigned int timeout = 0;           // Total waiting time

    // Continue checking until the idle duration or maximum timeout is reached
    while(t < 4000 && timeout < 20000)
    {
        // Check whether the TSOP output is LOW
        if(RC5_PIN == 0)
            t = 0;                      // Reset idle timer if IR activity is present
        else
            t += STEP_US;               // Increase idle time while line remains HIGH

        // Wait for one polling interval
        delay_us(STEP_US);

        // Update total waiting time
        timeout += STEP_US;
    }
}


/*================ RC5 RECEIVE =================*/

/*
   This function is called immediately after detecting
   the first falling edge at the middle of the start bit S1.

   It receives the remaining RC5 bits and extracts:
   - Address
   - Command
   - Toggle bit
*/

unsigned char RC5_Receive(unsigned int *address,
                          unsigned int *command,
                          unsigned int *toggle)
{
    // Initialize received data with the first start bit S1 = 1
    unsigned int data = 1;

    // i is the bit counter and lvl stores the current pin level
    unsigned int i, lvl;

    // Wait until the sampling position inside the next RC5 bit
    delay_us(RC5_T - RC5_Q);

    // Receive the remaining 13 bits of the RC5 frame
    // These include S2, toggle, 5 address bits and 6 command bits
    for(i = 0; i < 13; i++)
    {
        // Read the current TSOP output level
        lvl = RC5_PIN;

        // Wait for the next signal transition within one bit duration
        if(!WaitEdge(lvl, RC5_T))
            return 0;                   // Reject frame if no transition is detected

        // Wait to reach a stable sampling position after the transition
        delay_us(RC5_Q);

        // TSOP output is inverted:
        // LOW represents logic 1
        if(RC5_PIN == 0)
            data = (data << 1) | 1;      // Shift left and append bit 1
        else
            data = (data << 1);         // Shift left and append bit 0

        // Wait half a bit to reach the next sampling position
        delay_us(RC5_H);
    }

    // Validate the second start bit before accepting the frame
    if(((data >> 12) & 1) != 1)
        return 0;                       // Reject frame if S2 is not 1

    // Extract the toggle bit from bit position 11
    *toggle  = (data >> 11) & 1;

    // Extract the 5-bit address from bit positions 10 to 6
    *address = (data >> 6)  & 0x1F;

    // Extract the 6-bit command from bit positions 5 to 0
    *command = data & 0x3F;

    return 1;                           // Valid RC5 frame received
}


/*================ TSOP RECEIVER AND DUPLICATE FILTER =================*/

/*
   This function checks the TSOP receiver for an IR signal,
   decodes the received RC5 frame and filters duplicate commands.

   Returns:
   1 - New valid IR command received
   0 - No new valid command received
*/

int readTSOP(unsigned int *address, unsigned int *command, unsigned int *toggle)
{
    // Configure P0.20 as GPIO instead of its alternate peripheral function
    PINSEL1 &= ~(3 << 8);

    // Configure the TSOP receiver pin as input
    IO0DIR &= ~(1 << TSOP_PIN);

    // Check whether an IR signal has started
    if(RC5_PIN == 1)
        return 0;                       // Idle HIGH: no IR signal detected

    // Decode one received RC5 frame
    if(RC5_Receive(address, command, toggle))
    {
        // Accept the frame only if it is not an exact duplicate
        // of the previously accepted address, command and toggle combination
        if(!(previous_key_valid &&
             *address == last_address &&
             *command == last_command &&
             *toggle == last_toggle))
        {
            // Store the newly accepted frame information
            // for comparison with the next received frame
            last_address = *address;
            last_command = *command;
            last_toggle = *toggle;

            // Mark that a valid frame has been stored
            previous_key_valid = 1;

            // Wait until the current IR frame has ended
            WaitIdle();

            return 1;                   // New valid command received
        }
    }

    // Wait for the IR signal to become idle before the next reception attempt
    // This prevents the same frame from being decoded repeatedly
    WaitIdle();

    return 0;                           // No new valid command was accepted
}
