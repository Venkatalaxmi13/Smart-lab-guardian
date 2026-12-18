// lab_defines.h

// LED pin numbers
#define LED1   5    // LED1 is connected to P0.5
#define LED2   6    // LED2 is connected to P0.6

// Buzzer pin number
#define BUZZER 4    // Buzzer is connected to P0.4

// IR remote key conditions
// Checks whether the received IR address and command match the specified key

#define KEY_1_PRESSED             (address == 0 && command == 1) // Checks if Key 1 is pressed
#define KEY_2_PRESSED             (address == 0 && command == 2) // Checks if Key 2 is pressed
#define TIME_KEY_PRESSED          (address == 0 && command == 3) // Checks if Time Key is pressed
#define TIME_BOUNDARY_KEY_PRESSED (address == 0 && command == 4) // Checks if Time Boundary Key is pressed

// Delete these four macros if they are already defined in another header file
// This prevents multiple macro definitions.

// Function declaration
void InitLED(void);  // Initializes LED pins as output
