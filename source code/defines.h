/*******************************************
Program: defines.h
Controller: LPC2148 (ARM7)

Purpose:
To define macros for writing and reading
bytes, bits and nibbles from registers.
********************************************/

/*================ Register Manipulation Macros ================*/

/*
Macro: WRITEBYTE

Purpose:
To write an 8-bit byte into a register
starting from the specified bit position.

Parameters:
WORD     - Register to be modified.
STARTBIT - Starting bit position.
BYTE     - 8-bit value to be written.
*/
#define WRITEBYTE(WORD,STARTBIT,BYTE) WORD=((WORD&~(0xFF<<STARTBIT))|(BYTE<<STARTBIT))

/*
Macro: READBIT

Purpose:
To read the value of a single bit from a register.

Parameters:
WORD - Register to read.
BIT  - Bit position to be read.

Return:
0 or 1.
*/
#define READBIT(WORD,BIT) ((WORD>>BIT)&1)

/*
Macro: WRITENIBBLE

Purpose:
To write a 4-bit nibble into a register
starting from the specified bit position.

Parameters:
WORD     - Register to be modified.
STARTBIT - Starting bit position.
BYTE     - 4-bit value to be written.
*/
#define WRITENIBBLE(WORD,STARTBIT,BYTE) WORD=((WORD&~(0xF<<STARTBIT))|(BYTE<<STARTBIT))

/*
Macro: READNIBBLE

Purpose:
To read a 4-bit nibble from a register.

Parameters:
WORD - Register to read.
BIT  - Starting bit position of the nibble.

Return:
4-bit value (0 to 15).
*/
#define READNIBBLE(WORD,BIT) ((WORD>>BIT)&0xF)
