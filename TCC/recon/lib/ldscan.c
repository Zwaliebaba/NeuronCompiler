/* ldscan.c -- converts decimal text to an 80-bit long double, for TCC's constant folding.
 * Reconstructed from TCC.EXE 3309:000A-3309:0128. */

#pragma inline

void __ld_from_int64(char *src, char *dst);
void __ld_scale_pow10(int n, char *ld);

/* Reads digits, an optional '.' and an optional exponent from text, stores the value at dest
 * and returns the number of characters read. */
int __ld_scan(char *text, char *dest)
{
    int exp10;
    int frac;
    unsigned buf[4];

    asm push ds
    asm lds si, text
    asm cld
    asm xor di, di
    asm mov dx, di
    asm mov cx, di
    asm mov bx, di
    asm mov word ptr exp10, di
    asm mov word ptr frac, di
L0025:
    asm lodsb
    asm cmp al, 30h
    asm jc L0091
    asm cmp al, 39h
    asm ja L0091
    asm sub al, 30h
    asm cbw
    asm or bx, bx
    asm jnz L0056
    asm or cx, cx
    asm jnz L005c
    asm or dx, dx
    asm jnz L005c
    asm xchg ax, di
    asm mov dx, 0ah
    asm mul dx
L0043:
    asm add di, ax
    asm adc dx, 0
    asm adc cx, 0
    asm adc bx, 0
    asm mov ax, word ptr frac
    asm add word ptr exp10, ax
    asm jmp L0025
L0056:
    asm cmp bx, 0ccch
    asm jnc L0088
L005c:
    asm push ax
    asm shl di, 1
    asm rcl dx, 1
    asm rcl cx, 1
    asm rcl bx, 1
    asm push bx
    asm push cx
    asm push dx
    asm push di
    asm shl di, 1
    asm rcl dx, 1
    asm rcl cx, 1
    asm rcl bx, 1
    asm shl di, 1
    asm rcl dx, 1
    asm rcl cx, 1
    asm rcl bx, 1
    asm pop ax
    asm add di, ax
    asm pop ax
    asm adc dx, ax
    asm pop ax
    asm adc cx, ax
    asm pop ax
    asm adc bx, ax
    asm pop ax
    asm jmp L0043
L0088:
    asm mov ax, word ptr frac
    asm inc ax
    asm add word ptr exp10, ax
    asm jmp L0025
L0091:
    asm cmp al, 2eh
    asm jnz L00a0
    asm cmp word ptr frac, 0
    asm jnz L00a0
    asm dec word ptr frac
    asm jmp L0025
L00a0:
    asm mov word ptr buf, di
    asm mov word ptr buf+2, dx
    asm mov word ptr buf+4, cx
    asm mov word ptr buf+6, bx
    asm mov di, word ptr exp10
    asm cmp al, 45h
    asm jz L00b7
    asm cmp al, 65h
    asm jnz L00ed
L00b7:
    asm xor bx, bx
    asm lodsb
    asm mov cl, al
    asm cmp al, 2dh
    asm jz L00e1
    asm cmp al, 2bh
    asm jz L00e1
L00c4:
    asm cmp al, 30h
    asm jc L00e4
    asm cmp al, 39h
    asm ja L00e4
    asm cmp bx, 3e8h
    asm jnc L00e4
    asm sub al, 30h
    asm cbw
    asm shl bx, 1
    asm mov dx, bx
    asm shl bx, 1
    asm shl bx, 1
    asm add bx, dx
    asm add bx, ax
L00e1:
    asm lodsb
    asm jmp L00c4
L00e4:
    asm cmp cl, 2dh
    asm jnz L00eb
    asm neg bx
L00eb:
    asm add di, bx
L00ed:
    asm pop ds
    asm lea ax, buf
    asm push ss
    asm push ax
    asm les ax, dest
    asm push es
    asm push ax
    asm call far ptr __ld_from_int64
    asm mov ax, 0f000h
    asm cmp di, ax
    asm jge L0111
    asm sub di, ax
    asm push ax
    asm les ax, dest
    asm push es
    asm push ax
    asm call far ptr __ld_scale_pow10
L0111:
    asm push di
    asm les ax, dest
    asm push es
    asm push ax
    asm call far ptr __ld_scale_pow10
    asm xchg ax, si
    asm dec ax
    asm sub ax, word ptr text
}
