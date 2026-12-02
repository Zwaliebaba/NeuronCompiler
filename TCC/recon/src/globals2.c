/* globals2.c - BSS-only module (TCC 2.0), reconstructed.
 * No code and no initialized data: _BSS 3420:748C-74AE (+1 pad byte), linked between globals and compile. */
#include "tcc.h"

/* _BSS 3420:748C-74AE, laid out by TCC in identifier-hash order */
unsigned char flags8087_defined;         /* 748C */
unsigned char need_dgroup_reference;     /* 748D */
unsigned cur_flags8087_offset;           /* 748E */
struct CodeItem *code_head;              /* 7490 */
struct CodeItem *codeq_end;              /* 7494 */
struct CodeItem *code_free;              /* 7498 */
char near *code_ptr;                     /* 749C */
unsigned codequeued;                     /* 749E */
unsigned char float_used;                /* 74A0 */
unsigned char large_code;                /* 74A1 */
unsigned char is_far_data;               /* 74A2 */
unsigned char intrin_num;                /* 74A3 */
unsigned source_line;                    /* 74A4 */
unsigned src_fileno;                     /* 74A6 */
unsigned omf_srccnt;                     /* 74A8 */
unsigned omf_type_no;                    /* 74AA */
unsigned char saveregs_on;               /* 74AC */
char cur_no_expand;                      /* 74AD */
unsigned char ident_is_blue;             /* 74AE */
