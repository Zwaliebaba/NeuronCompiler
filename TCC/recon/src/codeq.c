/* codeq.c - the per-function code queue (TCC.EXE code segment 22e4).
 * Code bytes collect in the ring buffer work_buf; jumps, labels and markers are queued as CodeItems
 * between them, so that each jump can be resolved short or long (or deleted) before it is emitted.
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

unsigned pending_code_size = 0, queue_min_size = 0, queue_max_size = 0; /* _DATA 2E44 */

/* _BSS 3420:500E-5011, laid out by TCC in identifier-hash order */
char near *code_flush_ptr;               /* 500E */
char near *code_chunk_pos;               /* 5010 */

static CodeItem *near code_new_item(int kind, int min_size, int max_size);
static int near label_in_short_range(Label *label);
static int near delete_jumps_to_label(Label *label);

void code_flush_all(void)
{
    while (code_head != 0) {
        queue_max_size = queue_min_size = 500;
        code_resolve_and_emit();
    }
    queue_min_size = 0;
    queue_max_size = 0;
    code_chunk_pos = code_ptr = work_buf + 1;
    code_flush_ptr = work_buf;
}

static CodeItem *near code_new_item(int kind, int min_size, int max_size)
{
    CodeItem *item;

    if (code_free != 0) {
        item = code_free;
        code_free = item->next;
    } else
        item = xalloc(sizeof(CodeItem));
    if (code_head == 0)
        code_head = item;
    else
        codeq_end->next = item;
    item->prev = codeq_end;
    item->next = 0;
    item->kind = kind;
    item->min_size = min_size;
    item->max_size = max_size;
    item->nbytes = 0;
    codeq_end = item;
    queue_min_size += min_size;
    queue_max_size += max_size;
    return item;
}

void code_jump(Label *label)
{
    code_flush_bytes();
    code_new_item(1, 0, 3)->u.label = label;
    code_resolve_and_emit();
}

void code_label(Label *label)
{
    CodeItem *item;

    regtrack_reset();
    code_flush_bytes();
    item = codeq_end;
    if (item != 0 && item->kind == 8 && item->max_size == 0)
        item = item->prev;
    while (item != 0 && item->kind == 9)
        item = item->prev;
    if (item != 0 && item->kind == 1) {
        item->min_size = 2;
        queue_min_size += 2;
    }
    item = code_new_item(2, 0, 0);
    item->u.label = label;
    code_resolve_and_emit();
}

void code_cond_jump(Label *label, int cond)
{
    CodeItem *item;

    item = code_new_item(3, 2, 5);
    item->u.label = label;
    item->sub = cond;
}

void code_flush_bytes(void)
{
    CodeItem *item;

    if (codequeued != 0) {
        item = code_new_item(8, pending_code_size, pending_code_size);
        item->u.bytes = code_chunk_pos;
        item->nbytes = codequeued;
        pending_code_size = 0;
        codequeued = 0;
        code_chunk_pos = code_ptr;
    }
}

void code_resolve_and_emit(void)
{
    CodeItem *item;

    while (code_head != 0) {
        item = code_head;
        switch (item->kind) {
        case 1:
            if (codeq_end->kind == 2 && item->u.label == codeq_end->u.label) {
                if (queue_max_size < 0x82) {
                    item->kind = 6;
                    queue_max_size += item->min_size - item->max_size;
                    item->max_size = item->min_size;
                } else {
                    if (queue_min_size <= 0x7f)
                        return;
                    item->kind = 7;
                    queue_min_size += item->max_size - item->min_size;
                    item->min_size = item->max_size;
                }
            }
            if (queue_min_size <= 0x103)
                return;
            if (label_in_short_range(item->u.label)) {
                item->kind = 6;
                queue_max_size += item->min_size - item->max_size;
                item->max_size = item->min_size;
            } else {
                item->kind = 7;
                queue_min_size += item->max_size - item->min_size;
                item->min_size = item->max_size;
            }
            break;
        case 3:
            if (codeq_end->kind == 2 && item->u.label == codeq_end->u.label) {
                if (queue_max_size < 0x82) {
                    item->kind = 4;
                    queue_max_size += item->min_size - item->max_size;
                    item->max_size = item->min_size;
                } else {
                    if (queue_min_size <= 0x7f)
                        return;
                    item->kind = 5;
                    queue_min_size += item->max_size - item->min_size;
                    item->min_size = item->max_size;
                }
            }
            if (queue_min_size <= 0x103)
                return;
            if (label_in_short_range(item->u.label)) {
                item->kind = 4;
                queue_max_size += item->min_size - item->max_size;
                item->max_size = item->min_size;
            } else {
                item->kind = 5;
                queue_min_size += item->max_size - item->min_size;
                item->min_size = item->max_size;
            }
            break;
        case 2:
            if (queue_min_size < 0x103)
                return;
            delete_jumps_to_label(item->u.label);
        case 8:
            code_flush_ptr += item->nbytes;
            if (code_flush_ptr >= work_buf + sizeof(work_buf))
                code_flush_ptr -= sizeof(work_buf);
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
            backend.emit_code_item(item);
            code_head = item->next;
            item->next = code_free;
            code_free = item;
            queue_min_size -= item->min_size;
            queue_max_size -= item->max_size;
        }
    }
    codeq_end = 0;
}

/* 1 if label is defined less than 127 bytes ahead in the queue. */
static int near label_in_short_range(Label *label)
{
    int size;
    CodeItem *item;

    size = 0;
    for (item = code_head->next; item != 0 && size < 0x7f; item = item->next) {
        if (item->kind == 2 && item->u.label == label)
            return 1;
        size += item->max_size;
    }
    return 0;
}

/* Makes the jumps to label that are near enough short; returns 1 if there were any. */
static int near delete_jumps_to_label(Label *label)
{
    int found, size;
    CodeItem *item;

    size = found = 0;
    for (item = code_head->next; item != 0 && size < 0x7f; item = item->next) {
        if (item->kind == 1 && item->u.label == label) {
            item->kind = 6;
            found = 1;
            queue_max_size -= 1;
            item->max_size = item->min_size;
        } else if (item->kind == 3 && item->u.label == label) {
            item->kind = 4;
            found = 1;
            queue_max_size -= 3;
            item->max_size = item->min_size;
        }
        size += item->max_size;
    }
    return found;
}

void code_byte(unsigned char b)
{
    if (code_ptr == code_flush_ptr) {
        code_flush_bytes();
        code_flush_all();
    }
    *code_ptr++ = b;
    if (code_ptr >= work_buf + sizeof(work_buf))
        code_ptr = work_buf;
    codequeued++;
}

void code_line_marker(int file, int line)
{
    CodeItem *item;

    if (file != 0 && (opt_line_numbers || opt_debug_info || opt_asm_output)) {
        code_flush_bytes();
        item = code_new_item(9, 0, 0);
        item->u.pos.file = file;
        item->u.pos.line = line;
        item->sub = 0x0c;
        code_resolve_and_emit();
    }
}

void code_marker(int sub, char *arg)
{
    CodeItem *item;

    code_flush_bytes();
    item = code_new_item(9, 0, 0);
    item->u.arg = arg;
    item->sub = sub;
    code_resolve_and_emit();
}

void code_marker_d(void *a1)
{
    code_marker(0x0d, a1);
}

void code_marker_e(void *a1)
{
    code_marker(0x0e, a1);
}
