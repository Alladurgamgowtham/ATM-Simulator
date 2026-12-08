//defines .h
// Define SETBIT(WORD,BITPOS) for reuse in the program.
#define SETBIT(WORD,BITPOS) WORD |=1<<BITPOS

// Define CLRBIT(WORD,BITPOS) for reuse in the program.
#define CLRBIT(WORD,BITPOS) WORD &=~(1<<BITPOS)

// Define CPLBIT(WORD,BITPOS) for reuse in the program.
#define CPLBIT(WORD,BITPOS) WORD^= 1<<BITPOS

// Define WRITEBIT(WORD,BITPOS,BIT) for reuse in the program.
#define WRITEBIT(WORD,BITPOS,BIT) WORD=((WORD & ~(1<<BITPOS)) | (BIT<<BITPOS))

// Define READBIT(WORD,BITPOS) for reuse in the program.
#define READBIT(WORD,BITPOS) ((WORD>>BITPOS)&1)

// Define READWRITEBIT(WORD,DBIT,SBIT) for reuse in the program.
#define READWRITEBIT(WORD,DBIT,SBIT) WORD=((WORD & ~(1<<DBIT))|(((WORD>>SBIT)&1)<<DBIT))

// Define READWRITEBIT2(DWORD,DBIT,SWORD,SBIT) for reuse in the program.
#define READWRITEBIT2(DWORD,DBIT,SWORD,SBIT) DWORD=((DWORD & ~(1<<DBIT))|(((SWORD>>SBIT)&1)<<DBIT))

// Define WRITENIBBLE(WORD,STARTBIT,VAL) for reuse in the program.
#define WRITENIBBLE(WORD,STARTBIT,VAL) WORD=((WORD&~(15<<STARTBIT))|(VAL<<STARTBIT))

// Define READNIBBLE(WORD,STARTBIT) for reuse in the program.
#define READNIBBLE(WORD,STARTBIT) ((WORD>>STARTBIT)&15)

// Define WRITEBYTE(WORD,STARTBIT,VAL) for reuse in the program.
#define WRITEBYTE(WORD,STARTBIT,VAL) WORD=((WORD & ~((u32)255<<STARTBIT))|((u32)VAL<<STARTBIT))

// Define READBYTE(WORD,STARTBIT) for reuse in the program.
#define READBYTE(WORD,STARTBIT) ((WORD>>START)&255)

