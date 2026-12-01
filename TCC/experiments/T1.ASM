	ifndef	??version
?debug	macro
	endm
	endif
	?debug	S "t1.c"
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
	?debug	C E9FC3C815D0474312E63
_BSS	ends
_TEXT	segment	byte public 'CODE'
;	?debug	L 1
_add	proc	near
	push	bp
	mov	bp,sp
;	?debug	L 1
	mov	ax,word ptr [bp+4]
	add	ax,word ptr [bp+6]
	jmp	short @1
@1:
;	?debug	L 1
	pop	bp
	ret	
_add	endp
_TEXT	ends
	?debug	C E9
_DATA	segment word public 'DATA'
s@	label	byte
_DATA	ends
_TEXT	segment	byte public 'CODE'
_TEXT	ends
	public	_add
	end
