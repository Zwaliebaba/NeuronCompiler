/* strlen.c - (TCC.EXE private library, 33DE:000E). Pascal; inline asm. */
#pragma inline

unsigned strlen(char *s)
{
    asm les di, s
    asm mov al, 0
    asm mov cx, 0ffffh
    asm cld
    asm repne scasb
    asm mov ax, cx
    asm not ax
    asm dec ax
}
