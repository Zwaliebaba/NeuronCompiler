/* memory.c - heap, free list and arena allocators (TCC.EXE code segment 1e7f).
 * Reconstructed from the binary; compiles with TCC 2.0 (through TASM, for the inline asm) to the same code and data bytes. */

#pragma inline

#include "tcc.h"

/* _BSS 3420:4FB6-4FC3, laid out by TCC in identifier-hash order */
ArenaChunk *arena_head;                  /* 4FB6 */
ArenaChunk *arena_cur;                   /* 4FBA */
unsigned arena_left;                     /* 4FBE */
char huge *heap_mark_saved;              /* 4FC0 */

#define MK_FP(seg, ofs) ((void far *)(((unsigned long)(seg) << 16) | (unsigned)(ofs)))   /* as in dos.h */
#define FP_SEG(fp)      ((unsigned)((unsigned long)(void far *)(fp) >> 16))

Block freelist_base = { 0, &freelist_base };
Block *freelist_rover = &freelist_base;
long mem_low_water = 0xfffffL;

long mem_available(void)
{
    return _heaptop - _brklvl;
}

static int near dos_resize_block(unsigned seg)
{
    asm mov es, _psp
    asm mov bx, seg
    asm sub bx, _psp
    asm mov ah, 4ah
    asm int 21h
    asm jc failed
    return 0;
failed:
    return _BX + _psp;
}

static char huge *near alloc_far_block(unsigned size)
{
    char huge *p;
    char huge *old;

    p = _brklvl + size;
    if ((unsigned long)p < (unsigned long)_heapbase)
        fatal(6);
    if ((unsigned long)p > (unsigned long)_heaptop)
        fatal(6);
    old = _brklvl;
    _brklvl = p;
    return old;
}

static void *near freelist_alloc(unsigned size)
{
    Block *p;
    Block *prev;

    prev = freelist_rover;
    for (p = prev->next; ; prev = p, p = p->next) {
        if (p->size >= size) {
            if (p->size <= size + 6)
                prev->next = p->next;
            else {
                p->size -= size;
                p = (Block *)((char *)p + p->size);
                p->size = size;
            }
            freelist_rover = prev;
            return (char *)p + 2;
        }
        if (p == freelist_rover)
            return 0;
    }
}

void release_memory_for_exec(void)
{
    dos_resize_block(FP_SEG(_brklvl) + 1);
}

void reclaim_memory_after_exec(void)
{
    unsigned seg;

    while ((seg = dos_resize_block(FP_SEG(_heaptop))) != 0)
        _heaptop = MK_FP(seg, 0);
}

void heap_mark(void)
{
    heap_mark_saved = _brklvl;
}

void heap_reset_to_mark(void)
{
    _brklvl = heap_mark_saved;
    freelist_rover = &freelist_base;
    freelist_base.next = &freelist_base;
    arena_head = 0;
    arena_cur = 0;
    arena_left = 0;
}

void arena_release_all(void)
{
    ArenaChunk *c;
    ArenaChunk *next;
    long avail;

    avail = _heaptop - _brklvl;
    if (avail < mem_low_water)
        mem_low_water = avail;
    if (arena_cur == 0)
        arena_cur = arena_head;
    else
        for (c = arena_head; c != 0; c = next) {
            next = c->next;
            c->next = arena_cur;
            arena_cur = c;
        }
    arena_head = 0;
    arena_left = 0;
}

void *arena_alloc(int size)
{
    char *p;
    ArenaChunk *c;

    size++;
    size &= ~1;
    if (size > arena_left) {
        if (arena_cur != 0) {
            c = arena_cur;
            arena_cur = c->next;
        } else
            c = xalloc(0x400);
        c->next = arena_head;
        arena_head = c;
        arena_left = 0x3fc;
    }
    p = &arena_head->data[0x3fc - arena_left];
    arena_left -= size;
    return p;
}

void *xalloc(int size)
{
    Block *p;

    size++;
    size &= ~1;
    for (;;) {
        if (_heaptop - _brklvl >= (unsigned)size) {
            p = (Block *)_brklvl;
            _brklvl += (unsigned)size;
            return p;
        }
        p = freelist_alloc(size);
        if (p != 0)
            return (char *)p - 2;
        if (arena_cur != 0) {
            p = (Block *)arena_cur;
            arena_cur = arena_cur->next;
            p->size = 0x400;
            mem_free(&p->next);
        } else
            fatal(6);
    }
}

void *mem_alloc(unsigned size)
{
    unsigned *q;
    void *p;

    if (size < 4)
        size = 4;
    size += 3;
    size &= ~1;
    p = freelist_alloc(size);
    if (p != 0)
        return p;
    q = xalloc(size);
    *q = size;
    return q + 1;
}

void mem_free(void *ptr)
{
    Block *p;
    Block *q;

    p = (Block *)((char *)ptr - 2);
    for (q = freelist_rover; !((unsigned long)p > (unsigned long)q && (unsigned long)p < (unsigned long)q->next); q = q->next)
        if ((unsigned long)q >= (unsigned long)q->next && ((unsigned long)p > (unsigned long)q || (unsigned long)p < (unsigned long)q->next))
            break;
    if ((Block *)((char *)p + p->size) == q->next) {
        p->size += q->next->size;
        p->next = q->next->next;
    } else
        p->next = q->next;
    if ((Block *)((char *)q + q->size) == p) {
        q->size += p->size;
        q->next = p->next;
        p = q;
    } else
        q->next = p;
    if ((char *)p + p->size == (char *)_brklvl) {
        for (q = p; q->next != p; q = q->next)
            ;
        q->next = p->next;
        _brklvl = (char huge *)p;
    }
    freelist_rover = q;
}
