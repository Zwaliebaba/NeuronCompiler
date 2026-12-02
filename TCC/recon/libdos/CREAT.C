/* creat.c - _creat (TCC.EXE private library, segment 3365) */
#pragma inline

extern int cdecl errno;

int _creat(char *path, int attrib)
{
	register int fd;

	asm mov cx, attrib
	asm push ds
	asm lds dx, path
	asm mov ah, 3ch
	asm int 21h
	asm pop ds
	asm jnc ok
	errno = _AX;
	return -1;
ok:
	return _AX;
}
