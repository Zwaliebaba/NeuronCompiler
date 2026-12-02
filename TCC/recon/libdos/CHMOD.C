/* chmod.c - _chmod (TCC.EXE private library, segment 3360) */
#pragma inline

extern int cdecl errno;

int cdecl _chmod(char *path, int func, ...)
{
	asm mov cx, [bp+12]
	asm mov al, byte ptr func
	asm push ds
	asm lds dx, path
	asm mov ah, 43h
	asm int 21h
	asm pop ds
	asm jnc ok
	errno = _AX;
	return -1;
ok:
	if (func == 1)
		return 0;
	return _CX;
}
