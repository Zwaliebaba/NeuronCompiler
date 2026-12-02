	ifndef	??version
?debug	macro
	endm
	endif
	?debug	S "extra.c"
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
	?debug	C E910A1825D0765787472612E63
	?debug	C E910A1825D06646566732E68
_BSS	ends
_DATA	segment word public 'DATA'
_values	label	word
	dw	1
	dw	2
	dw	3
_pi	label	qword
	db	24
	db	45
	db	68
	db	84
	db	251
	db	33
	db	9
	db	64
_half	label	dword
	db	0
	db	0
	db	0
	db	63
_DATA	ends
_TEXT	segment	byte public 'CODE'
;	?debug	L 5
_choose	proc	near
	push	bp
	mov	bp,sp
;	?debug	L 5
	cmp	word ptr [bp+4],0
	jle	@2
;	?debug	L 5
	mov	ax,word ptr [bp+4]
	inc	ax
	jmp	short @1
@2:
;	?debug	L 5
	mov	ax,-1
	jmp	short @1
@1:
;	?debug	L 5
	pop	bp
	ret	
_choose	endp
_TEXT	ends
	?debug	C E9
_DATA	segment word public 'DATA'
s@	label	byte
_DATA	ends
_TEXT	segment	byte public 'CODE'
_TEXT	ends
	public	_values
	public	_choose
	public	_half
	public	_pi
	end
