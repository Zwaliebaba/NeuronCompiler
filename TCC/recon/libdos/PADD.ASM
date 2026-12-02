; padd.asm - PADD@, PSUB@: huge pointer +/- long (TCC.EXE private library, 339A:0006).
; Byte-identical to CL.LIB's PADD. In: DX:AX = huge pointer, CX:BX = long. Out: DX:AX normalized.
PADD_TEXT	segment byte public 'CODE'
		assume	cs:PADD_TEXT
		public	PADD@, PSUB@

PADD@		proc	far
		or	cx,cx
		jge	add_pos
		not	bx
		not	cx
		add	bx,1
		adc	cx,0
		jmp	sub_pos
add_pos:	add	ax,bx
		jnc	add_seg
		add	dx,1000h
add_seg:	mov	ch,cl
		mov	cl,4
		shl	ch,cl
		add	dh,ch
		mov	ch,al
		shr	ax,cl
		add	dx,ax
		mov	al,ch
		and	ax,0Fh
		ret
PADD@		endp

PSUB@		proc	far
		or	cx,cx
		jge	sub_pos
		not	bx
		not	cx
		add	bx,1
		adc	cx,0
		jmp	add_pos
sub_pos:	sub	ax,bx
		jnc	sub_seg
		sub	dx,1000h
sub_seg:	mov	bh,cl
		mov	cl,4
		shl	bh,cl
		xor	bl,bl
		sub	dx,bx
		mov	ch,al
		shr	ax,cl
		add	dx,ax
		mov	al,ch
		and	ax,0Fh
		ret
PSUB@		endp

PADD_TEXT	ends
		end
