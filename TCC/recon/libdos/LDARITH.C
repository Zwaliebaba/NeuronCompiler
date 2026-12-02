/* ldarith.c -- software 80-bit long double arithmetic (add, subtract, multiply, divide)
 * for TCC's constant folding.  Reconstructed from TCC.EXE 3258:000D-3258:0694. */

#pragma inline

typedef struct {
    unsigned mant[4];           /* significand, low word first */
    int exp;                    /* biased exponent, sign bit removed */
    int sign;                   /* 0 or 1 */
} LD;

/* Unpacks the long double at DS:SI into the LD at SS:DI. */
void __ld_copy(void)
{
    asm push ss
    asm pop es
    asm sub dx, dx
    asm cld
    asm mov cx, 4
    asm rep movs word ptr es:[di], word ptr [si]
    asm lodsw
    asm shl ax, 1
    asm rcl dx, 1
    asm shr ax, 1
    asm stosw
    asm xchg ax, dx
    asm stosw
}

static int near __ld_is_nan(LD far *p)
{
    return p->exp == 0x7fff && (p->mant[3] != 0x8000 || p->mant[0] != 0 || p->mant[1] != 0 || p->mant[2] != 0);
}

/* a = a + b, or a - b when sign is 1. */
void __ld_addsub(char sign, char *a, char *b)
{
    char shift;
    char guard;
    LD x;
    LD y;

    asm push ds
    asm lds si, a
    asm lea di, x
    asm call __ld_copy
    asm lds si, b
    asm lea di, y
    asm call __ld_copy
    asm pop ds
    asm lea si, x
    asm lea di, y
    asm mov al, byte ptr sign
    asm xor al, byte ptr y.sign
    asm mov byte ptr y.sign, al
    asm xor al, byte ptr x.sign
    asm mov byte ptr sign, al
    asm mov ax, word ptr x.exp
    asm mov bx, word ptr y.exp
    asm cmp ax, 7fffh
    asm jnc L00d1
    asm cmp bx, 7fffh
    asm jnc L00c3
    asm cmp ax, bx
    asm jnc L00bd
    asm mov cl, byte ptr y.sign
    asm mov byte ptr x.sign, cl
    asm mov word ptr x.exp, bx
    asm xchg ax, bx
    asm xchg si, di
L00bd:
    asm or bx, bx
    asm ja L0107
    asm jmp short L00f5
L00c3:
    asm mov si, di
    asm mov ax, word ptr y.exp
    asm mov word ptr x.exp, ax
    asm mov ax, word ptr y.sign
    asm mov word ptr x.sign, ax
L00d1:
    asm mov ax, word ptr x.exp
    asm cmp ax, word ptr y.exp
    asm jnz L00f5
    asm mov ax, word ptr x.sign
    asm cmp ax, word ptr y.sign
    asm jz L00f5
    asm mov word ptr x.sign, 0
    asm mov ax, 0
    asm mov bx, 0
    asm mov cx, 0
    asm mov dx, 0c000h
    asm jmp L01f9
L00f5:
    asm mov ax, word ptr ss:[si]
    asm mov bx, word ptr ss:[si+2]
    asm mov cx, word ptr ss:[si+4]
    asm mov dx, word ptr ss:[si+6]
    asm jmp L01f9
L0107:
    asm sub ax, bx
    asm cmp ax, 40h
    asm jg L00f5
    asm mov byte ptr shift, al
    asm mov ax, word ptr ss:[di]
    asm mov bx, word ptr ss:[di+2]
    asm mov cx, word ptr ss:[di+4]
    asm mov dx, word ptr ss:[di+6]
    asm mov byte ptr guard, 0
    asm sub byte ptr shift, 8
    asm jl L0143
L012a:
    asm mov byte ptr guard, al
    asm mov al, ah
    asm mov ah, bl
    asm mov bl, bh
    asm mov bh, cl
    asm mov cl, ch
    asm mov ch, dl
    asm mov dl, dh
    asm mov dh, 0
    asm sub byte ptr shift, 8
    asm jge L012a
L0143:
    asm and byte ptr shift, 7
    asm jz L0159
L0149:
    asm shr dx, 1
    asm rcr cx, 1
    asm rcr bx, 1
    asm rcr ax, 1
    asm rcr byte ptr guard, 1
    asm dec byte ptr shift
    asm jnz L0149
L0159:
    asm sub di, di
    asm cmp byte ptr sign, 0
    asm jnz L0182
    asm add ax, word ptr ss:[si]
    asm adc bx, word ptr ss:[si+2]
    asm adc cx, word ptr ss:[si+4]
    asm adc dx, word ptr ss:[si+6]
    asm jnc L01da
    asm rcr dx, 1
    asm rcr cx, 1
    asm rcr bx, 1
    asm rcr ax, 1
    asm rcr byte ptr guard, 1
    asm inc word ptr x.exp
    asm jmp short L01da
L0182:
    asm xor byte ptr x.sign, 1
    asm sub ax, word ptr ss:[si]
    asm sbb bx, word ptr ss:[si+2]
    asm sbb cx, word ptr ss:[si+4]
    asm sbb dx, word ptr ss:[si+6]
    asm jnc L01af
    asm xor byte ptr x.sign, 1
    asm not dx
    asm not cx
    asm not bx
    asm not ax
    asm neg byte ptr guard
    asm cmc
    asm adc ax, di
    asm adc bx, di
    asm adc cx, di
    asm adc dx, di
L01af:
    asm mov si, 40h
    asm or dh, dh
    asm js L01da
L01b6:
    asm dec si
    asm jz L01cf
    asm shl byte ptr guard, 1
    asm rcl ax, 1
    asm rcl bx, 1
    asm rcl cx, 1
    asm adc dx, dx
    asm jns L01b6
    asm sub si, 40h
    asm add word ptr x.exp, si
    asm jmp L01da
L01cf:
    asm mov word ptr x.exp, 0
    asm mov byte ptr x.sign, 0
    asm jmp short L01f9
L01da:
    asm shl byte ptr guard, 1
    asm adc ax, di
    asm adc bx, di
    asm adc cx, di
    asm adc dx, di
    asm jnc L01ec
    asm rcr dx, 1
    asm inc word ptr x.exp
L01ec:
    asm cmp word ptr x.exp, 7fffh
    asm jnc L0211
    asm cmp word ptr x.exp, 0
    asm jz L0218
L01f9:
    asm les di, a
    asm cld
    asm stosw
    asm xchg ax, bx
    asm stosw
    asm xchg ax, cx
    asm stosw
    asm xchg ax, dx
    asm stosw
    asm mov ax, word ptr x.exp
    asm shl ax, 1
    asm or al, byte ptr x.sign
    asm ror ax, 1
    asm stosw
    asm jmp short L0227
L0211:
    asm mov word ptr x.exp, 7fffh
    asm jmp short L021d
L0218:
    asm mov word ptr x.exp, 0
L021d:
    asm sub ax, ax
    asm mov bx, ax
    asm mov cx, ax
    asm mov dx, ax
    asm jmp L01f9
L0227:
    ;
}

void __ld_add(char *a, char *b)
{
    __ld_addsub(0, a, b);
}

void __ld_sub(char *a, char *b)
{
    __ld_addsub(1, a, b);
}

/* a = a * b */
void __ld_mul(char *a, char *b)
{
    LD x;
    LD y;

    asm push ds
    asm lds si, a
    asm lea di, x
    asm call __ld_copy
    asm lds si, b
    asm lea di, y
    asm call __ld_copy
    asm pop ds
    asm mov cl, byte ptr y.sign
    asm xor byte ptr x.sign, cl
    asm mov bx, word ptr y.exp
    asm mov ax, word ptr x.exp
    asm cmp ax, 7fffh
    asm jnc L02c5
    asm cmp bx, 7fffh
    asm jnc L02f5
    asm cmp ax, bx
    asm jc L029f
    asm xchg ax, bx
L029f:
    asm or ax, ax
    asm jz L02b7
    asm add ax, bx
    asm sub ax, 3ffeh
    asm jc L02b7
    asm cmp ax, 7fffh
    asm jc L0323
    asm mov di, 7fffh
    asm mov dx, 8000h
    asm jmp short L02bc
L02b7:
    asm sub di, di
    asm mov dx, 0
L02bc:
    asm sub ax, ax
    asm mov bx, ax
    asm mov cx, ax
    asm jmp L0429
L02c5:
    if (y.exp == 0 || __ld_is_nan(&x))
        asm jmp short L031b
    *(unsigned *)(a + 8) &= 0x7fff;
    if (x.sign & 0xff)
        *(unsigned *)(a + 8) ^= 0x8000;
    asm jmp L043f
L02f5:
    if (x.exp == 0 || __ld_is_nan(&y))
        asm jmp short L031b
    asm mov di, 7fffh
    asm mov ax, word ptr y
    asm mov bx, word ptr y.mant+2
    asm mov cx, word ptr y.mant+4
    asm mov dx, word ptr y.mant+6
    asm jmp L0429
L031b:
    asm mov dx, 0c000h
    asm mov di, 7fffh
    asm jmp L02bc
L0323:
    asm mov word ptr x.exp, ax
    asm sub di, di
    asm mov cx, di
    asm mov si, di
    asm test byte ptr y.mant+3, 80h
    asm jz L0338
    asm mov cx, word ptr x
    asm mov si, word ptr x.mant+2
L0338:
    asm test byte ptr x.mant+3, 80h
    asm jz L034d
    asm add cx, word ptr y
    asm adc si, word ptr y.mant+2
    asm adc di, di
    asm test byte ptr y.mant+3, 80h
    asm jz L034d
    asm dec di
L034d:
    asm sub bx, bx
    asm mov ax, word ptr y
    asm mul word ptr x.mant+4
    asm add cx, ax
    asm adc si, dx
    asm adc di, 0
    asm mov ax, word ptr y.mant+4
    asm or ax, ax
    asm jz L037a
    asm mul word ptr x
    asm add cx, ax
    asm adc si, dx
    asm adc di, 0
    asm mov ax, word ptr y.mant+4
    asm mul word ptr x.mant+2
    asm add si, ax
    asm adc di, dx
    asm adc bx, 0
L037a:
    asm mov ax, word ptr y
    asm mul word ptr x.mant+6
    asm add si, ax
    asm adc di, dx
    asm adc bx, 0
    asm mov ax, word ptr y.mant+2
    asm mul word ptr x.mant+4
    asm add si, ax
    asm adc di, dx
    asm adc bx, 0
    asm mov ax, word ptr y.mant+6
    asm or ax, ax
    asm jz L03a5
    asm mul word ptr x
    asm add si, ax
    asm adc di, dx
    asm adc bx, 0
L03a5:
    asm sub cx, cx
    asm push si
    asm mov si, cx
    asm mov ax, word ptr y.mant+2
    asm mul word ptr x.mant+6
    asm add di, ax
    asm adc bx, dx
    asm adc cx, 0
    asm mov ax, word ptr y.mant+4
    asm or ax, ax
    asm jz L03d5
    asm mul word ptr x.mant+4
    asm add di, ax
    asm adc bx, dx
    asm adc cx, 0
    asm mov ax, word ptr y.mant+4
    asm mul word ptr x.mant+6
    asm add bx, ax
    asm adc cx, dx
    asm adc si, 0
L03d5:
    asm mov ax, word ptr y.mant+6
    asm or ax, ax
    asm jz L0400
    asm mul word ptr x.mant+2
    asm add di, ax
    asm adc bx, dx
    asm adc cx, 0
    asm adc si, 0
    asm mov ax, word ptr y.mant+6
    asm mul word ptr x.mant+4
    asm add bx, ax
    asm adc cx, dx
    asm adc si, 0
    asm mov ax, word ptr y.mant+6
    asm mul word ptr x.mant+6
    asm add cx, ax
    asm adc si, dx
L0400:
    asm mov dx, si
    asm xchg ax, di
    asm pop si
    asm mov di, word ptr x.exp
    asm or dx, dx
    asm js L0416
    asm dec di
    asm shl si, 1
    asm rcl ax, 1
    asm rcl bx, 1
    asm rcl cx, 1
    asm rcl dx, 1
L0416:
    asm shl si, 1
    asm adc ax, 0
    asm adc bx, 0
    asm adc cx, 0
    asm adc dx, 0
    asm jnc L0429
    asm rcr dx, 1
    asm inc di
L0429:
    asm mov si, di
    asm les di, a
    asm cld
    asm stosw
    asm xchg ax, bx
    asm stosw
    asm xchg ax, cx
    asm stosw
    asm xchg ax, dx
    asm stosw
    asm xchg ax, si
    asm shl ax, 1
    asm or al, byte ptr x.sign
    asm ror ax, 1
    asm stosw
L043f:
    ;
}

/* a = a / b */
void __ld_div(char *a, char *b)
{
    LD x;
    LD y;
    LD q;
    int rem;
    char c;

    asm mov word ptr rem, 0
    asm push ds
    asm lds si, a
    asm lea di, x
    asm call __ld_copy
    asm lds si, b
    asm lea di, y
    asm call __ld_copy
    asm pop ds
    asm mov al, byte ptr x.sign
    asm xor al, byte ptr y.sign
    asm mov byte ptr q.sign, al
    asm mov si, word ptr y.exp
    asm mov ax, word ptr x.exp
    asm cmp si, 7fffh
    asm jnc L04ac
    asm cmp ax, 7fffh
    asm jnc L04bf
    asm or si, si
    asm jz L049a
    asm or ax, ax
    asm jz L04bf
    asm add ax, 3ffeh
    asm sub ax, si
    asm jc L04ac
    asm cmp ax, 7fffh
    asm jc L04db
L049a:
    asm mov dx, 7fffh
    asm mov si, 8000h
    asm or ax, ax
    asm jnz L04b6
L04a4:
    asm mov dx, 7fffh
    asm mov si, 0c000h
    asm jmp short L04b6
L04ac:
    asm sub dx, dx
    asm mov si, 8000h
    asm cmp ax, 7fffh
    asm jnc L04a4
L04b6:
    asm sub ax, ax
    asm mov bx, ax
    asm mov cx, ax
    asm jmp L067b
L04bf:
    *(unsigned *)(a + 8) &= 0x7fff;
    if (q.sign & 0xff)
        *(unsigned *)(a + 8) ^= 0x8000;
    asm jmp L068f
L04db:
    asm mov word ptr q.exp, ax
    asm sub cx, cx
    asm mov dx, word ptr x.mant+6
    asm mov si, word ptr y.mant+6
    asm cmp si, dx
    asm ja L04ed
    asm sub dx, si
    asm inc cx
L04ed:
    asm mov ax, word ptr x.mant+4
    asm div si
    asm adc ax, 1
    asm adc cl, ch
    asm mov byte ptr c, cl
    asm mov word ptr q.mant+6, ax
    asm push ax
    asm mov ax, word ptr y
    asm mov bx, word ptr y.mant+2
    asm jcxz L0517
    asm mov dx, word ptr y.mant+4
L0509:
    asm sub word ptr x, ax
    asm sbb word ptr x.mant+2, bx
    asm sbb word ptr x.mant+4, dx
    asm sbb word ptr x.mant+6, si
    asm loop L0509
L0517:
    asm pop si
    asm mul si
    asm mov word ptr rem, ax
    asm xchg ax, dx
    asm xchg ax, bx
    asm mul si
    asm add bx, ax
    asm adc cx, dx
    asm mov ax, word ptr y.mant+4
    asm mul si
    asm add cx, ax
    asm adc dx, 0
    asm xchg ax, dx
    asm xchg ax, si
    asm mul word ptr y.mant+6
    asm add ax, si
    asm adc dx, 0
    asm sub bx, word ptr x
    asm sbb cx, word ptr x.mant+2
    asm sbb ax, word ptr x.mant+4
    asm sbb dx, word ptr x.mant+6
    asm mov word ptr x, bx
    asm mov word ptr x.mant+2, cx
    asm mov word ptr x.mant+4, ax
    asm mov si, word ptr y.mant+6
    asm div si
    asm xchg ax, cx
    asm div si
    asm sub dx, dx
    asm stc
    asm adc ax, dx
    asm adc cx, dx
    asm sub dx, ax
    asm mov word ptr q.mant+4, dx
    asm sbb word ptr q.mant+6, cx
    asm sbb byte ptr c, 0
    asm push ax
    asm mov ax, word ptr y
    asm mov bx, word ptr y.mant+2
    asm jcxz L0583
    asm mov dx, word ptr y.mant+4
L0575:
    asm sub word ptr rem, ax
    asm sbb word ptr x, bx
    asm sbb word ptr x.mant+2, dx
    asm sbb word ptr x.mant+4, si
    asm loop L0575
L0583:
    asm pop si
    asm mul si
    asm xchg ax, dx
    asm xchg ax, bx
    asm mul si
    asm add bx, ax
    asm adc cx, dx
    asm mov ax, word ptr y.mant+4
    asm mul si
    asm add cx, ax
    asm adc dx, 0
    asm xchg ax, dx
    asm xchg ax, si
    asm mul word ptr y.mant+6
    asm add ax, si
    asm adc dx, 0
    asm sub bx, word ptr rem
    asm sbb cx, word ptr x
    asm sbb ax, word ptr x.mant+2
    asm sbb dx, word ptr x.mant+4
    asm mov word ptr rem, bx
    asm mov word ptr x, cx
    asm mov word ptr x.mant+2, ax
    asm mov si, word ptr y.mant+6
    asm div si
    asm xchg ax, cx
    asm div si
    asm sub dx, dx
    asm stc
    asm adc ax, dx
    asm adc cx, dx
    asm mov word ptr q.mant+2, ax
    asm add word ptr q.mant+4, cx
    asm adc word ptr q.mant+6, dx
    asm adc byte ptr c, dl
    asm xchg ax, si
    asm mov dx, word ptr y.mant+2
    asm xchg ax, dx
    asm mov bx, word ptr y.mant+4
    asm jcxz L05e7
L05dc:
    asm sub word ptr rem, ax
    asm sbb word ptr x, bx
    asm sbb word ptr x.mant+2, dx
    asm loop L05dc
L05e7:
    asm mul si
    asm xchg ax, dx
    asm xchg ax, bx
    asm mul si
    asm add bx, ax
    asm adc cx, dx
    asm mov ax, word ptr y.mant+6
    asm mul si
    asm add ax, cx
    asm adc dx, 0
    asm sub bx, word ptr rem
    asm sbb ax, word ptr x
    asm sbb dx, word ptr x.mant+2
    asm mov word ptr rem, bx
    asm mov word ptr x, ax
    asm mov si, word ptr y.mant+4
    asm add si, si
    asm mov si, word ptr y.mant+6
    asm adc si, 0
    asm jnc L061b
    asm xchg bx, dx
    asm jmp short L062c
L061b:
    asm shl bx, 1
    asm rcl ax, 1
    asm rcl dx, 1
    asm div si
    asm xchg ax, bx
    asm div si
    asm shr bx, 1
    asm rcr ax, 1
    asm rcr dh, 1
L062c:
    asm mov cx, 0ffffh
    asm mov si, cx
    asm mov dl, cl
    asm not bx
    asm not ax
    asm neg dh
    asm cmc
    asm adc ax, 0
    asm adc bx, word ptr q.mant+2
    asm adc cx, word ptr q.mant+4
    asm adc si, word ptr q.mant+6
    asm adc dl, byte ptr c
    asm shr dl, 1
    asm jnc L065a
    asm rcr si, 1
    asm rcr cx, 1
    asm rcr bx, 1
    asm rcr ax, 1
    asm rcr dh, 1
    asm inc word ptr q.exp
L065a:
    asm sub di, di
    asm add dh, dh
    asm adc ax, di
    asm adc bx, di
    asm adc cx, di
    asm adc si, di
    asm adc dl, 0
    asm mov dx, word ptr q.exp
    asm jz L0672
    asm mov si, 8000h
    asm inc dx
L0672:
    asm cmp dx, 7fffh
    asm jc L067b
    asm jmp L049a
L067b:
    asm les di, a
    asm cld
    asm stosw
    asm xchg ax, bx
    asm stosw
    asm xchg ax, cx
    asm stosw
    asm xchg ax, si
    asm stosw
    asm xchg ax, dx
    asm shl ax, 1
    asm or al, byte ptr q.sign
    asm ror ax, 1
    asm stosw
L068f:
    ;
}
