; pada.asm - PADA@, PSBA@: huge pointer += / -= long (TCC.EXE private library, 3392:0003).
; Byte-identical to CL.LIB's PADA. In: DX:AX = address of the huge pointer, CX:BX = long.
PADA_TEXT	segment byte public 'CODE'
		assume	cs:PADA_TEXT
		public	PADA@, PSBA@

PADA@		proc	far
		mov	es,dx
		xchg	ax,bx
		mov	dx,es:[bx+2]
		push	bx
		mov	bx,es:[bx]
		or	cx,cx
		jge	add_pos
		not	ax
		not	cx
		add	ax,1
		adc	cx,0
		jmp	sub_pos
add_pos:	add	bx,ax
		jnc	add_seg
		add	dx,1000h
add_seg:	mov	ah,cl
		mov	cl,4
		shl	ah,cl
		xor	al,al
		add	dx,ax
		mov	ch,bl
		shr	bx,cl
		add	dx,bx
		mov	al,ch
		and	ax,0Fh
		pop	bx
		mov	es:[bx],ax
		mov	es:[bx+2],dx
		ret
PADA@		endp

PSBA@		proc	far
		mov	es,dx
		xchg	ax,bx
		mov	dx,es:[bx+2]
		push	bx
		mov	bx,es:[bx]
		or	cx,cx
		jge	sub_pos
		not	ax
		not	cx
		add	ax,1
		adc	cx,0
		jmp	add_pos
sub_pos:	sub	bx,ax
		jnc	sub_seg
		sub	dx,1000h
sub_seg:	mov	ah,cl
		mov	cl,4
		shl	ah,cl
		xor	al,al
		sub	dx,ax
		mov	ch,bl
		shr	bx,cl
		add	dx,bx
		mov	al,ch
		and	ax,0Fh
		pop	bx
		mov	es:[bx],ax
		mov	es:[bx+2],dx
		ret
PSBA@		endp

PADA_TEXT	ends
		end
