/* ldconv.c -- rounds an 80-bit long double to float or double precision and converts it,
 * for TCC's constant folding.  Reconstructed from TCC.EXE 32C8:0007-32C8:01D5. */

#pragma inline

/* Rounds the long double at ld to the 24-bit significand of a float, in place. */
void __ld_round_to_float(char *ld)
{
    asm push ds
    asm lds si, ld
    asm mov ax, word ptr [si+4]
    asm mov dx, word ptr [si+6]
    asm cmp word ptr [si], 0
    asm jnz L0029
    asm cmp word ptr [si+2], 0
    asm jnz L0029
    asm test al, 7fh
    asm jnz L0029
    asm test ah, 1
    asm jz L0043
L0029:
    asm add al, al
    asm adc ah, 0
    asm adc dx, 0
    asm jnc L0043
    asm rcr dx, 1
    asm rcr ax, 1
    asm inc word ptr [si+8]
    asm mov bx, 7fffh
    asm and bx, word ptr [si+8]
    asm inc bx
    asm jo L0055
L0043:
    asm mov al, 0
    asm sub bx, bx
    asm mov word ptr [si], bx
    asm mov word ptr [si+2], bx
    asm mov word ptr [si+4], ax
    asm mov word ptr [si+6], dx
    asm pop ds
    asm jmp short L005c
L0055:
    asm sub ax, ax
    asm mov dx, 8000h
    asm jmp L0043
L005c:
    ;
}

/* Stores the long double at src as a float at dst. */
void __ld_to_float(char *src, char *dst)
{
    char t[10];

    asm push ds
    asm lds si, src
    asm lea di, t
    asm push ss
    asm pop es
    asm mov cx, 5
    asm cld
    asm rep movsw
    asm pop ds
    __ld_round_to_float(t);
    asm mov bx, word ptr t+8
    asm mov cl, 0
    asm shl bx, 1
    asm rcl cl, 1
    asm shr bx, 1
    asm cmp bx, 7fffh
    asm jz L00b6
    asm add bx, 0c080h
    asm jle L00c8
    asm cmp bx, 0ffh
    asm jge L00c1
    asm mov bh, byte ptr t+7
    asm mov ax, word ptr t+5
    asm xchg bh, bl
    asm shl bl, 1
L00a9:
    asm shr cl, 1
    asm rcr bx, 1
    asm les di, dst
    asm cld
    asm stosw
    asm xchg ax, bx
    asm stosw
    asm jmp short L00ce
L00b6:
    asm mov bl, byte ptr t+7
    asm shl bl, 1
    asm mov bh, 0ffh
    asm sub ax, ax
    asm jmp L00a9
L00c1:
    asm mov bx, 0ff00h
    asm sub ax, ax
    asm jmp L00a9
L00c8:
    asm sub bx, bx
    asm sub ax, ax
    asm jmp L00a9
L00ce:
    ;
}

/* Rounds the long double at ld to the 53-bit significand of a double, in place. */
void __ld_round_to_double(char *ld)
{
    asm push ds
    asm lds si, ld
    asm mov ax, word ptr [si+1]
    asm mov dh, 3
    asm and dh, al
    asm or dh, byte ptr [si]
    asm jnz L00ee
    asm test al, 8
    asm jz L010c
L00ee:
    asm add ax, 4
    asm jnc L010c
    asm sub bx, bx
    asm adc word ptr [si+3], bx
    asm adc word ptr [si+5], bx
    asm adc byte ptr [si+7], bl
    asm jnc L010c
    asm inc word ptr [si+8]
    asm mov di, 7fffh
    asm and di, word ptr [si+8]
    asm inc di
    asm jo L0117
L010c:
    asm and al, 0f8h
    asm mov byte ptr [si], 0
    asm mov word ptr [si+1], ax
L0114:
    asm pop ds
    asm jmp short L0126
L0117:
    asm mov word ptr [si], bx
    asm mov word ptr [si+2], bx
    asm mov word ptr [si+4], bx
    asm mov word ptr [si+6], 8000h
    asm jmp L0114
L0126:
    ;
}

/* Stores the long double at src as a double at dst. */
void __ld_to_double(char *src, char *dst)
{
    char t[10];

    asm push ds
    asm lds si, src
    asm lea di, t
    asm push ss
    asm pop es
    asm mov cx, 5
    asm cld
    asm rep movsw
    asm pop ds
    __ld_round_to_double(t);
    asm mov ax, word ptr t+1
    asm mov di, word ptr t+3
    asm mov cx, word ptr t+5
    asm mov dl, byte ptr t+7
    asm mov bx, word ptr t+8
    asm and bx, 7fffh
    asm cmp bx, 7fffh
    asm jz L01b3
    asm add bx, 0c400h
    asm jle L01ae
    asm cmp bx, 7ffh
    asm jge L01c0
    asm shl dl, 1
    asm shr bx, 1
    asm rcr dl, 1
    asm or al, bh
    asm mov dh, bl
    asm mov bx, di
    asm shr di, 1
    asm rcr ax, 1
    asm rcr dx, 1
    asm rcr cx, 1
    asm rcr bx, 1
    asm shr di, 1
    asm rcr ax, 1
    asm rcr dx, 1
    asm rcr cx, 1
    asm rcr bx, 1
    asm shl word ptr t+8, 1
    asm adc al, 0
    asm shr di, 1
    asm rcr ax, 1
    asm rcr dx, 1
    asm rcr cx, 1
    asm rcr bx, 1
L01a1:
    asm les di, dst
    asm cld
    asm stosw
    asm xchg ax, bx
    asm stosw
    asm xchg ax, cx
    asm stosw
    asm xchg ax, dx
    asm stosw
    asm jmp short L01d0
L01ae:
    asm mov dx, 0
    asm jmp short L01c3
L01b3:
    asm and dx, 7fh
    asm shr dx, 1
    asm shr dx, 1
    asm db 81h, 0cah, 0e0h, 0ffh     /* or dx, 0ffe0h: TASM 1.01 would encode 83 CA E0 */
    asm jmp short L01c3
L01c0:
    asm mov dx, 0ffe0h
L01c3:
    asm shl word ptr t+8, 1
    asm rcr dx, 1
    asm sub cx, cx
    asm mov bx, cx
    asm mov ax, cx
    asm jmp L01a1
L01d0:
    ;
}
