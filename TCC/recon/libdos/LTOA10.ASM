; ltoa10.asm - decimal conversion of longs, ints and unsigneds (TCC.EXE private library, 3411:000D-00EE).
; Hand-written assembly. The far entries are Pascal: (value, buf), callee pops.
; Register interface of the near helpers:
;   __LDIV10   DX:AX / 10 -> quotient DX:AX, remainder SI (DI, BX, CX destroyed)
;   __ULTOA10  writes unsigned DX:AX in decimal to ES:DI, NUL-terminated (BP destroyed)
;   __LTOA10   the same for a signed DX:AX
LTOA10_TEXT	segment byte public 'CODE'
		assume	cs:LTOA10_TEXT

		public	__LDIV10, __ULTOA10, __LTOA10
		public	__ULTOA10_FAR, __LTOA10_FAR, __UTOA10_FAR, __ITOA10_FAR

__LDIV10	proc	near
		xor	si,si
		xor	di,di
		mov	bx,10
		cmp	dx,bx
		jae	ld_long
		div	bx
		xchg	si,dx
		jmp	short ld_done
ld_long:	mov	cx,32
ld_loop:	shl	ax,1
		rcl	dx,1
		rcl	si,1
		rcl	di,1
		test	di,di
		jnz	ld_sub
		cmp	si,bx
		jb	ld_next
ld_sub:		sub	si,bx
		sbb	di,0
		inc	ax
ld_next:	loop	ld_loop
ld_done:	ret
__LDIV10	endp

__ULTOA10	proc	near
		mov	byte ptr es:[di],0
		xor	bp,bp
ul_loop:	mov	bx,ax
		or	bx,dx
		jz	ul_end
		push	di
		call	__LDIV10
		pop	di
		mov	bx,si
		add	bl,'0'
		mov	es:[di],bx
		inc	di
		inc	bp
		jmp	ul_loop
ul_end:		or	bp,bp
		jnz	ul_rev
		mov	word ptr es:[di],'0'
		inc	di
		inc	bp
ul_rev:		mov	bx,bp
		sub	di,bx
		dec	bx
ul_swap:	jle	ul_done
		mov	al,es:[di]
		mov	ah,es:[bx+di]
		mov	es:[di],ah
		mov	es:[bx+di],al
		inc	di
		dec	bx
		dec	bx
		jmp	ul_swap
ul_done:	ret
__ULTOA10	endp

__LTOA10	proc	near
		or	dx,dx
		jns	lt_pos
		mov	byte ptr es:[di],'-'
		inc	di
		not	dx
		not	ax
		add	ax,1
		adc	dx,0
lt_pos:		jmp	__ULTOA10
__LTOA10	endp

__ULTOA10_FAR	proc	far
		push	bp
		mov	bp,sp
		push	si
		push	di
		push	ds
		les	ax,[bp+10]
		mov	dx,es
		les	di,[bp+6]
		call	__ULTOA10
		pop	ds
		pop	di
		pop	si
		pop	bp
		ret	8
__ULTOA10_FAR	endp

__LTOA10_FAR	proc	far
		push	bp
		mov	bp,sp
		push	si
		push	di
		push	ds
		les	ax,[bp+10]
		mov	dx,es
		les	di,[bp+6]
		call	__LTOA10
		pop	ds
		pop	di
		pop	si
		pop	bp
		ret	8
__LTOA10_FAR	endp

__UTOA10_FAR	proc	far
		push	bp
		mov	bp,sp
		push	si
		push	di
		push	ds
		xor	dx,dx
		les	di,[bp+6]
		mov	ax,[bp+10]
		call	__ULTOA10
		pop	ds
		pop	di
		pop	si
		pop	bp
		ret	6
__UTOA10_FAR	endp

__ITOA10_FAR	proc	far
		push	bp
		mov	bp,sp
		push	si
		push	di
		push	ds
		les	di,[bp+6]
		mov	ax,[bp+10]
		cwd
		call	__LTOA10
		pop	ds
		pop	di
		pop	si
		pop	bp
		ret	6
__ITOA10_FAR	endp

LTOA10_TEXT	ends
		end
