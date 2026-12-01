	ifndef	??version
?debug	macro
	endm
	endif
	?debug	S "t2.c"
_TEXT	segment	byte public 'CODE'
DGROUP	group	_DATA,_BSS
	assume	cs:_TEXT,ds:DGROUP,ss:DGROUP
_TEXT	ends
_DATA	segment word public 'DATA'
d@	label	byte
d@w	label	word
_DATA	ends
_BSS	segment word public 'BSS'
b@	label	byte
b@w	label	word
	?debug	C E9733D815D0474322E63
_BSS	ends
_DATA	segment word public 'DATA'
_s	label	word
	db	17
	db	3
	dw	4660
_p	label	word
	db	120
	dw	7
sv	label	word
	dw	5
_str	label	word
	dw	DGROUP:DGROUP:s@
_str2	label	word
	dw	DGROUP:DGROUP:s@+6
_DATA	ends
_BSS	segment word public 'BSS'
	db	2 dup (?)
_BSS	ends
_DATA	segment word public 'DATA'
	dw	9
_DATA	ends
_TEXT	segment	byte public 'CODE'
;	?debug	L 7
_f	proc	near
	push	bp
	mov	bp,sp
;	?debug	L 7
	inc	word ptr DGROUP:b@
;	?debug	L 7
	cmp	word ptr [bp+4],0
	je	@2
;	?debug	L 7
	mov	ax,word ptr DGROUP:d@+13
	add	ax,word ptr DGROUP:b@
	jmp	short @1
@2:
	jmp	short @1
@1:
;	?debug	L 7
	pop	bp
	ret	
_f	endp
;	?debug	L 8
_loop	proc	near
	push	bp
	mov	bp,sp
	push	si
	push	di
;	?debug	L 8
	xor	di,di
;	?debug	L 8
	xor	si,si
	jmp	short @7
@6:
;	?debug	L 8
	add	di,si
@5:
	inc	si
@7:
	cmp	si,word ptr [bp+4]
	jl	@6
@4:
;	?debug	L 8
	mov	ax,di
	jmp	short @3
@3:
;	?debug	L 8
	pop	di
	pop	si
	pop	bp
	ret	
_loop	endp
;	?debug	L 9
_lmul	proc	near
	push	bp
	mov	bp,sp
;	?debug	L 9
	mov	dx,word ptr [bp+6]
	mov	ax,word ptr [bp+4]
	mov	cx,word ptr [bp+10]
	mov	bx,word ptr [bp+8]
	call	far ptr LXMUL@
	jmp	short @8
@8:
;	?debug	L 9
	pop	bp
	ret	
_lmul	endp
;	?debug	L 10
_fd	proc	near
	push	bp
	mov	bp,sp
;	?debug	L 10
	FLD	qword ptr [bp+4]
	FMUL	qword ptr DGROUP:s@+12
	jmp	short @9
@9:
;	?debug	L 10
	pop	bp
	ret	
_fd	endp
;	?debug	L 11
_sw	proc	near
	push	bp
	mov	bp,sp
;	?debug	L 11
	mov	ax,word ptr [bp+4]
	dec	ax
	cmp	ax,3
	ja	@16
	mov	bx,ax
	shl	bx,1
	jmp	word ptr cs:@17[bx]
@17	label	word
	dw	@12
	dw	@13
	dw	@14
	dw	@15
@12:
;	?debug	L 11
	mov	ax,10
	jmp	short @10
@13:
;	?debug	L 11
	mov	ax,20
	jmp	short @10
@14:
;	?debug	L 11
	mov	ax,30
	jmp	short @10
@15:
;	?debug	L 11
	mov	ax,40
	jmp	short @10
@16:
;	?debug	L 11
	xor	ax,ax
	jmp	short @10
@11:
@10:
;	?debug	L 11
	pop	bp
	ret	
_sw	endp
;	?debug	L 12
_sw2	proc	near
	push	bp
	mov	bp,sp
;	?debug	L 12
	mov	ax,word ptr [bp+4]
	cmp	ax,1
	je	@20
	cmp	ax,100
	je	@21
	cmp	ax,1000
	je	@22
	jmp	short @23
@20:
;	?debug	L 12
	mov	ax,10
	jmp	short @18
@21:
;	?debug	L 12
	mov	ax,20
	jmp	short @18
@22:
;	?debug	L 12
	mov	ax,30
	jmp	short @18
@23:
@19:
;	?debug	L 12
	xor	ax,ax
	jmp	short @18
@18:
;	?debug	L 12
	pop	bp
	ret	
_sw2	endp
;	?debug	L 14
_regs	proc	near
;	?debug	L 14
	mov	ax,1
;	?debug	L 14
	cli	
@24:
;	?debug	L 14
	ret	
_regs	endp
;	?debug	L 15
_fcall	proc	far
	push	bp
	mov	bp,sp
;	?debug	L 15
	mov	ax,word ptr [bp+6]
	jmp	short @25
@25:
;	?debug	L 15
	pop	bp
	ret	
_fcall	endp
;	?debug	L 16
PFUN	proc	near
	push	bp
	mov	bp,sp
;	?debug	L 16
	mov	ax,word ptr [bp+6]
	sub	ax,word ptr [bp+4]
	jmp	short @26
@26:
;	?debug	L 16
	pop	bp
	ret	4
PFUN	endp
;	?debug	L 17
_isr	proc	far
	push	ax
	push	bx
	push	cx
	push	dx
	push	es
	push	ds
	push	si
	push	di
	push	bp
	mov	bp,DGROUP
	mov	ds,bp
;	?debug	L 17
	inc	word ptr DGROUP:_g
@27:
;	?debug	L 17
	pop	bp
	pop	di
	pop	si
	pop	ds
	pop	es
	pop	dx
	pop	cx
	pop	bx
	pop	ax
	iret	
_isr	endp
;	?debug	L 18
_callboth	proc	near
;	?debug	L 18
	mov	ax,1
	push	ax
	push	cs
	call	near ptr _fcall
	pop	cx
	push	ax
	mov	ax,2
	push	ax
	mov	ax,3
	push	ax
	call	near ptr PFUN
	mov	dx,ax
	pop	ax
	add	ax,dx
	jmp	short @28
@28:
;	?debug	L 18
	ret	
_callboth	endp
_TEXT	ends
_BSS	segment word public 'BSS'
_g	label	word
	db	2 dup (?)
_BSS	ends
	?debug	C E9
_DATA	segment word public 'DATA'
s@	label	byte
	db	104
	db	101
	db	108
	db	108
	db	111
	db	0
	db	104
	db	101
	db	108
	db	108
	db	111
	db	0
	db	0
	db	0
	db	0
	db	0
	db	0
	db	0
	db	0
	db	64
_DATA	ends
	extrn	LXMUL@:far
_TEXT	segment	byte public 'CODE'
_TEXT	ends
	public	_callboth
	public	_regs
	public	_fcall
	public	_loop
	public	PFUN
	public	_lmul
	public	_str
	public	_isr
	public	_sw
_sv	equ	sv
	public	_s
	public	_p
	public	_fd
	public	_g
	public	_f
	public	_str2
	public	_sw2
	end
