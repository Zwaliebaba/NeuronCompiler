/* read.c - _read (TCC.EXE private library, segment 33a2) */
#pragma inline

extern int cdecl errno;

int _read(int handle, void *buf, unsigned len)
{
	asm mov cx, len
	asm mov bx, handle
	asm mov ah, 3fh
	asm push ds
	asm lds dx, buf
	asm int 21h
	asm pop ds
	asm jc err
	return _AX;
err:
	errno = _AX;
	return -1;
}
