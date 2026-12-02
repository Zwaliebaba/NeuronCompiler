; llsh.asm - long shift left (101E:00B1), identical to CL.LIB's LLSH.
        NAME    LLSH
_TEXT   SEGMENT BYTE PUBLIC 'CODE'
        ASSUME  CS:_TEXT
        PUBLIC  LXLSH@
LXLSH@  PROC    FAR
        cmp     cl, 16
        jae     lsh16
        mov     bx, ax
        shl     ax, cl
        shl     dx, cl
        neg     cl
        add     cl, 16
        shr     bx, cl
        or      dx, bx
        ret
lsh16:
        sub     cl, 16
        mov     dx, ax
        xor     ax, ax
        shl     dx, cl
        ret
LXLSH@  ENDP
_TEXT   ENDS
        END
