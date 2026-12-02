; ldiv.asm - long division and remainder helpers (101E:000C-00B0).
; Turbo C's LDIV module, but "or di,0Ch" and "xor di,4" are encoded with a word
; immediate (81 /1, 81 /6), where CL.LIB's LDIV has the short form (83).
        NAME    LDIV

_TEXT   SEGMENT BYTE PUBLIC 'CODE'
        ASSUME  CS:_TEXT
        PUBLIC  LDIV@, LUDIV@, LMOD@, LUMOD@

LDIV@   PROC    FAR
        xor     cx, cx                  ; signed division
        jmp     short common
LUDIV@  label   far
        mov     cx, 1                   ; unsigned division
        jmp     short common
LMOD@   label   far
        mov     cx, 2                   ; signed modulus
        jmp     short common
LUMOD@  label   far
        mov     cx, 3                   ; unsigned modulus
common:
        push    bp
        push    si
        push    di
        mov     bp, sp
        mov     di, cx
        mov     ax, [bp+10]             ; dividend
        mov     dx, [bp+12]
        mov     bx, [bp+14]             ; divisor
        mov     cx, [bp+16]
        or      cx, cx
        jnz     notsimple
        or      dx, dx
        jz      simple
        or      bx, bx
        jz      simple
notsimple:
        test    di, 1
        jnz     positive
        or      dx, dx
        jns     divpos
        neg     dx
        neg     ax
        sbb     dx, 0
        db      81h, 0CFh, 0Ch, 00h     ; or di, 0Ch (word immediate)
divpos:
        or      cx, cx
        jns     positive
        neg     cx
        neg     bx
        sbb     cx, 0
        db      81h, 0F7h, 04h, 00h     ; xor di, 4 (word immediate)
positive:
        mov     bp, cx
        mov     cx, 32
        push    di
        xor     di, di
        xor     si, si
xloop:
        shl     ax, 1
        rcl     dx, 1
        rcl     si, 1
        rcl     di, 1
        cmp     di, bp
        jb      nosub
        ja      subtract
        cmp     si, bx
        jb      nosub
subtract:
        sub     si, bx
        sbb     di, bp
        inc     ax
nosub:
        loop    xloop
        pop     bx
        test    bx, 2
        jz      usequo
        mov     ax, si
        mov     dx, di
        shr     bx, 1
usequo:
        test    bx, 4
        jz      finish
        neg     dx
        neg     ax
        sbb     dx, 0
finish:
        pop     di
        pop     si
        pop     bp
        ret     8
simple:
        div     bx
        test    di, 2
        jz      quotient
        mov     ax, dx
quotient:
        xor     dx, dx
        jmp     short finish
LDIV@   ENDP

_TEXT   ENDS
        END
