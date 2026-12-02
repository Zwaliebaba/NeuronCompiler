; psbp.asm - PSBP@, huge pointer difference (TCC.EXE private library, 33A0:0001).
; Byte-identical to CL.LIB's PSBP. In: DX:AX - CX:BX (huge pointers). Out: DX:AX = long.
PSBP_TEXT	segment byte public 'CODE'
		assume	cs:PSBP_TEXT
		public	PSBP@

PSBP@		proc	far
		push	di
		mov	di,cx
		mov	ch,dh
		mov	cl,4
		shl	dx,cl
		shr	ch,cl
		add	dx,ax
		adc	ch,0
		mov	ax,di
		shl	di,cl
		shr	ah,cl
		add	bx,di
		adc	ah,0
		sub	dx,bx
		sbb	ch,ah
		mov	al,ch
		cbw
		xchg	ax,dx
		pop	di
		ret
PSBP@		endp

PSBP_TEXT	ends
		end
