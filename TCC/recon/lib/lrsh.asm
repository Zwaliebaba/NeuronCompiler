; lrsh.asm - signed long shift right (101E:00D0), identical to CL.LIB's LRSH.
        NAME    LRSH
_TEXT   SEGMENT BYTE PUBLIC 'CODE'
        ASSUME  CS:_TEXT
        PUBLIC  LXRSH@
LXRSH@  PROC    FAR
        cmp     cl, 16
        jae     rsh16
        mov     bx, dx
        shr     ax, cl
        sar     dx, cl
        neg     cl
        add     cl, 16
        shl     bx, cl
        or      ax, bx
        ret
rsh16:
        sub     cl, 16
        mov     ax, dx
        cwd
        sar     ax, cl
        ret
LXRSH@  ENDP
_TEXT   ENDS
        END
