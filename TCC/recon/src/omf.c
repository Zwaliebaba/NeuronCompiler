/* omf.c - the Intel OMF object file writer: THEADR, COMENT, LNAMES, SEGDEF, GRPDEF, EXTDEF, PUBDEF,
 * LEDATA, FIXUPP, LINNUM and MODEND records, and Borland's debug-information comments
 * (TCC.EXE code segment 1891). Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:4F0E-4F1B, laid out by TCC in identifier-hash order */
char near *omf_rec_ptr;                  /* 4F0E */
unsigned omf_checksum;                   /* 4F10 */
char unused_4f12_s[4];                   /* 4F12: unreferenced */
struct OmfSource *omf_last_source;       /* 4F16 */
char unused_4f1a_x[2];                   /* 4F1A: unreferenced */

/* Segment and group indices, by SEG_*: [0] is unused. */
OmfSegGroup omf_seg_groups[5] = {
    { 0, 0, 0, 0, 0 },
    { &code_grp, 1, 0, 0, 0 },
    { &data_grp, 2, 0, 0, 0 },
    { 0, 2, 0, 0, 0 },
    { &bss_group_name, 3, 0, 0, 0 },
};

unsigned char modend_record[6] = { 0x8a, 2, 0, 0, 0, 0 };

OmfSegdefRec segdef_records[3] = {
    { 0x98, 7, 0x28, 0, 2, 3, 1, 0 },
    { 0x98, 7, 0x48, 0, 4, 5, 1, 0 },
    { 0x98, 7, 0x48, 0, 6, 7, 1, 0 },
};

/* Borland debug register numbers, by Reg - 1 (R_AX .. R_SP). */
char reg_debug_code[25] = {
    0x00, 0x02, 0x03, 0x01, 0x06, 0x07, 0x00, 0x00, 0x00, 0x10, 0x13, 0x11, 0x12,
    0x08, 0x0b, 0x09, 0x0a, 0x0c, 0x0f, 0x0d, 0x0e, 0x00, 0x00, 0x05, 0x04,
};

/* FIXUPP locat byte (high bits), by fixup kind. */
unsigned char fixup_locat[12] = {
    0x00, 0xc4, 0xc4, 0x00, 0xc8, 0x00, 0x84, 0xcc, 0xcc, 0xc8, 0xc8, 0xc4,
};

static void near omf_write_line_records(void);
static DataBlock *near omf_new_data_block(void);
static void near omf_write_symbol_debug(Symbol *sym);
static void near omf_write_type_debug(Type *t);
static void near omf_write_member_types(Tag *tag);
static void near omf_write_struct_debug(Tag *tag, int kind);
static void near omf_write_comment_e7(void);
static void near omf_write_segment_data(int seg);
static void near omf_flush_record(char type);
static void near omf_encode_fixup(DataBlock *b, DataFixup *f);
static void near omf_put_index(unsigned v);
static void near omf_put_name(char *name);
static void near omf_put_symbol_name(Symbol *sym);
static void near omf_put_word(unsigned w);
static void near omf_begin_record(char type, unsigned len);
static void near omf_out_byte(unsigned char c);
static void near omf_end_record(void);
static void near omf_write_raw_record(unsigned char *rec);

int omf_note_source_open(char *name)
{
    OmfSource *os;

    if (omf_src_list == 0) {
        omf_src_list = xalloc(26);
        os = omf_src_list;
    } else {
        os = xalloc(26);
        omf_last_source->next = os;
    }
    omf_last_source = os;
    os->next = 0;
    os->name = name;
    os->lines_head = 0;
    os->nlines = 0;
    os->lines_tail = 0;
    os->alias = 0;
    omf_srccnt++;
    os->index = omf_srccnt;
    os->written = 0;
    return os->index;
}

int omf_note_source_close(int index)
{
    OmfSource *p;
    OmfSource *os;

    for (p = omf_src_list; p != 0; p = p->next)
        if (p->index == index)
            break;
    if (p == 0)
        return 0;
    os = xalloc(26);
    omf_last_source->next = os;
    omf_last_source = os;
    os->next = 0;
    os->name = p->name;
    while (p->alias != 0)
        p = p->alias;
    os->alias = p;
    os->lines_head = 0;
    os->nlines = 0;
    os->lines_tail = 0;
    omf_srccnt++;
    os->index = omf_srccnt;
    os->written = 0;
    return os->index;
}

void omf_add_line_number(int file, int line)
{
    OmfLine *ln;
    int offset;
    OmfSource *os;
    DataBlock *b;

    for (os = omf_src_list; os != 0; os = os->next)
        if (os->index == file)
            break;
    if (os == 0)
        return;
    if (seg_first_blk[cur_segment] == 0)
        b = omf_new_data_block();
    else
        b = seg_cur_block[cur_segment];
    offset = b->used + b->start;
    if (os->lines_tail != 0) {
        if (os->lines_tail->line == line)
            return;
        if (os->lines_tail->line > line)
            for (ln = os->lines_head; ln != 0; ln = ln->next)
                if (ln->line == line)
                    return;
    }
    ln = xalloc(8);
    ln->next = 0;
    if (os->lines_tail != 0)
        os->lines_tail->next = ln;
    else
        os->lines_head = ln;
    os->lines_tail = ln;
    os->nlines++;
    ln->line = line;
    ln->offset = offset;
}

OmfSource *omf_find_source(int index)
{
    OmfSource *os;

    for (os = omf_src_list; os != 0; os = os->next)
        if (os->index == index)
            break;
    return os;
}

void omf_write_file_info(OmfSource *os)
{
    long stamp;
    OmfSource *p;
    unsigned last = 0;

    omf_rec_ptr = work_buf;
    omf_put_word(0xe800);
    if (os->alias != 0)
        os = os->alias;
    if (os->written == 0) {
        *omf_rec_ptr++ = 0;
        omf_put_name(os->name);
        stamp = get_file_timestamp(os->name);
        *omf_rec_ptr++ = ((char *)&stamp)[0];
        *omf_rec_ptr++ = ((char *)&stamp)[1];
        *omf_rec_ptr++ = ((char *)&stamp)[2];
        *omf_rec_ptr++ = ((char *)&stamp)[3];
        for (p = omf_src_list; p != 0; p = p->next)
            if (p->written > last)
                last = p->written;
        os->written = last + 1;
    } else
        omf_put_index(os->written);
    omf_flush_record(0x88);
}

static void near omf_write_line_records(void)
{
    OmfLine *ln;
    OmfSource *os;
    int n;

    n = 0;
    omf_srccnt = 0;
    for (os = omf_src_list; os != 0; os = os->next) {
        if (os->nlines != 0)
            n = 1;
        os->index = 0;
    }
    if (n == 0 && omf_src_list != 0) {
        omf_write_file_info(omf_src_list);
        return;
    }
    for (os = omf_src_list; os != 0; os = os->next) {
        if (os->nlines == 0)
            continue;
        omf_write_file_info(os);
        n = 0;
        omf_rec_ptr = work_buf;
        *omf_rec_ptr++ = omf_seg_groups[SEG_CODE].grpdef;
        *omf_rec_ptr++ = 1;
        for (ln = os->lines_head; ln != 0; ln = ln->next, n++) {
            if (n >= 1000) {
                omf_flush_record(0x94);
                omf_rec_ptr = work_buf;
                *omf_rec_ptr++ = omf_seg_groups[SEG_CODE].grpdef;
                *omf_rec_ptr++ = 1;
                n = 0;
            }
            omf_put_word(ln->line);
            omf_put_word(ln->offset);
        }
        omf_flush_record(0x94);
    }
}

static DataBlock *near omf_new_data_block(void)
{
    DataBlock *b;

    b = xalloc(sizeof(DataBlock));
    setmem(b, (char *)b->data - (char *)b, 0);
    b->start = segment_lens[cur_segment];
    b->next = 0;
    if (seg_first_blk[cur_segment] != 0)
        seg_cur_block[cur_segment]->next = b;
    else
        seg_first_blk[cur_segment] = b;
    seg_cur_block[cur_segment] = b;
    return b;
}

void omf_dump_blocks_as_db(void)
{
    DataBlock *b;
    unsigned i;

    for (b = seg_first_blk[SEG_STRING]; b != 0; b = b->next)
        for (i = 0; i < b->used; i++)
            asm_write_db_byte(b->data[i]);
}

void omf_add_fixup_entry(int kind, Node *target)
{
    DataFixup *f;
    DataBlock *b;

    if (seg_first_blk[cur_segment] == 0)
        b = omf_new_data_block();
    else
        b = seg_cur_block[cur_segment];
    if (kind == 7) {
        if (b->used > 0x3fc)
            b = omf_new_data_block();
    } else if (b->used > 0x3fe)
        b = omf_new_data_block();
    f = xalloc(sizeof(DataFixup));
    f->kind = kind;
    f->offset = b->used;
    f->target = target;
    f->next = b->fixups;
    b->fixups = f;
}

void obj_slot00_begin_proc(void)
{
    if (opt_debug_info)
        omf_write_comment_e7();
}

void obj_write_header(char *name)
{
    int lname;
    int i, j;

    omf_rec_ptr = work_buf;
    omf_put_name(name);
    omf_flush_record(0x80);
    omf_rec_ptr = work_buf;
    omf_put_word(0);
    omf_put_name("TC86 Borland Turbo C 2.0 ");
    omf_flush_record(0x88);
    lname = 6;
    if (bss_split) {
        lname = 8;
        omf_seg_groups[SEG_BSS].segdef = 3;
    } else {
        omf_seg_groups[SEG_BSS].segdef = 2;
        bss_group_name = 0;
    }
    omf_seg_groups[SEG_CODE].grpdef = 0;
    omf_seg_groups[SEG_DATA].grpdef = 0;
    omf_seg_groups[SEG_BSS].grpdef = 0;
    if (code_grp != 0) {
        omf_seg_groups[SEG_CODE].grp_lname = lname;
        lname++;
        omf_seg_groups[SEG_CODE].in_group = 1;
    } else
        omf_seg_groups[SEG_CODE].in_group = 0;
    if (data_grp != 0) {
        omf_seg_groups[SEG_DATA].grp_lname = lname;
        lname++;
        omf_seg_groups[SEG_DATA].in_group = 1;
    } else
        omf_seg_groups[SEG_DATA].in_group = 0;
    if (bss_group_name != 0) {
        omf_seg_groups[SEG_BSS].grp_lname = lname;
        lname++;
        omf_seg_groups[SEG_BSS].in_group = 1;
    } else
        omf_seg_groups[SEG_BSS].in_group = 0;
    lname = 1;
    for (i = 1; i <= 4; i++) {
        if (!omf_seg_groups[i].in_group)
            continue;
        for (j = i; j <= 4; j++)
            if (omf_seg_groups[j].in_group && omf_seg_groups[j].grpdef == 0
                && strcmp(*omf_seg_groups[i].group_name, *omf_seg_groups[j].group_name) == 0)
                omf_seg_groups[j].grpdef = lname;
        lname++;
    }
    omf_seg_groups[SEG_STRING].grpdef = omf_seg_groups[SEG_DATA].grpdef;
}

void omf_write_source_comment(void)
{
    short len;
    char *p;
    long stamp;

    len = strlen(cur_file_name);
    omf_begin_record(0x88, len + 8);
    omf_out_byte(0);
    omf_out_byte(0xe9);
    stamp = get_file_timestamp(cur_file_name);
    omf_out_byte(((char *)&stamp)[0]);
    omf_out_byte(((char *)&stamp)[1]);
    omf_out_byte(((char *)&stamp)[2]);
    omf_out_byte(((char *)&stamp)[3]);
    omf_out_byte(len);
    for (p = cur_file_name; *p; p++)
        omf_out_byte(*p);
    omf_end_record();
}

void obj_end_module(void)
{
    Type *t;
    Symbol *sym;
    Tag *tag;
    int i, j;

    omf_rec_ptr = work_buf;
    omf_put_word(0xe900);
    omf_flush_record(0x88);
    if (opt_debug_info) {
        omf_rec_ptr = work_buf;
        omf_put_word(0xea00);
        *omf_rec_ptr++ = 1;
        *omf_rec_ptr++ = (opt_underscores << 3) | opt_model;
        omf_flush_record(0x88);
    }

    /* LNAMES */
    omf_rec_ptr = work_buf;
    *omf_rec_ptr++ = 0;
    omf_put_name(code_seg_name);
    omf_put_name(code_class);
    omf_put_name(data_seg_name);
    omf_put_name(data_class);
    if (bss_split) {
        omf_put_name(bss_seg_name);
        omf_put_name(bss_class);
    }
    if (code_grp != 0)
        omf_put_name(code_grp);
    if (data_grp != 0)
        omf_put_name(data_grp);
    if (bss_group_name != 0)
        omf_put_name(bss_group_name);
    omf_flush_record(0x96);

    /* SEGDEF */
    if ((long)segment_lens[SEG_DATA] + segment_lens[SEG_STRING] + segment_lens[SEG_BSS] > 0xffff)
        fatal(0x1f);
    segdef_records[0].seg_len = segment_lens[SEG_CODE];
    segdef_records[2].seg_len = segment_lens[SEG_BSS];
    segdef_records[1].seg_len = segment_lens[SEG_DATA] + segment_lens[SEG_STRING];
    omf_write_raw_record((unsigned char *)&segdef_records[0]);
    omf_write_raw_record((unsigned char *)&segdef_records[1]);
    if (bss_split)
        omf_write_raw_record((unsigned char *)&segdef_records[2]);

    /* GRPDEF */
    for (i = 1; i <= 4; i++) {
        if (!omf_seg_groups[i].in_group)
            continue;
        omf_rec_ptr = work_buf;
        *omf_rec_ptr++ = omf_seg_groups[i].grp_lname;
        for (j = i; j <= 4; j++) {
            if (!omf_seg_groups[j].in_group)
                continue;
            if (strcmp(*omf_seg_groups[i].group_name, *omf_seg_groups[j].group_name) == 0) {
                *omf_rec_ptr++ = 0xff;
                *omf_rec_ptr++ = omf_seg_groups[j].segdef;
                omf_seg_groups[j].in_group = 0;
            }
        }
        omf_flush_record(0x9a);
    }

    /* EXTDEF */
    omf_rec_ptr = work_buf;
    i = 1;
    for (sym = global_scope.symbols; sym != 0; sym = sym->next) {
        if (sym->sclass == 2 && sym->uses > 0) {
            sym->offset = i++;
            omf_put_symbol_name(sym);
            *omf_rec_ptr++ = 0;
            if (opt_debug_info) {
                omf_flush_record(0x8c);
                omf_write_type_debug(sym->type);
                omf_rec_ptr = work_buf;
                omf_put_word(0xe000);
                omf_put_index(sym->type->rank);
                omf_flush_record(0x88);
                omf_rec_ptr = work_buf;
            } else if ((i & 0x7f) == 0) {
                omf_flush_record(0x8c);
                omf_rec_ptr = work_buf;
            }
        }
    }
    if (float_used) {
        omf_put_name("__turboFloat");
        *omf_rec_ptr++ = 0;
        omf_flush_record(0x8c);
    } else if (i > 1)
        omf_flush_record(0x8c);

    /* PUBDEF */
    for (sym = global_scope.symbols; sym != 0; sym = sym->next) {
        if (sym->sclass == 1) {
            omf_rec_ptr = work_buf;
            *omf_rec_ptr++ = omf_seg_groups[sym->segkind].grpdef;
            *omf_rec_ptr++ = omf_seg_groups[sym->segkind].segdef;
            if (sym->segkind == SEG_STRING)
                sym->offset += segment_lens[SEG_DATA];
            omf_put_symbol_name(sym);
            omf_put_word(sym->offset);
            *omf_rec_ptr++ = 0;
            omf_flush_record(0x90);
            if (opt_debug_info) {
                t = sym->type;
                omf_write_type_debug(t);
                omf_rec_ptr = work_buf;
                omf_put_word(0xe100);
                omf_put_index(t->rank);
                if (t->kind == 0x11 && (sym->flags & 0x40))
                    *omf_rec_ptr++ = (t->flags & 7) == 3 ? 0x98 : 0x18;
                else
                    *omf_rec_ptr++ = 0;
                omf_flush_record(0x88);
            }
        } else if (sym->sclass == 3 && sym->segkind == SEG_STRING)
            sym->offset += segment_lens[SEG_DATA];
    }

    if (opt_debug_info) {
        for (sym = global_scope.symbols; sym != 0; sym = sym->next)
            if (sym->sclass == 3)
                omf_write_type_debug(sym->type);
        omf_rec_ptr = work_buf;
        omf_put_word(0xe600);
        i = 1;
        for (sym = global_scope.symbols; sym != 0; sym = sym->next) {
            if (sym->sclass == 3) {
                if ((i & 0x3f) == 0) {
                    omf_flush_record(0x88);
                    omf_rec_ptr = work_buf;
                    omf_put_word(0xe600);
                    i = 1;
                }
                omf_write_symbol_debug(sym);
                i++;
            }
        }
        for (sym = global_scope.symbols; sym != 0; sym = sym->next) {
            if (sym->sclass == 8 && sym->type->rank != 0) {
                if ((i & 0x3f) == 0) {
                    omf_flush_record(0x88);
                    omf_rec_ptr = work_buf;
                    omf_put_word(0xe600);
                    i = 1;
                }
                i++;
                omf_put_name(sym->name);
                omf_put_index(sym->type->rank);
                *omf_rec_ptr++ = 6;
            }
        }
        for (tag = global_scope.tags; tag != 0; tag = tag->next) {
            if (tag->type != 0 && tag->type->rank != 0 && tag->name != 0) {
                if ((i & 0x3f) == 0) {
                    omf_flush_record(0x88);
                    omf_rec_ptr = work_buf;
                    omf_put_word(0xe600);
                    i = 1;
                }
                omf_put_name(tag->name);
                omf_put_index(tag->type->rank);
                *omf_rec_ptr++ = 7;
                i++;
            }
        }
        if (i > 1)
            omf_flush_record(0x88);
    }

    omf_write_segment_data(SEG_DATA);
    omf_write_segment_data(SEG_STRING);
    omf_write_segment_data(SEG_CODE);
    omf_write_line_records();
    omf_write_raw_record(modend_record);
}

static void near omf_write_symbol_debug(Symbol *sym)
{
    char flags = 0;

    if (sym->type->kind == 0x11) {
        if (opt_asm_output)
            return;
        if (sym->flags & 0x40)
            flags |= (sym->type->flags & 7) == 3 ? 0x98 : 0x18;
    }
    omf_put_name(sym->name);
    omf_put_index(sym->type->rank);
    *omf_rec_ptr++ = flags;
    *omf_rec_ptr++ = omf_seg_groups[sym->segkind].grpdef;
    *omf_rec_ptr++ = omf_seg_groups[sym->segkind].segdef;
    omf_put_word(sym->offset);
}

static void near omf_write_type_debug(Type *t)
{
    Tag *tag;
    int kind;
    int fl;
    char *name;

    if (t->rank != 0)
        return;
    name = "";
    t->rank = omf_type_no++;
    switch (t->kind) {
    case 19:
        tag = t->tag;
        tag->type = t;
        omf_write_member_types(tag);
        if (tag->name != 0)
            name = tag->name;
        break;
    case 18:
        tag = t->tag;
        tag->type = t;
        kind = tag->kind == 1 ? 0x1e : 0x1f;
        omf_write_struct_debug(tag, kind);
        if (tag->name != 0)
            name = tag->name;
        break;
    case 7:
    case 11:
    case 16:
    case 17:
        omf_write_type_debug(t->base);
        break;
    default:
        omf_type_no--;
        return;
    }
    omf_rec_ptr = work_buf;
    omf_put_word(0xe300);
    omf_put_index(t->rank);
    omf_put_name(name);
    omf_put_word(type_sizeof(t));
    switch (t->kind) {
    case 19:
        *omf_rec_ptr++ = 0x22;
        *omf_rec_ptr++ = 0;
        omf_put_word(0x8000);
        omf_put_word(0x7fff);
        omf_type_no++;
        break;
    case 18:
        *omf_rec_ptr++ = kind;
        break;
    case 16:
        *omf_rec_ptr++ = 0x1a;
        omf_put_index(t->base->rank);
        break;
    case 7:
        *omf_rec_ptr++ = 0x15;
        omf_put_index(t->base->rank);
        *omf_rec_ptr++ = t->flags & 0xf;
        break;
    case 10:
        *omf_rec_ptr++ = 0x17;
        omf_put_index(t->base->rank);
        break;
    case 11:
        *omf_rec_ptr++ = 0x16;
        omf_put_index(t->base->rank);
        *omf_rec_ptr++ = (t->flags & 0xf) == 6 ? 1 : 0;
        break;
    case 17:
        fl = t->flags & 3;
        if (t->flags & 0x28)
            fl |= 4;
        *omf_rec_ptr++ = 0x23;
        omf_put_index(t->base->rank);
        *omf_rec_ptr++ = fl;
        *omf_rec_ptr++ = (t->flags & 0x80) ? 1 : 0;
        break;
    }
    omf_flush_record(0x88);
}

static void near omf_write_member_types(Tag *tag)
{
    Member *m;

    for (m = tag->members; m != 0; m = m->next)
        omf_write_type_debug(m->type);
    omf_rec_ptr = work_buf;
    omf_put_word(0xe400);
    for (m = tag->members; m != 0; m = m->next) {
        if (omf_rec_ptr > work_buf + 0xd9) {
            omf_flush_record(0x88);
            omf_rec_ptr = work_buf;
            omf_put_word(0xe400);
        }
        *omf_rec_ptr++ = m->next != 0 ? 0 : 0x80;
        omf_put_name(m->name);
        omf_put_word(m->offset);
    }
    omf_flush_record(0x88);
}

static void near omf_write_struct_debug(Tag *tag, int kind)
{
    Member *m;
    int width;
    int off, bit;

    bit = off = 0;
    for (m = tag->members; m != 0; m = m->next)
        omf_write_type_debug(m->type);
    omf_rec_ptr = work_buf;
    omf_put_word(0xe200);
    for (m = tag->members; m != 0; m = m->next) {
        if (kind == 0x1e && m->offset != off) {
            width = m->offset - off;
            *omf_rec_ptr++ = (width << 3) - bit;
            *omf_rec_ptr++ = 0;
            *omf_rec_ptr++ = 0;
            off = m->offset;
            bit = 0;
        }
        if (omf_rec_ptr > work_buf + 0xd5) {
            omf_flush_record(0x88);
            omf_rec_ptr = work_buf;
            omf_put_word(0xe200);
        }
        if (m->type->kind != TK_BITFIELD) {
            *omf_rec_ptr++ = m->next != 0 ? 0 : 0x80;
            off += type_sizeof(m->type);
            bit = 0;
            omf_put_name(m->name);
            omf_put_index(m->type->rank);
        } else {
            width = m->type->dim;
            *omf_rec_ptr++ = (m->next != 0 ? 0 : 0x80) + width;
            bit += width;
            if (opt_word_align) {
                if (bit >= 16) {
                    off += 2;
                    bit = 0;
                }
            } else
                while (bit >= 8) {
                    off++;
                    bit -= 8;
                }
            omf_put_name(m->name);
            omf_put_index(m->type->base->rank);
        }
    }
    omf_flush_record(0x88);
}

void omf_write_comment_e5(void)
{
    unsigned short off;

    off = segment_lens[cur_segment];
    omf_begin_record(0x88, 6);
    omf_out_byte(0);
    omf_out_byte(0xe5);
    omf_out_byte(1);
    omf_out_byte(off);
    omf_out_byte(off >> 8);
    omf_end_record();
}

void omf_write_scope_debug(void *scope)
{
    Symbol *sym;
    Tag *tag;
    int n;

    movmem(work_buf, ident_buf, 0x101);
    for (sym = ((Scope *)scope)->symbols; sym != 0; sym = sym->next)
        if (sym->sclass != 5 || (sym->flags & 0x80) || sym->uses != 0)
            omf_write_type_debug(sym->type);
    omf_rec_ptr = work_buf;
    omf_put_word(0xe600);
    for (sym = ((Scope *)scope)->symbols, n = 1; sym != 0; sym = sym->next) {
        if (sym->sclass == 5 && !(sym->flags & 0x80) && sym->uses == 0)
            continue;
        if (sym->sclass == 2)
            continue;
        if (sym->sclass == 9)
            continue;
        if ((n & 0x3f) == 0) {
            omf_flush_record(0x88);
            omf_rec_ptr = work_buf;
            omf_put_word(0xe600);
            n = 1;
        }
        n++;
        omf_put_name(sym->name);
        omf_put_index(sym->type->rank);
        switch (sym->sclass) {
        case 4:
            *omf_rec_ptr++ = 0;
            *omf_rec_ptr++ = sym->segkind == SEG_DATA ? omf_seg_groups[SEG_DATA].grpdef : omf_seg_groups[SEG_BSS].grpdef;
            *omf_rec_ptr++ = sym->segkind == SEG_DATA ? 2 : omf_seg_groups[SEG_BSS].segdef;
            omf_put_word(sym->offset);
            break;
        case 5:
            if (sym->flags & 0x80) {
                *omf_rec_ptr++ = 4;
                *omf_rec_ptr++ = reg_debug_code[reg_var_register(sym->uses) - 1];
            } else {
                *omf_rec_ptr++ = 2;
                omf_put_word(sym->offset);
            }
            break;
        case 6:
            if (sym->flags & 0x80) {
                *omf_rec_ptr++ = 0xc;
                *omf_rec_ptr++ = reg_debug_code[reg_var_register(sym->uses) - 1];
            } else {
                *omf_rec_ptr++ = 0xa;
                omf_put_word(sym->offset);
            }
            break;
        case 8:
            *omf_rec_ptr++ = 6;
            break;
        }
    }
    for (tag = ((Scope *)scope)->tags; tag != 0; tag = tag->next) {
        if (tag->type != 0 && tag->name != 0) {
            if ((n & 0x3f) == 0) {
                omf_flush_record(0x88);
                omf_rec_ptr = work_buf;
                omf_put_word(0xe600);
                n = 1;
            }
            omf_put_name(tag->name);
            omf_put_index(tag->type->rank);
            *omf_rec_ptr++ = 7;
            n++;
        }
    }
    if (n > 1)
        omf_flush_record(0x88);
    if (!opt_asm_output)
        omf_write_comment_e7();
    movmem(ident_buf, work_buf, 0x101);
}

void obj_slot13_end_function(Scope *scope, Type *fntype)
{
    Symbol *sym;
    int n;

    code_flush_bytes();
    code_flush_all();
    for (sym = scope->symbols; sym != 0; sym = sym->next)
        if (sym->sclass == 6)
            omf_write_type_debug(sym->type);
    omf_rec_ptr = work_buf;
    omf_put_word(0xe600);
    for (sym = scope->symbols, n = 1; sym != 0; sym = sym->next) {
        if (sym->sclass == 6) {
            if ((n & 0x3f) == 0) {
                omf_flush_record(0x88);
                omf_rec_ptr = work_buf;
                omf_put_word(0xe600);
                n = 1;
            }
            n++;
            omf_put_name(sym->name);
            if (sym->type->kind == TK_FLOAT && fntype->tag == 0)
                *omf_rec_ptr++ = 0xd;
            else
                omf_put_index(sym->type->rank);
            *omf_rec_ptr++ = 0xa;
            omf_put_word(sym->offset);
        }
    }
    if (n > 1)
        omf_flush_record(0x88);
}

static void near omf_write_comment_e7(void)
{
    unsigned short off;

    off = segment_lens[cur_segment];
    omf_begin_record(0x88, 5);
    omf_out_byte(0);
    omf_out_byte(0xe7);
    omf_out_byte(off);
    omf_out_byte(off >> 8);
    omf_end_record();
}

void omf_write_global_debug(void)
{
    Symbol *sym;
    Tag *tag;
    int n;

    for (sym = global_scope.symbols; sym != 0; sym = sym->next) {
        if (sym->sclass == 2 && sym->uses > 0) {
            omf_write_type_debug(sym->type);
            omf_rec_ptr = work_buf;
            omf_put_word(0xeb00);
            omf_put_symbol_name(sym);
            omf_put_index(sym->type->rank);
            omf_flush_record(0x88);
        } else if (sym->sclass == 1) {
            omf_write_type_debug(sym->type);
            omf_rec_ptr = work_buf;
            omf_put_word(0xec00);
            omf_put_symbol_name(sym);
            omf_put_index(sym->type->rank);
            if (sym->type->kind == 0x11 && (sym->flags & 0x40))
                *omf_rec_ptr++ = (sym->type->flags & 7) == 3 ? 0x98 : 0x18;
            else
                *omf_rec_ptr++ = 0;
            omf_flush_record(0x88);
        } else if (sym->sclass == 3)
            omf_write_type_debug(sym->type);
    }
    omf_rec_ptr = work_buf;
    omf_put_word(0xe600);
    n = 1;
    for (sym = global_scope.symbols; sym != 0; sym = sym->next) {
        if (sym->sclass == 3) {
            if ((n & 0x3f) == 0) {
                omf_flush_record(0x88);
                omf_rec_ptr = work_buf;
                omf_put_word(0xe600);
                n = 1;
            }
            omf_write_symbol_debug(sym);
            n++;
        }
    }
    for (sym = global_scope.symbols; sym != 0; sym = sym->next) {
        if (sym->sclass == 8 && sym->type->rank != 0) {
            if ((n & 0x3f) == 0) {
                omf_flush_record(0x88);
                omf_rec_ptr = work_buf;
                omf_put_word(0xe600);
                n = 1;
            }
            n++;
            omf_put_name(sym->name);
            omf_put_index(sym->type->rank);
            *omf_rec_ptr++ = 6;
        }
    }
    for (tag = global_scope.tags; tag != 0; tag = tag->next) {
        if (tag->type != 0 && tag->type->rank != 0 && tag->name != 0) {
            if ((n & 0x3f) == 0) {
                omf_flush_record(0x88);
                omf_rec_ptr = work_buf;
                omf_put_word(0xe600);
                n = 1;
            }
            omf_put_name(tag->name);
            omf_put_index(tag->type->rank);
            *omf_rec_ptr++ = 7;
            n++;
        }
    }
    if (n > 1)
        omf_flush_record(0x88);
}

static void near omf_write_segment_data(int seg)
{
    DataBlock *b;
    DataFixup *f;
    char *p;
    int total;
    int used;
    unsigned n;
    unsigned off;

    total = 0;
    cur_segment = seg;
    for (b = seg_first_blk[seg]; b != 0; b = b->next) {
        used = n = b->used;
        omf_rec_ptr = work_buf;
        for (f = b->fixups; f != 0; f = f->next)
            omf_encode_fixup(b, f);
        omf_begin_record(0xa0, n + 4);
        omf_out_byte(seg == SEG_CODE ? 1 : 2);
        if (seg == SEG_STRING)
            off = b->start + segment_lens[SEG_DATA];
        else
            off = b->start;
        omf_out_byte(off & 0xff);
        omf_out_byte(off >> 8);
        for (p = b->data; n > 0; p++) {
            n--;
            omf_out_byte(*p);
        }
        omf_end_record();
        omf_flush_record(0x9c);
        total += used;
    }
}

static void near omf_flush_record(char type)
{
    char *p;
    int len;

    len = omf_rec_ptr - (char near *)work_buf;
    if (len > 0) {
        if (opt_asm_output)
            asm_debug_record(len);
        else {
            omf_begin_record(type, len + 1);
            for (p = work_buf; p < omf_rec_ptr; p++)
                omf_out_byte(*p);
            omf_end_record();
        }
    }
}

static void near omf_encode_fixup(DataBlock *b, DataFixup *f)
{
    Symbol *sym;
    short kind;
    unsigned off;

    sym = (Symbol *)f->target;
    off = f->offset;
    if ((kind = f->kind) == 3) {
        kind = *(int *)sym;
        kind -= b->start + off + 2;
        *(int *)&b->data[off] = kind;
        return;
    } else if (kind == 5) {
        kind = *(int *)sym - (b->start + off + 1);
        b->data[off] = kind;
        return;
    } else if (kind == 6) {
        if (sym->sclass != 2) {
            kind = sym->offset;
            kind -= b->start + off + 2;
            *(int *)&b->data[off] = kind;
            return;
        }
    } else if ((kind == 2 || kind == 7) && sym->sclass != 2)
        *(int *)&b->data[off] += sym->offset;
    *omf_rec_ptr++ = (off >> 8) | fixup_locat[kind];
    *omf_rec_ptr++ = off & 0xff;
    if (kind == 1) {
        *(int *)&b->data[off] += *(int *)sym;
        if (omf_seg_groups[SEG_CODE].grpdef != 0) {
            *omf_rec_ptr++ = 0x14;
            *omf_rec_ptr++ = omf_seg_groups[SEG_CODE].grpdef;
        } else
            *omf_rec_ptr++ = 0x54;
        *omf_rec_ptr++ = 1;
        return;
    }
    if (f->kind == 10) {
        if (omf_seg_groups[SEG_DATA].grpdef == 0)
            *omf_rec_ptr++ = 0x54;
        else {
            *omf_rec_ptr++ = 0x14;
            *omf_rec_ptr++ = 1;
        }
        *omf_rec_ptr++ = 2;
        return;
    }
    if (f->kind == 11) {
        *omf_rec_ptr++ = 0x46;
        omf_put_index(sym->offset);
        return;
    }
    switch (sym->sclass) {
    case 2:
        if (sym->segkind == 5 || omf_seg_groups[sym->segkind].grpdef == 0)
            *omf_rec_ptr++ = 0x56;
        else {
            *omf_rec_ptr++ = 0x16;
            *omf_rec_ptr++ = omf_seg_groups[sym->segkind].grpdef;
        }
        omf_put_index(sym->offset);
        break;
    case 1:
    case 3:
        kind = sym->segkind;
        if (kind == SEG_STRING)
            kind = SEG_DATA;
        if (omf_seg_groups[kind].grpdef != 0) {
            *omf_rec_ptr++ = 0x14;
            *omf_rec_ptr++ = omf_seg_groups[kind].grpdef;
        } else
            *omf_rec_ptr++ = 0x54;
        *omf_rec_ptr++ = omf_seg_groups[kind].segdef;
        break;
    }
}

static void near omf_put_index(unsigned v)
{
    if (v > 0x7f) {
        *omf_rec_ptr++ = (v >> 8) | 0x80;
        v &= 0xff;
    }
    *omf_rec_ptr++ = v;
}

static void near omf_put_name(char *name)
{
    *omf_rec_ptr++ = strlen(name);
    while (*name)
        *omf_rec_ptr++ = *name++;
}

static void near omf_put_symbol_name(Symbol *sym)
{
    char *s;

    s = sym->name;
    if (sym->flags & 0x80) {
        *omf_rec_ptr++ = strlen(s);
        while (*s)
            *omf_rec_ptr++ = toupper(*s++);
    } else {
        if (opt_underscores) {
            *omf_rec_ptr++ = strlen(s) + 1;
            *omf_rec_ptr++ = '_';
        } else
            *omf_rec_ptr++ = strlen(s);
        while (*s)
            *omf_rec_ptr++ = *s++;
    }
}

static void near omf_put_word(unsigned w)
{
    *omf_rec_ptr++ = w & 0xff;
    *omf_rec_ptr++ = w >> 8;
}

void omf_put_data_byte(unsigned char c)
{
    DataBlock *b;

    if (cur_segment != SEG_BSS) {
        if (seg_first_blk[cur_segment] == 0)
            b = omf_new_data_block();
        else
            b = seg_cur_block[cur_segment];
        if (b->used >= 0x400)
            b = omf_new_data_block();
        b->data[b->used++] = c;
    }
    if (segment_lens[cur_segment] == 0xffff)
        fatal(cur_segment == SEG_CODE ? 0x4d : 0x1f);
    segment_lens[cur_segment]++;
}

void omf_add_fixup_kind3(Node *target)
{
    omf_add_fixup_entry(3, target);
}

void omf_add_fixup_kind5(Node *target)
{
    omf_add_fixup_entry(5, target);
}

static void near omf_begin_record(char type, unsigned len)
{
    omf_checksum = 0;
    omf_out_byte(type);
    omf_out_byte(len & 0xff);
    omf_out_byte(len >> 8);
}

static void near omf_out_byte(unsigned char c)
{
    omf_checksum += c;
    out_putc(c);
}

static void near omf_end_record(void)
{
    register int c;

    c = -omf_checksum;
    c &= 0xff;
    omf_out_byte(c);
}

static void near omf_write_raw_record(unsigned char *rec)
{
    register unsigned char *p;
    short sum;
    int n;

    sum = 0;
    p = rec;
    n = rec[1] + 2;
    for (; n > 0; n--, p++)
        sum += *p;
    *p = -sum;
    n = rec[1] + 3;
    for (p = rec; p < rec + n; p++)
        out_putc(*p);
}
