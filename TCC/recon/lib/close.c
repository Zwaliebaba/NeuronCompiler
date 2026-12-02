/* close.c - _close (TCC.EXE private library, segment 3363) */
#pragma inline

extern int cdecl errno;

int _close(register int handle)
{
	asm mov bx, handle
	asm mov ah, 3eh
	asm int 21h
	asm jnc ok
	errno = _AX;
	return -1;
ok:
	return 0;
}
