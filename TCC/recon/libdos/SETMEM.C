/* setmem.c - fill memory (TCC.EXE private library, 33B9:000E). Pascal; inline asm through TASM. */
#pragma inline

void *setmem(void *dest, unsigned length, char value)
{
    asm les di, dest
    asm mov cx, length
    asm mov al, value
    asm mov ah, al
    asm cld
    asm test di, 1
    asm jz even
    asm jcxz done
    asm stosb
    asm dec cx
even:
    asm shr cx, 1
    asm rep stosw
    asm jnc done
    asm stosb
done:
    return dest;
}
