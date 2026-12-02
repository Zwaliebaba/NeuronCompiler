/* strchr.c - strchr, strrchr (TCC.EXE private library, 33C5:000C). Pascal; strchr is inline asm. */
#pragma inline
unsigned strlen(char *s);

char *strchr(char *s, int c)
{
    asm push ds
    asm lds si, s
    asm mov bl, byte ptr c
again:
    asm lodsw
    asm cmp al, bl
    asm jz found1
    asm or al, al
    asm jz notfound
    asm cmp ah, bl
    asm jz found2
    asm or ah, ah
    asm jnz again
notfound:
    asm pop ds
    return 0;
found1:
    asm dec si
found2:
    asm mov dx, ds
    asm mov ax, si
    asm dec ax
    asm pop ds
}

char *strrchr(char *s, int c)
{
    char *p;

    p = s + strlen(s) - 1;
    while (p > s) {
        if (*p == (char)c)
            return p;
        p--;
    }
    return *p == (char)c ? p : 0;
}
