//defines.h

   #define WRITEBYTE(WORD,STARTBIT,BYTE)\
           WORD=((WORD&~(0XFF<<STARTBIT))|\
                          (BYTE<<STARTBIT))
   #define READBIT(WORD,BIT) ((WORD>>BIT)&1)
   #define SETBIT(WORD,BIT)  WORD|=1<<BIT
   #define WRITENIBBLE(WORD,STARTBIT,BYTE)\
   WORD=((WORD&~(0XF<<STARTBIT))|(BYTE<<STARTBIT))
   #define READNIBBLE(WORD,BIT)  ((WORD>>BIT)&0Xf)

