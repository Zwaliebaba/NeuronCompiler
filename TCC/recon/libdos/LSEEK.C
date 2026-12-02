/* lseek.c - lseek (TCC.EXE private library, segment 3387) */
#pragma inline

extern int cdecl errno;

long lseek(int handle, long offset, int fromwhere)
{
	asm mov al, byte ptr fromwhere
	asm mov cx, word ptr offset+2
	asm mov dx, word ptr offset
	asm mov bx, handle
	asm mov ah, 42h
	asm int 21h
	asm jnc ok
	errno = _AX;
	return -1L;
ok:
	;
}
