/*******************************************
Program: kpm.h
Controller: LPC2148 (ARM7)

Purpose:
To declare keypad functions used for keypad
initialization, key scanning and reading
numeric values.
********************************************/

// Include header file for data types
#include "types.h"

/*================ Keypad Function Declarations ================*/

// Function to initialize the matrix keypad
void InitKPM(void);

// Function to scan the keypad columns
u8   ColScan(void);

// Function to identify the pressed keypad row
u8   RowCheck(void);

// Function to identify the pressed keypad column
u8   ColCheck(void);

// Function to scan the keypad and return the pressed key
u8   KeyScan(void);

// Function to read a multi-digit number from the keypad
u32  ReadNum(void);

// Function to read a number and return its value and digit count
void ReadNum2(u32 *,u8 *);
