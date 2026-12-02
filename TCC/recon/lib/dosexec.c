/* dosexec.c - __dos_exec (TCC.EXE private library, segment 3367): INT 21h/4Bh */
#pragma inline

#define MK_FP(seg,ofs)	((void far *)(((unsigned long)(seg) << 16) | (unsigned)(ofs)))

extern int cdecl errno;
extern unsigned cdecl _psp;

char *strcpy(char *dest, char *src);

static unsigned ss_save;
static unsigned sp_save;

int __dos_exec(char *path, char mode, void *block)
{
	asm mov ax, sp
	asm mov sp_save, ax
	asm mov ax, ss
	asm mov ss_save, ax
	strcpy(MK_FP(_psp, 0x80), path);
	asm les bx, block
	asm mov ds, _psp
	asm mov dx, 80h
	asm mov ah, 4bh
	asm mov al, mode
	asm int 21h
	asm mov dx, DGROUP
	asm mov ds, dx
	asm cli
	asm mov ss, ss_save
	asm mov sp, sp_save
	asm sti
	asm mov bp, sp
	asm jnc ok
	errno = _AX;
	return -1;
ok:
	if (mode == 0) {
		asm mov ah, 4dh
		asm int 21h
		return _AX;
	}
	else
		return 0;
}
