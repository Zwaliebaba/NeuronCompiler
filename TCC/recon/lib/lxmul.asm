; lxmul.asm - LXMUL@, long multiply (TCC.EXE private library, 3389:000B).
; Hand-written. Older than CL.LIB's LXMUL (0x19 bytes, no zero tests); this one is 0x14 bytes.
; In: DX:AX * CX:BX.  Out: DX:AX.  Far, register interface.
LXMUL_TEXT	segment byte public 'CODE'
		assume	cs:LXMUL_TEXT
		public	LXMUL@

LXMUL@		proc	far
		push	bp
		mov	bp,ax
		mov	ax,dx
		mul	bx
		xchg	ax,cx
		mul	bp
		add	cx,ax
		mov	ax,bp
		mul	bx
		add	dx,cx
		pop	bp
		ret
LXMUL@		endp

LXMUL_TEXT	ends
		end
