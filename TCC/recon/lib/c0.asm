; c0.asm - TCC.EXE's own start-up module (1000:0000-01EB, DGROUP:0000-001F).
; Not Borland's C0.ASM: no _setargv/_setenvp, no vector saving, no 8087 test.
; It sets SS:SP to DGROUP:stack top, splits the command tail into argv on the
; stack, clears _BSS, calls main(argc, argv) and falls into exit().

        NAME    c0

C0_TEXT SEGMENT BYTE PUBLIC 'CODE'
C0_TEXT ENDS
_TEXT   SEGMENT BYTE PUBLIC 'CODE'      ; the long helpers (LDIV, LLSH, LRSH, LURSH) follow c0
_TEXT   ENDS
_DATA   SEGMENT PARA PUBLIC 'DATA'
_DATA   ENDS
_BSS    SEGMENT WORD PUBLIC 'BSS'
_BSS    ENDS
_BSSEND SEGMENT BYTE PUBLIC 'STACK'
_BSSEND ENDS
_STACK  SEGMENT PARA STACK 'STACK'
_STACK  ENDS
_HEAP   SEGMENT PARA PUBLIC 'HEAP'
_HEAP   ENDS

DGROUP  GROUP   _DATA, _BSS, _BSSEND

        EXTRN   _main:FAR

_DATA   SEGMENT
        PUBLIC  _errno, __heapbase, __heaptop, __brklvl, __psp, __envseg
        PUBLIC  STACK_LIMIT
        EXTRN   INT18_VECTOR:DWORD       ; main's saved INT 18h vector
_errno          dw      0               ; DGROUP:0000
                dw      0
__heapbase      dd      heapstart       ; DGROUP:0004
__heaptop       dd      0               ; DGROUP:0008
__brklvl        dd      heapstart       ; DGROUP:000C
heapend         dd      0               ; DGROUP:0010 (unused)
heapmid1        dd      0               ; DGROUP:0014 (unused)
heapmid2        dd      0               ; DGROUP:0018 (unused)
__psp           dw      0               ; DGROUP:001C
__envseg        dw      0               ; DGROUP:001E
_DATA   ENDS

_BSS    SEGMENT
bdata   label   byte
_BSS    ENDS

_BSSEND SEGMENT
edata   label   byte
_BSSEND ENDS

_STACK  SEGMENT
        db      2BCh dup (?)
STACK_LIMIT     label   byte            ; DGROUP:78FC, the recursion guard of declartr/expr/fold
        db      (1800h - 2BCh) dup (?)
_STACK  ENDS

_HEAP   SEGMENT
heapstart label byte
_HEAP   ENDS

PSPHigh equ     2
PSPEnv  equ     2Ch
PSPCmd  equ     80h

C0_TEXT SEGMENT
        ASSUME  CS:C0_TEXT, DS:NOTHING, ES:NOTHING, SS:NOTHING
        PUBLIC  _exit, INT18_DISPATCH

start:
        mov     dx, DGROUP
        mov     es, dx
        cli
        mov     ss, dx
        mov     sp, offset DGROUP:heapstart
        sti
        mov     ax, seg heapstart
        mov     bx, ax
        mov     cx, ds:[PSPHigh]
        mov     word ptr es:__heaptop+2, cx
        mov     word ptr es:heapend+2, cx
        sub     cx, ax
        shr     cx, 1
        add     cx, bx
        mov     word ptr es:heapmid1+2, cx
        mov     word ptr es:heapmid2+2, cx
        mov     es:__psp, ds
        mov     cx, ds:[PSPEnv]
        mov     es:__envseg, cx
; copy the command tail to the top of the stack
        mov     di, sp
        mov     si, PSPCmd+1
        mov     ch, 0
        mov     cl, ds:[PSPCmd]
        mov     ax, cx
        sub     di, cx
        dec     di
        db      81h, 0E7h, 0FEh, 0FFh   ; and di, 0FFFEh (word immediate)
        mov     sp, di
        push    ss
        pop     es
        cld
        rep     movsb
        mov     bp, di
        mov     ds, dx
        mov     es, dx
        ASSUME  DS:DGROUP
        push    ax
; clear _BSS
        xor     ax, ax
        mov     cx, offset DGROUP:edata
        mov     di, offset DGROUP:bdata
        sub     cx, di
        rep     stosb
; split the tail into words from the end, pushing far pointers to them
        pop     cx
        mov     bx, 1
        push    ax                      ; argv[argc] = NULL
        push    ax
        mov     [bp], al
        jcxz    lastword
nextchar:
        dec     bp
        cmp     byte ptr [bp], 20h
        je      blank
        cmp     byte ptr [bp], 9
        je      blank
        mov     ah, 1
        jmp     short nextloop
blank:
        or      ah, ah
        mov     [bp], al
        jz      nextloop
        inc     bp
        push    ss
        push    bp
        dec     bp
        inc     bx
        xor     ax, ax
nextloop:
        loop    nextchar
lastword:
        or      ah, ah
        jz      noword
        inc     bx
        push    ss
        push    bp
noword:
        push    ss                      ; argv[0]
        push    bp
        mov     ax, sp
        push    ss
        push    ax
        push    bx
        call    _main
        push    ax
        push    ax
        push    ax

; void cdecl exit(int status)
_exit   PROC    FAR
        mov     ax, word ptr INT18_VECTOR
        or      ax, word ptr INT18_VECTOR+2
        jz      noint18
        lds     dx, INT18_VECTOR
        mov     ax, 2518h
        int     21h
noint18:
        mov     bp, sp
        mov     al, [bp+4]
        mov     ah, 4Ch
        int     21h
_exit   ENDP

; INT 18h handler: "int 18h; db n" jumps through the word table below at index -n
INT18_DISPATCH PROC NEAR
        push    ax
        push    bp
        mov     bp, sp
        pushf
        push    bx
        push    es
        les     bx, [bp+4]
        inc     word ptr [bp+4]
        mov     bl, es:[bx]
        mov     bh, 0
        shl     bx, 1
        pop     es
        neg     bx
        mov     bx, cs:int18_table[bx]
        mov     [bp+2], bx
        pop     bx
        popf
        pop     bp
        ret
INT18_DISPATCH ENDP

        db      90h                     ; pad to an even address (EVEN; written out, TASM warns in a BYTE segment)
; the jump table, indexed downwards from int18_table; unused, so the slots hold NOPs.
; Written out rather than with DUP, which TASM emits as LIDATA.
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
        dw      9090h, 9090h, 9090h, 9090h, 9090h, 9090h, 9090h
int18_table dw  9090h
C0_TEXT ENDS

        END     start
