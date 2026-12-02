/* strlit.c - reuse of identical string literals (TCC.EXE code segment 207b).
 * Reconstructed from the binary; compiles with TCC 2.0 (through TASM, for the inline asm) to the same code bytes. */

#pragma inline

#include "tcc.h"

/* The newest string literal occupies the string segment from offset start to its end (segment_lens[SEG_STRING]).
 * If the same bytes already occur earlier in the segment, the new copy is dropped and the earlier offset is
 * returned; otherwise start is returned. Only a string that does not cross a 1K block boundary is looked up. */
int merge_string_literal(int start)
{
    unsigned len;
    int i;
    DataBlock *chunk;
    DataBlock *blk;
    char *dst;

    len = segment_lens[SEG_STRING] - start;
    dst = seg_cur_block[SEG_STRING]->data + (start & 0x3ff);
    i = segment_lens[SEG_STRING] - 1;
    if (start >= len && (i & 0xfc00) == (start & 0xfc00)) {
        chunk = seg_first_blk[SEG_STRING];
        asm push ds
        asm cld
        i = 0;
next_offset:
        if (start - len >= i) {
            blk = chunk;
            asm mov cx, i
            asm and cx, 3ffh
            asm push si
            asm push di
            asm lds si, blk
            asm add si, 0ch
            asm add si, cx
            asm les di, dst
            asm mov dx, len
compare:
            asm cmpsb
            asm jnz differ
            asm dec dx
            asm or dx, dx
            asm jnz next_byte
            asm pop di
            asm pop si
            asm pop ds
            segment_lens[SEG_STRING] = start;
            seg_cur_block[SEG_STRING]->used = start & 0x3ff;
            return i;
next_byte:
            asm inc cx
            asm cmp cx, 400h
            asm jc compare
            asm xor cx, cx
            blk = blk->next;
            asm lds si, blk
            asm add si, 0ch
            asm jmp compare
differ:
            asm pop di
            asm pop si
            i++;
            if ((i & 0x3ff) == 0)
                chunk = chunk->next;
            goto next_offset;
        }
        asm pop ds
    }
    return start;
}
