/* getvect.c - getvect, setvect (TCC.EXE private library, segment 337e) */
#pragma inline

void cdecl __int__(int interruptnum);
#define geninterrupt(i) __int__(i)
#define MK_FP(seg,ofs)	((void far *)(((unsigned long)(seg) << 16) | (unsigned)(ofs)))

void interrupt (*getvect(int interruptno))()
{
	_AL = interruptno;
	_AH = 0x35;
	geninterrupt(0x21);
	_AX = _BX;
	_DX = _ES;
}

void setvect(int interruptno, void interrupt (*isr)())
{
	asm push ds
	asm lds dx, isr
	asm mov al, byte ptr interruptno
	asm mov ah, 25h
	asm int 21h
	asm pop ds
}
