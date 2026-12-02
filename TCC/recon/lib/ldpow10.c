/* ldpow10.c -- scales an 80-bit long double by a power of ten, for TCC's constant folding.
 * Reconstructed from TCC.EXE 3301:000E-3301:0089, data 3420:4B34-3420:4BB7. */

#pragma inline

void __ld_from_ulong(unsigned long value, char *ld);
void __ld_mul(char *a, char *b);
void __ld_div(char *a, char *b);

static unsigned long pow10_small[8] = {     /* 10^0 .. 10^7 */
    1L, 10L, 100L, 1000L, 10000L, 100000L, 1000000L, 10000000L
};

static unsigned pow10_big[10][5] = {        /* 10^8, 10^16, 10^32, ... 10^4096 as long doubles */
    { 0x0000, 0x0000, 0x2000, 0xbebc, 0x4019 },
    { 0x0000, 0x0400, 0xc9bf, 0x8e1b, 0x4034 },
    { 0xb59e, 0x2b70, 0xada8, 0x9dc5, 0x4069 },
    { 0xa6d5, 0xffcf, 0x1f49, 0xc278, 0x40d3 },
    { 0x8ce0, 0x80e9, 0x47c9, 0x93ba, 0x41a8 },
    { 0xde8e, 0x9df9, 0xebfb, 0xaa7e, 0x4351 },
    { 0x91c7, 0xa60e, 0xa0ae, 0xe319, 0x46a3 },
    { 0x0c17, 0x8175, 0x7586, 0xc976, 0x4d48 },
    { 0x5de5, 0xc53d, 0x3b5d, 0x9e8b, 0x5a92 },
    { 0x979b, 0x8a20, 0x5202, 0xc460, 0x7525 }
};

/* ld = ld * 10^n (n is clamped to +-4999). */
void __ld_scale_pow10(int n, char *ld)
{
    char t[10];

    asm mov si, word ptr n
    asm or si, si
    asm jz L0082
    asm jns L0021
    asm neg si
L0021:
    asm cmp si, 1387h
    asm jbe L002a
    asm mov si, 1387h
L002a:
    asm mov bx, 7
    asm and bx, si
    asm shl bx, 1
    asm shl bx, 1
    asm add bx, offset pow10_small
    asm push word ptr [bx+2]
    asm push word ptr [bx]
    asm lea ax, t
    asm push ss
    asm push ax
    asm call far ptr __ld_from_ulong
    asm mov cl, 3
    asm shr si, cl
    asm mov di, offset pow10_big
L004d:
    asm or si, si
    asm jz L0066
    asm shr si, 1
    asm jnc L0061
    asm lea ax, t
    asm push ss
    asm push ax
    asm push ds
    asm push di
    asm call far ptr __ld_mul
L0061:
    asm add di, 0ah
    asm jmp L004d
L0066:
    asm les ax, ld
    asm push es
    asm push ax
    asm lea ax, t
    asm push ss
    asm push ax
    asm cmp word ptr n, 0
    asm jns L007d
    asm call far ptr __ld_div
    asm jmp short L0082
L007d:
    asm call far ptr __ld_mul
L0082:
    ;
}
