/* open.c - _open (TCC.EXE private library, segment 3390) */
#pragma inline

extern int cdecl errno;

int _open(char *path, int access)
{
	register int fd;

	asm mov al, byte ptr access
	asm push ds
	asm lds dx, path
	asm mov ah, 3dh
	asm int 21h
	asm pop ds
	asm jnc ok
	errno = _AX;
	return -1;
ok:
	return _AX;
}
