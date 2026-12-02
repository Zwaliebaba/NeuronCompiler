/* bdos.c - bdos (TCC.EXE private library, segment 332b) */
#pragma inline

int bdos(int dosfn, unsigned dosdx, unsigned dosal)
{
	_AH = dosfn;
	asm int 21h
	return _AX;
}
