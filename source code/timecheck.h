//timecheck.h                     
 #include "types.h"

extern u32 hr_start;
extern u32 min_start;
extern u32 hr_stop;
extern u32 min_stop;

u8   IsWithinTime(s32 hour, s32 min);
void Check_Time_Boundary(s32 hour, s32 min);
void DisplayTimeBoundaries(void);