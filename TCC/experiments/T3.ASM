	ifndef	??version
?debug	macro
	endm
	endif
	?debug	S "t3.c"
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
	?debug	C E9973D815D0474332E63
	?debug	C E9913D815D09494E435C6864722E68
_BSS	ends
_DATA	segment word public 'DATA'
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
_DATA	ends
_TEXT	segment	byte public 'CODE'
;	?debug	L 9
_self	proc	near
;	?debug	L 9
	mov	ax,word ptr DGROUP:_y
	inc	ax
	jmp	short @1
@1:
;	?debug	L 9
	ret	
_self	endp
_TEXT	ends
_DATA	segment word public 'DATA'
_v	label	word
	dw	51
_l2	label	word
	dw	100
_small	label	word
	dw	1
_s1	label	word
	dw	DGROUP:DGROUP:s@
_s2	label	word
	dw	DGROUP:DGROUP:s@+5
_DATA	ends
_BSS	segment word public 'BSS'
_fp	label	dword
	db	4 dup (?)
_BSS	ends
	?debug	C E9
_DATA	segment word public 'DATA'
s@	label	byte
	db	115
	db	97
	db	109
	db	101
	db	0
	db	115
	db	97
	db	109
	db	101
	db	0
_DATA	ends
_TEXT	segment	byte public 'CODE'
_TEXT	ends
	public	_small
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