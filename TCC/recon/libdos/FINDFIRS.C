/* findfirs.c - findfirst, findnext (TCC.EXE private library, segment 336d) */
#pragma inline

extern int cdecl errno;

struct ffblk {
	char ff_reserved[21];
	char ff_attrib;
	unsigned ff_ftime;
	unsigned ff_fdate;
	long ff_fsize;
	char ff_name[13];
};
int bdosptr(int dosfn, void *argument, unsigned dosal);

int findfirst(char *path, struct ffblk *ffblk, int attrib)
{
	bdosptr(0x1a, ffblk, 0);
	asm push ds
	asm lds dx, path
	asm mov cx, attrib
	asm mov ah, 4eh
	asm int 21h
	asm pop ds
	asm jnc ok
	errno = _AX;
	return -1;
ok:
	return 0;
}

int findnext(struct ffblk *ffblk)
{
	bdosptr(0x1a, ffblk, 0);
	asm mov ah, 4fh
	asm int 21h
	asm jnc ok
	errno = _AX;
	return -1;
ok:
	return 0;
}
