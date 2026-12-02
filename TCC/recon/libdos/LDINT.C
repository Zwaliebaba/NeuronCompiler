/* ldint.c -- conversions between 80-bit long doubles and 64-bit or 32-bit integers,
 * for TCC's constant folding.  Reconstructed from TCC.EXE 32E5:0008-32E5:01CD. */

#pragma inline

/* Converts the 64-bit signed integer at src to a long double at dst. */
void __ld_from_int64(char *src, char *dst)
{
    asm push ds
    asm lds si, src
    asm mov ax, word ptr [si]
    asm mov bx, word ptr [si+2]
    asm mov cx, word ptr [si+4]
    asm mov dx, word ptr [si+6]
    asm pop ds
    asm mov di, 0
    asm or dx, dx
    asm jl L0036
    asm jg L004b
    asm or cx, cx
    asm jnz L004b
    asm or bx, bx
    asm jnz L004b
    asm or ax, ax
    asm jnz L004b
    asm sub si, si
    asm jmp short L0073
L0036:
    asm not dx
    asm not cx
    asm not bx
    asm neg ax
    asm cmc
    asm adc bx, 0
    asm adc cx, 0
    asm adc dx, 0
    asm mov di, 1
L004b:
    asm mov si, 40h
L004e:
    asm or dx, dx
    asm jnz L005c
    asm xchg dx, cx
    asm xchg cx, bx
    asm xchg ax, bx
    asm sub si, 10h
    asm jmp L004e
L005c:
    asm js L0069
L005e:
    asm dec si
    asm add ax, ax
    asm adc bx, bx
    asm adc cx, cx
    asm adc dx, dx
    asm jns L005e
L0069:
    asm add si, 3ffeh
    asm shl si, 1
    asm or si, di
    asm ror si, 1
L0073:
    asm les di, dst
    asm cld
    asm stosw
    asm xchg ax, bx
    asm stosw
    asm xchg ax, cx
    asm stosw
    asm xchg ax, dx
    asm stosw
    asm xchg ax, si
    asm stosw
}

/* Converts the long double at src to a 64-bit signed integer at dst (truncating). */
void __ld_to_int64(char *src, char *dst)
{
    asm push ds
    asm lds si, src
    asm mov di, 7fffh
    asm and di, word ptr [si+8]
    asm sub di, 3ffeh
    asm cmp di, 3fh
    asm jg L00a6
    asm or di, di
    asm jge L00b1
    asm sub dx, dx
    asm jmp short L00a9
L00a6:
    asm mov dx, 8000h
L00a9:
    asm sub ax, ax
    asm mov bx, ax
    asm mov cx, ax
    asm jmp short L00fa
L00b1:
    asm mov dx, word ptr [si+6]
    asm mov cx, word ptr [si+4]
    asm mov bx, word ptr [si+2]
    asm mov ax, word ptr [si]
    asm sub di, 30h
    asm ja L00d1
L00c1:
    asm mov ax, bx
    asm mov bx, cx
    asm mov cx, dx
    asm sub dx, dx
    asm add di, 10h
    asm jle L00c1
    asm and di, 0fh
L00d1:
    asm neg di
    asm jz L00e3
    asm add di, 10h
L00d8:
    asm shr dx, 1
    asm rcr cx, 1
    asm rcr bx, 1
    asm rcr ax, 1
    asm dec di
    asm jg L00d8
L00e3:
    asm test byte ptr [si+9], 80h
    asm jz L00fa
    asm sub si, si
    asm not dx
    asm not cx
    asm not bx
    asm neg ax
    asm cmc
    asm adc bx, si
    asm adc cx, si
    asm adc dx, si
L00fa:
    asm les di, dst
    asm cld
    asm stosw
    asm xchg ax, bx
    asm stosw
    asm xchg ax, cx
    asm stosw
    asm xchg ax, dx
    asm stosw
    asm sub di, 8
    asm pop ds
}

/* Converts a long double to long; 0x80000000 when it does not fit. */
long __ld_to_long(char *ld)
{
    unsigned buf[4];

    __ld_to_int64(ld, (char *)buf);
    asm mov ax, word ptr buf+2
    asm cwd
    asm cmp dx, word ptr buf+4
    asm jnz L0138
    asm cmp dx, word ptr buf+6
    asm jnz L0138
    asm xchg ax, dx
    asm mov ax, word ptr buf
    asm jmp short L013d
L0138:
    asm sub ax, ax
    asm mov dx, 8000h
L013d:
    ;
}

/* Converts a long double to unsigned long; 0xFFFFFFFF when it does not fit. */
unsigned long __ld_to_ulong(char *ld)
{
    unsigned buf[4];

    __ld_to_int64(ld, (char *)buf);
    asm mov ax, word ptr buf
    asm mov dx, word ptr buf+2
    asm mov cx, word ptr buf+4
    asm or cx, word ptr buf+6
    asm jz L016b
    asm mov ax, 0ffffh
    asm mov dx, ax
L016b:
    ;
}

void __ld_from_long(long value, char *ld)
{
    unsigned buf[4];

    asm mov ax, word ptr value
    asm mov word ptr buf, ax
    asm mov ax, word ptr value+2
    asm mov word ptr buf+2, ax
    asm cwd
    asm mov word ptr buf+4, dx
    asm mov word ptr buf+6, dx
    __ld_from_int64((char *)buf, ld);
}

void __ld_from_ulong(unsigned long value, char *ld)
{
    unsigned buf[4];

    asm mov ax, word ptr value
    asm mov word ptr buf, ax
    asm mov ax, word ptr value+2
    asm mov word ptr buf+2, ax
    asm sub ax, ax
    asm mov word ptr buf+4, ax
    asm mov word ptr buf+6, ax
    __ld_from_int64((char *)buf, ld);
}
