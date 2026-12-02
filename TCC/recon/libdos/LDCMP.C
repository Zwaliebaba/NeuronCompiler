/* ldcmp.c -- compares two 80-bit long doubles for TCC's constant folding.
 * Reconstructed from TCC.EXE 32C1:0007-32C1:0076. */

#pragma inline

/* Returns -1, 0 or 1 as a < b, a == b, a > b (with the flags set from the result). */
int __ld_cmp(char *a, char *b)
{
    asm push ds
    asm lds si, a
    asm les di, b
    asm mov ax, word ptr [si+8]
    asm mov dx, word ptr es:[di+8]
    asm sub bx, bx
    asm shl ax, 1
    asm rcr bl, 1
    asm shl dx, 1
    asm rcr bh, 1
    asm mov cx, ax
    asm or cx, dx
    asm jcxz L0058
    asm cmp bl, bh
    asm jg L006b
    asm jl L0062
    asm cmp ax, dx
    asm jc L005e
    asm ja L0067
    asm mov ax, word ptr [si+6]
    asm cmp ax, word ptr es:[di+6]
    asm jnz L005c
    asm mov ax, word ptr [si+4]
    asm cmp ax, word ptr es:[di+4]
    asm jnz L005c
    asm mov ax, word ptr [si+2]
    asm cmp ax, word ptr es:[di+2]
    asm jnz L005c
    asm mov ax, word ptr [si]
    asm cmp ax, word ptr es:[di]
    asm jnz L005c
L0058:
    asm sub ax, ax
    asm jmp short L006e
L005c:
    asm ja L0067
L005e:
    asm or bl, bl
    asm jnz L006b
L0062:
    asm mov ax, 0ffffh
    asm jmp short L006e
L0067:
    asm or bl, bl
    asm jnz L0062
L006b:
    asm mov ax, 1
L006e:
    asm or ax, ax
    asm pop ds
}
