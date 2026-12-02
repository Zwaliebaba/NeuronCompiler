/* write.c - _write (TCC.EXE private library, 33E7:0007). Pascal; inline asm. */
#pragma inline
extern int cdecl errno;

int _write(int handle, void *buf, unsigned len)
{
    _CX = len;
    _BX = handle;
    _AH = 0x40;
    asm push ds
    asm lds dx, buf
    asm int 21h
    asm pop ds
    asm jc err
    return _AX;
err:
    errno = _AX;
    return -1;
}
