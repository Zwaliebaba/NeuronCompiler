	ifndef	??version
?debug	macro
	endm
	endif
	?debug	S "t3.c"
T3_TEXT	segment	byte public 'CODE'
	assume	cs:T3_TEXT,ds:T3_DATA
T3_TEXT	ends
T3_DATA	segment word public 'DATA'
d@	label	byte
d@w	label	word
b@	label	byte
b@w	label	word
	?debug	C E9973D815D0474332E63
	?debug	C E9913D815D09494E435C6864722E68
_y	label	word
	dw	3
_d	label	byte
	db	68
	db	101
	db	99
	db	32
	db	48
	db	49
	db	32
	db	50
	db	48
	db	50
	db	54
	db	0
_t	label	byte
	db	48
	db	55
	db	58
	db	52
	db	52
	db	58
	db	52
	db	57
	db	0
_f	label	byte
	db	116
	db	51
	db	46
	db	99
	db	0
_l	label	word
	dw	8
T3_DATA	ends
T3_TEXT	segment	byte public 'CODE'
;	?debug	L 9
_self	proc	far
	push	ds
	mov	ax,T3_DATA
	mov	ds,ax
;	?debug	L 9
	mov	ax,word ptr _y
	inc	ax
	jmp	short @1
@1:
;	?debug	L 9
	pop	ds
	ret	
_self	endp
T3_TEXT	ends
T3_DATA	segment word public 'DATA'
_v	label	word
	dw	51
_l2	label	word
	dw	100
_is_huge	label	word
	dw	1
_s1	label	dword
	dd	s@
_s2	label	dword
	dd	s@
_fp	label	dword
	db	4 dup (0)
T3_DATA	ends
	?debug	C E9
T3_DATA	segment word public 'DATA'
s@	label	byte
	db	115
	db	97
	db	109
	db	101
	db	0
T3_DATA	ends
T3_TEXT	segment	byte public 'CODE'
T3_TEXT	ends
	public	_is_huge
	public	_self
	public	_y
	public	_v
	public	_fp
	public	_t
	public	_l
	public	_f
	public	_d
	public	_s2
	public	_s1
	public	_l2
	end
