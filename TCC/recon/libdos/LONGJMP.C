/* longjmp.c - longjmp, setjmp (TCC.EXE private library, segment 3380) */
#pragma inline

typedef int jmp_buf[10];

void longjmp(jmp_buf env, int val)
{
	if (val == 0)
		val = 1;
	asm mov ax, val
	asm les si, env
	asm mov bp, es:[si+10]
	asm mov sp, es:[si]
	asm push word ptr es:[si+6]
	asm push word ptr es:[si+8]
	asm mov di, es:[si+12]
	asm mov si, es:[si+16]
	asm retf 4
}

int setjmp(jmp_buf env)
{
	asm mov ax, [bp+4]
	asm mov bx, [bp+2]
	asm push di
	asm les di, env
	asm pop word ptr es:[di+12]
	asm mov es:[di+8], bx
	asm mov es:[di+6], ax
	asm lea ax, env
	asm mov es:[di], ax
	asm mov cx, [bp]
	asm mov es:[di+10], cx
	asm mov es:[di+16], si
	return 0;
}
