; scopy.asm - SCOPY@, struct copy (TCC.EXE private library, 33A4:0006).
; Hand-written. Older than CL.LIB's SCOPY (which copies words): this one copies CX bytes,
; backwards when the source lies above the destination. Far, callee pops (dest, src).
SCOPY_TEXT	segment byte public 'CODE'
		assume	cs:SCOPY_TEXT
		public	SCOPY@

SCOPY@		proc	far
		push	bp
		mov	bp,sp
		push	si
		push	di
		push	ds
		lds	si,[bp+6]
		les	di,[bp+10]
		mov	ax,ds
		mov	dx,es
		cmp	ax,dx
		ja	backward
		cmp	si,di
		ja	backward
		cld
copy:		rep	movsb
		pop	ds
		pop	di
		pop	si
		pop	bp
		ret	8
backward:	add	si,cx
		add	di,cx
		dec	si
		dec	di
		std
		jmp	copy
SCOPY@		endp

SCOPY_TEXT	ends
		end
