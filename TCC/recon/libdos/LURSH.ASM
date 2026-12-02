; lursh.asm - unsigned long shift right (101E:00EE), identical to CL.LIB's LURSH.
        NAME    LURSH
_TEXT   SEGMENT BYTE PUBLIC 'CODE'
        ASSUME  CS:_TEXT
        PUBLIC  LXURSH@
LXURSH@ PROC    FAR
        cmp     cl, 16
        jae     ursh16
        mov     bx, dx
        shr     ax, cl
        shr     dx, cl
        neg     cl
        add     cl, 16
        shl     bx, cl
        or      ax, bx
        ret
ursh16:
        sub     cl, 16
        mov     ax, dx
        xor     dx, dx
        shr     ax, cl
        ret
LXURSH@ ENDP
_TEXT   ENDS
        END
