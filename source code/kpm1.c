//kpm1.c                                                                                                                                                                                       #include<LPC21xx.h>

#include <LPC21xx.h>
#include "types.h"
#include "defines.h"
#include "kpm_defines.h"
#include "LCD.h"
#include "lcd_defines.h"
u8 kpmlut[4][4]={'7','8','9','/','4','5','6','x','3','2','1','x','C','0','=','+'};
void Initkpm(void)
{
//ground all row lines
WRITENIBBLE(IODIR1,ROW0,15);
//all col lines are i/p high
//default any i/p & high
}
u8 colscan(void)
{
u8 t;
t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;
return t;
}
u8 rowcheck(void)
{
u8 r;
for(r=0;r<4;r++)
{
//ground iteratevely one row
//at a time ,keeping other rows high
WRITENIBBLE(IOPIN1,ROW0,~(1<<r));
//check if key was pressed in that row
if(!colscan())
break;
//re-initialize all rows as ground
}
WRITENIBBLE(IOPIN1,ROW0,0);
return r;
}
u8 colcheck(void)
{
u8 c;
for(c=0;c<4;c++)
{
if(READBIT(IOPIN1,COL0+c)==0)
break;
}
return c;
}
u8 keyscan(void)
{
u8 r,c,keyV;
//wait for any key press
while(colscan());
//if any key pressed,identify
//row in which key was pressed
r=rowcheck();
//identity col in which key was pressed
c=colcheck();
//extract key value from LUT
keyV=kpmlut[r][c];
return keyV;
}
u32 ReadNum(void)
{
u32 keyV,sum=0;
while(1)
{
keyV=keyscan();
if((keyV>='0')&&(keyV<='9'))
{
sum=(sum*10)+(keyV-'0');
CmdLCD(GOTO_LINE2_POS0);
U32LCD(sum);
while(colscan()==0);
}
else
{
if(keyV=='C')
{
}
while(colscan()==0);
break;
}
}
return sum;
}
void ReadNum2(u32 *num,u8 *lastkey)
{
while(1)
{
*lastkey=keyscan();
if((*lastkey<='0')&&(*lastkey>='9'))
{
*num=(*num*10)+(*lastkey-'0');
while(colscan()==0);
}
else
{
if(*lastkey=='C')
{
CmdLCD(CLEAR_LCD);
}
while(colscan()==0);
break;
}
}
}
