/* bdosptr.c - bdosptr (TCC.EXE private library, segment 332c) */
#pragma inline

extern int cdecl errno;

int bdosptr(int dosfn, void *argument, unsigned dosal)
{
	_AH = dosfn;
	asm push ds
	asm lds dx, argument
	asm clc
	asm int 21h
	asm pop ds
	asm jnc ok
	errno = _AX;
	_AX = -1;
ok:
	return _AX;
}
