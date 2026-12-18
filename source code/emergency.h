//emergency.h                                                                                                                                                                                                                       #include "types.h"

extern volatile u8 rtc_button;
extern volatile u8 emergency;

void emergencyAlert(void);
