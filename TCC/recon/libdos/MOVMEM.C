/* movmem.c - movmem (TCC.EXE private library, segment 338a) */
#pragma inline

void movmem(void *src, void *dest, unsigned length)
{
	asm push ds
	asm mov dx, word ptr src+2
	asm mov ax, word ptr src
	asm cmp dx, word ptr dest+2
	asm ja up
	asm jc down
	asm cmp ax, word ptr dest
	asm jnc up
down:
	asm std
	asm mov ax, 1
	asm jmp short go
up:
	asm cld
	asm xor ax, ax
go:
	asm lds si, src
	asm les di, dest
	asm mov cx, length
	asm or ax, ax
	asm jz aligned
	asm add si, cx
	asm dec si
	asm add di, cx
	asm dec di
aligned:
	asm test di, 1
	asm jz words
	asm jcxz done
	asm movsb
	asm dec cx
words:
	asm sub si, ax
	asm sub di, ax
	asm shr cx, 1
	asm rep movsw
	asm jnc done
	asm add si, ax
	asm add di, ax
	asm movsb
done:
	asm cld
	asm pop ds
}
