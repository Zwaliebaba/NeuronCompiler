; setcarry.asm - set_carry (TCC.EXE private library, 33B9:000C): STC; RETF.
; Called from main's INT 23h handler so that its RETF reports "abort" to DOS.
SETCARRY_TEXT	segment byte public 'CODE'
		assume	cs:SETCARRY_TEXT
		public	SET_CARRY

SET_CARRY	proc	far
		stc
		ret
SET_CARRY	endp

SETCARRY_TEXT	ends
		end
