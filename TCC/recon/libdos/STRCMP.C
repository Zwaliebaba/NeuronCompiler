/* strcmp.c - (TCC.EXE private library, 33CE:0003). Pascal; inline asm. */
#pragma inline

int strcmp(char *s1, char *s2)
{
    asm cld
    asm push ds
    asm les di, s2
    asm lds si, s1
again:
    asm lodsb
    asm scasb
    asm jnz differ
    asm or al, al
    asm jnz again
differ:
    asm sub al, es:[di-1]
    asm cbw
    asm pop ds
}
