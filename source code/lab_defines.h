//lab_defines.h

#define LED1   5
#define LED2   6
#define BUZZER 4

// delete these 4 lines if they are already in another header file
#define KEY_1_PRESSED             (address == 0 && command == 1)
#define KEY_2_PRESSED             (address == 0 && command == 2)
#define TIME_KEY_PRESSED          (address == 0 && command == 3)
#define TIME_BOUNDARY_KEY_PRESSED (address == 0 && command == 4)

void InitLED(void);
