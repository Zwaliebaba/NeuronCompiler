	ifndef	??version
?debug	macro
	endm
	endif
	?debug	S "t4.c"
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
	?debug	C E9A93D815D0474342E63
_BSS	ends
_TEXT	segment	byte public 'CODE'
;	?debug	L 31
_big	proc	near
	push	bp
	mov	bp,sp
	push	si
	mov	si,word ptr [bp+4]
;	?debug	L 32
	cmp	si,5
	jg	@3
	jmp	@2
@3:
;	?debug	L 33
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g0
	mov	si,ax
;	?debug	L 34
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g1
	mov	si,ax
;	?debug	L 35
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g2
	mov	si,ax
;	?debug	L 36
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g3
	mov	si,ax
;	?debug	L 37
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g4
	mov	si,ax
;	?debug	L 38
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g5
	mov	si,ax
;	?debug	L 39
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g6
	mov	si,ax
;	?debug	L 40
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g7
	mov	si,ax
;	?debug	L 41
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g8
	mov	si,ax
;	?debug	L 42
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g9
	mov	si,ax
;	?debug	L 43
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g10
	mov	si,ax
;	?debug	L 44
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g11
	mov	si,ax
;	?debug	L 45
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g12
	mov	si,ax
;	?debug	L 46
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g13
	mov	si,ax
;	?debug	L 47
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g14
	mov	si,ax
;	?debug	L 48
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g15
	mov	si,ax
;	?debug	L 49
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g16
	mov	si,ax
;	?debug	L 50
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g17
	mov	si,ax
;	?debug	L 51
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g18
	mov	si,ax
;	?debug	L 52
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g19
	mov	si,ax
;	?debug	L 53
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g20
	mov	si,ax
;	?debug	L 54
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g21
	mov	si,ax
;	?debug	L 55
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g22
	mov	si,ax
;	?debug	L 56
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g23
	mov	si,ax
;	?debug	L 57
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g24
	mov	si,ax
;	?debug	L 58
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g25
	mov	si,ax
;	?debug	L 59
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g26
	mov	si,ax
;	?debug	L 60
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g27
	mov	si,ax
;	?debug	L 61
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g28
	mov	si,ax
;	?debug	L 62
	mov	ax,si
	mov	dx,3
	mul	dx
	add	ax,word ptr DGROUP:_g29
	mov	si,ax
@2:
;	?debug	L 64
	mov	ax,si
	jmp	short @1
@1:
;	?debug	L 65
	pop	si
	pop	bp
	ret	
_big	endp
;	?debug	L 66
_small	proc	near
	push	bp
	mov	bp,sp
	push	si
	mov	si,word ptr [bp+4]
;	?debug	L 67
	cmp	si,5
	jle	@5
;	?debug	L 68
	mov	ax,si
	mov	dx,3
	mul	dx
	mov	si,ax
@5:
;	?debug	L 70
	mov	ax,si
	jmp	short @4
@4:
;	?debug	L 71
	pop	si
	pop	bp
	ret	
_small	endp
_TEXT	ends
_BSS	segment word public 'BSS'
_g0	label	word
	db	2 dup (?)
_g1	label	word
	db	2 dup (?)
_g2	label	word
	db	2 dup (?)
_g3	label	word
	db	2 dup (?)
_g4	label	word
	db	2 dup (?)
_g5	label	word
	db	2 dup (?)
_g6	label	word
	db	2 dup (?)
_g7	label	word
	db	2 dup (?)
_g8	label	word
	db	2 dup (?)
_g10	label	word
	db	2 dup (?)
_g20	label	word
	db	2 dup (?)
_g9	label	word
	db	2 dup (?)
_g11	label	word
	db	2 dup (?)
_g21	label	word
	db	2 dup (?)
_g12	label	word
	db	2 dup (?)
_g22	label	word
	db	2 dup (?)
_g13	label	word
	db	2 dup (?)
_g23	label	word
	db	2 dup (?)
_g14	label	word
	db	2 dup (?)
_g24	label	word
	db	2 dup (?)
_g15	label	word
	db	2 dup (?)
_g25	label	word
	db	2 dup (?)
_g16	label	word
	db	2 dup (?)
_g26	label	word
	db	2 dup (?)
_g17	label	word
	db	2 dup (?)
_g27	label	word
	db	2 dup (?)
_g18	label	word
	db	2 dup (?)
_g28	label	word
	db	2 dup (?)
_g19	label	word
	db	2 dup (?)
_g29	label	word
	db	2 dup (?)
_BSS	ends
	?debug	C E9
_DATA	segment word public 'DATA'
s@	label	byte
_DATA	ends
_TEXT	segment	byte public 'CODE'
_TEXT	ends
	public	_small
	public	_big
	public	_g29
	public	_g19
	public	_g28
	public	_g18
	public	_g27
	public	_g17
	public	_g26
	public	_g16
	public	_g25
	public	_g15
	public	_g24
	public	_g14
	public	_g23
	public	_g13
	public	_g22
	public	_g12
	public	_g21
	public	_g11
	public	_g9
	public	_g20
	public	_g10
	public	_g8
	public	_g7
	public	_g6
	public	_g5
	public	_g4
	public	_g3
	public	_g2
	public	_g1
	public	_g0
	end
