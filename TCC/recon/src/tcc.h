/* tcc.h - shared declarations for the TCC.EXE reconstruction.
 *
 * This file holds only VERIFIED declarations: each type, global and prototype here is used by a module
 * that recompiles byte-identical with the original TCC.EXE (see docs/04-reconstruction.md). A declaration
 * moves here from tccgen.h when the first matching module uses it, and is corrected if the match needs it.
 *
 * tccgen.h, included at the end, is GENERATED from Ghidra (ghidra_scripts/tcc_header.py) and holds
 * provisional declarations for everything else. It skips every name declared in this file.
 *
 * Built with: tcc -c -ml -p -O -Z -G  (large model, Pascal calling convention). */

#ifndef TCC_H
#define TCC_H

/* ---- library support (TCC's private library is compiled Pascal; only varargs functions are cdecl) */

typedef void *va_list;
#define va_start(ap, parmN) ((ap) = (va_list)((char *)&(parmN) + sizeof(parmN)))

typedef int jmp_buf[10];

int cdecl printf(char *format, ...);
int vprintf(char *format, va_list args);
void longjmp(jmp_buf env, int value);
void movmem(void *src, void *dest, unsigned length);
void setmem(void *dest, unsigned length, char value);
int _creat(char *path, int attrib);
int _write(int handle, void *buf, unsigned len);
int _close(int handle);
int unlink(char *path);

struct ffblk {                    /* DOS find-first data, as in Turbo C's dir.h: 43 bytes */
    char ff_reserved[21];
    char ff_attrib;
    unsigned ff_ftime;
    unsigned ff_fdate;
    long ff_fsize;
    char ff_name[13];
};
int findfirst(char *path, struct ffblk *ff, int attrib);

/* ---- types */

typedef struct Symbol Symbol;     /* body: omf.c section */

typedef struct Type {             /* 16 bytes, interned (intern_type compares the first 14) */
    struct Type *base;            /* pointee / element / return type */
    char kind;                    /* TK_* */
    unsigned char flags;          /* 0x40 const, 0x80 volatile; functions: calling convention and distance */
    char bitpos;                  /* bit-field: position of the lowest bit */
    char pad7;
    void *tag;                    /* struct/union/enum: Tag; function: prototype Tag (members = parameters) */
    int dim;                      /* array: element count; bit-field: width */
    int rank;                     /* arithmetic conversion rank (kind_rank); 1 for void; set by intern_type */
} Type;

typedef struct Node {             /* expression tree node; allocated at the size its op needs */
    char op;                      /* OP_* */
    char kind;                    /* copy of type->kind */
    Type *type;
    union {
        struct { struct Node *left, *right; } b;           /* interior nodes: 14 bytes */
        struct { Symbol *sym; int val; } s;                /* OP_AUTO, OP_REGVAR, OP_GLOBAL, OP_VARARGS: 12 */
        struct { struct Node *obj; char width, pos; } bf;  /* bit-field (op 0x2d): 12 */
        long ival;                                         /* OP_ICONST: 10 */
        char fval[10];                                     /* OP_FCONST, long double: 16 */
    } u;
} Node;

typedef struct Label {            /* 22 bytes: a Node with op OP_LABEL, in the statement list */
    char op;
    char sub;
    void *prev;                   /* statement-list links */
    void *next;
    void *user_next;              /* ring of jumps that target this label */
    void *user_prev;
    int id;                       /* label number (label_counter) */
    unsigned refs;
} Label;

/* ---- output segments and their data blocks (omf.c fills them; strlit.c reads them) */

#define SEG_CODE   1
#define SEG_DATA   2
#define SEG_STRING 3              /* string literals */
#define SEG_BSS    4

typedef struct DataFixup {        /* 12 bytes */
    char kind;
    char pad;
    unsigned offset;              /* of the fixed-up bytes within the block's data */
    Node *target;
    struct DataFixup *next;
} DataFixup;

typedef struct DataBlock {        /* 0x40c bytes: 1K of one segment's initialized bytes */
    unsigned start;               /* segment offset of data[0] */
    unsigned used;                /* bytes of data[] in use */
    DataFixup *fixups;
    struct DataBlock *next;
    char data[1024];
} DataBlock;

extern unsigned seg_size[5];      /* bytes emitted so far, per segment */
extern DataBlock *seg_first_block[5];
extern DataBlock *seg_cur_block[5];

/* ---- back end: the -S (asm_backend) and -c (obj_backend) writers fill this table of far functions */

typedef struct Backend {          /* 108 bytes */
    void (*slot00_begin_proc)();       /* slot 0 */
    void (*define_symbol)();           /* slot 1 */
    void (*emit_code)();               /* slot 2 */
    void (*begin_proc)();              /* slot 3 */
    void (*end_module)();              /* slot 4 */
    void (*inline_text)(char *text, char flag); /* slot 5 */
    void (*emit_switch_jump)();        /* slot 6 */
    void (*emit_switch_lookup)();      /* slot 7 */
    void (*emit_code_item)();          /* slot 8 */
    void (*emit_nop_seq)();            /* slot 9 */
    void (*emit_word)(int);               /* slot 10 */
    void (*emit_switch_indexed)();     /* slot 11 */
    void (*emit_byte)(char);               /* slot 12 */
    void (*end_function)();            /* slot 13 */
    void (*loop)();                    /* slot 14 */
    void (*begin_code_segment)();      /* slot 15 */
    void (*emit_call)();               /* slot 16 */
    void (*emit_insn)();               /* slot 17 */
    void (*emit_label)();              /* slot 18 */
    void (*align)();                   /* slot 19 */
    void (*emit_cond_jump)();          /* slot 20 */
    void (*begin_bss_segment)();       /* slot 21 */
    void (*select_segment3)();         /* slot 22 */
    void (*begin_data_segment)();      /* slot 23 */
    void (*emit_load_ds)();            /* slot 24 */
    void (*emit_mov_reg_offset)();     /* slot 25 */
    void (*write_file_record)();       /* slot 26 */
} Backend;

extern Backend backend;           /* the active writer, copied from asm_backend or obj_backend */

/* ---- source input (source.c, ppinput.c) */

extern unsigned char *src_ptr;    /* next character of the current source buffer */
extern unsigned char *src_end;    /* end of the buffer; only the offsets are compared */
extern unsigned src_line;

int source_getc_slow(void);
int scan_quoted_text(int quote, void (*emit)(char), int report);

#define GETC()   (src_ptr >= src_end ? source_getc_slow() : *src_ptr++)
#define UNGETC() (src_ptr--)
#define EOF_CHAR 0x1a             /* Ctrl-Z ends the input */

/* ---- tree.c (segment 2746) */

extern int label_counter;
extern char ld_one[];             /* long double 1.0 */

Node *new_null_node(void);
Node *make_node(char op, Type *type, Node *left, Node *right);
Node *make_int_leaf(char op, Type *type, int value);
Node *make_sym_leaf(char op, Type *type, Symbol *sym);
Node *make_global_ref(Type *type, Symbol *sym);
Node *make_bitfield_node(Type *type, Node *obj, char width, char pos);
Node *make_int_const(Type *type, long value);
Node *make_float_const(char *value, int kind);
Label *new_label(void);
Label *new_label_with_buf(void);
Node *rewrite_compound_assign(int op, Node *lhs, Node *rhs);
Node *rewrite_float_postincdec(int op, Node *n);

/* ---- outfile.c (segment 2c33) */

#define OUT_BUF_SIZE 512

extern int out_handle;
extern char near *out_ptr;
extern char out_buf[OUT_BUF_SIZE];
extern char *out_file_name;

int out_create(char *path);
void out_putc(char c);
void out_close(void);
void out_abort(void);

/* ---- message.c (segment 208b) */

#define MSG_TOO_MANY 0xa1         /* "Too many error or warning messages" */

extern int error_count;
extern int message_count;
extern char *cur_file_name;
extern char *cur_func_name;
extern int cur_line;
extern unsigned char max_errors;  /* -j */
extern unsigned char max_warnings;/* -g */
extern char near *msg_table[];
extern char fatal_str[];
extern char in_function_fmt[];
extern char warning_str[];
extern char error_str[];
extern jmp_buf top_level_jmpbuf;

void cdecl fatal(int msgno, ...);
void cdecl error(int msgno, ...);
void cdecl warning(int msgno, ...);

/* ---- ftime.c (segment 1eda) */

long get_file_timestamp(char *path);

/* ---- strlit.c (segment 207b) */

int merge_string_literal(int start);

/* ---- ident.c (segment 2652) */

typedef struct Ident {            /* 11 + strlen(name) bytes, in the hash table ident_hash */
    struct Ident *next;           /* hash chain */
    Symbol *binding;              /* innermost visible Symbol or Macro with this name */
    unsigned value;               /* keyword token or other value given to intern_name */
    char name;                    /* NUL-terminated, variable length */
} Ident;

extern Ident *ident_hash[1024];

Ident *intern_name(char *name, int value);

/* ---- labels.c (segment 234d) */

typedef struct GotoLabel {        /* 12 bytes */
    struct GotoLabel *next;       /* list goto_labels */
    Label *label;
    char *name;                   /* interned: compared as a pointer */
} GotoLabel;

extern GotoLabel *goto_labels;

Label *find_goto_label(char *name);
Label *define_label(char *name);
void check_undefined_labels(void);

/* ---- statinit.c (segment 102e) */

void emit_static_initializer(Node *n);

/* ---- ppinput.c (segment 25ad) */

extern unsigned char opt_nested_comments;  /* -C */

void ppinput_nop(char c);
int pp_skip_space_getc(int c);
void pp_skip_to_eol(short c);
void skip_comment(void);

/* ---- expand.c (segment 2493) */

typedef struct Macro {            /* 11 + strlen(body) bytes; an Ident's binding when the name is a macro */
    char *name;                   /* -> Ident.name */
    Symbol *shadowed;             /* binding this macro hides */
    unsigned char sclass;         /* 12 = macro (Symbol.sclass position) */
    char nparams;                 /* -1 = object-like */
    char body;                    /* NUL-terminated replacement text */
} Macro;

/* ---- macro.c (segment 24bc) */

extern char opt_ident_length;     /* -i: significant identifier length */

Macro *define_macro(char *name, char *body, int nparams);
void undefine_macro(char *name);
int is_macro_defined(char *name);
int lookup_macro_for_token(void);
int macro_param_index(struct MacroArg *params);

/* ---- compile.c (segment 2b4b) */

typedef struct Options {          /* 92 bytes at 3420:23fa: the command-line options, saved and restored per file */
    unsigned char bytes[92];
} Options;

#ifndef OPTIONS_C                 /* options.c defines the block member by member */
extern Options debug_gen_trace;   /* first byte of the option block */
#endif
extern Options saved_options;

typedef struct KeywordEntry {     /* 4 bytes */
    int token;
    char near *name;
} KeywordEntry;

typedef struct KeywordGroup {     /* 6 bytes */
    KeywordEntry *entries;
    int count;
} KeywordGroup;

extern KeywordGroup keyword_groups[4];  /* 3420:4882, from opt_keywords up */

typedef struct TypeChunk {        /* 0x288 bytes */
    char data[0x280];
    struct TypeChunk *next;
    struct TypeChunk *prev;
} TypeChunk;

extern TypeChunk *type_chunks;
extern TypeChunk *type_chunk_cur;
extern unsigned char func_flag_748b;
extern unsigned char flag_743c;
extern char opt_keywords;         /* -A and friends: first keyword group to intern */

int setjmp(jmp_buf env);

/* ---- predef.c (segment 1e2b) */

typedef struct PseudoReg {        /* 4 bytes */
    char near *name;              /* _AX ... ; 0 = unused slot */
    char kind;                    /* TypeKind */
    unsigned char reg;            /* Reg number */
} PseudoReg;

typedef struct Intrinsic {        /* 8 bytes: in-line function recognized by its Symbol (sclass 13, offset = index) */
    char near *name;              /* __int__ ... */
    char ret_kind;                /* TypeKind of the result */
    char nparams;                 /* -1 = variable (__emit__) */
    char param_kinds[4];          /* TypeKind of each parameter */
} Intrinsic;

extern char opt_model;            /* -m: 0 tiny ... 5 huge */
extern unsigned char type_kind_flags[];   /* indexed by TypeKind - 1; 0x14 = pointer */

void asm_begin_file(char *src_name);
void obj_begin_file(char *obj_name);
void init_predefined_symbols(char *src_name, char *obj_name);

/* ---- memory.c (segment 1e7f) */

extern unsigned cdecl _psp;               /* C0 startup: PSP segment, DGROUP:001C */
extern char huge * cdecl _heapbase;       /* C0 startup: DGROUP:0004 */
extern char huge * cdecl _heaptop;        /* end of the DOS memory block, DGROUP:0008 */
extern char huge * cdecl _brklvl;         /* current break, DGROUP:000C */

typedef struct Block {            /* mem_alloc/mem_free free-list block: size header, then the data */
    unsigned size;                /* bytes, header included */
    struct Block *next;           /* address-ordered ring through freelist_base */
} Block;

typedef struct ArenaChunk {       /* 1K arena page */
    struct ArenaChunk *next;
    char data[0x3fc];
} ArenaChunk;

extern Block freelist_base;
extern Block *freelist_rover;
extern long mem_low_water;        /* smallest mem_available() seen, for 'Available memory' */
extern ArenaChunk *arena_chunk;   /* pages in use, newest first */
extern ArenaChunk *arena_cur;     /* free pages */
extern unsigned arena_left;       /* bytes left in arena_chunk */
extern char huge *heap_mark_saved;

/* ---- tags.c (segment 2369) */

typedef struct Scope {            /* 22 bytes */
    struct Scope *outer;
    Symbol *symbols;
    struct Tag *tags;
    struct Scope *children;
    struct Scope *sibling;
    char reg_level;               /* deepest register class already handed out in this scope */
    char pad;
} Scope;

typedef struct Member {           /* 16 bytes */
    char *name;                   /* interned: compared as a pointer */
    struct Member *next;
    unsigned bits;                /* bit-field width/position */
    int offset;                   /* byte offset */
    Type *type;
} Member;

typedef struct Tag {              /* 26 bytes: a struct/union/enum tag */
    struct Tag *next;
    Member *members;
    Type *type;                   /* the struct/union/enum type */
    char *name;                   /* interned: compared as a pointer */
    int size;                     /* nonzero once the body has been seen */
    unsigned offset;              /* running size while the members are declared */
    Member *last;                 /* tail of the member list */
    char bitpos;                  /* bits used in the current bit-field word */
    char kind;                    /* 1 = struct, 2 = union */
} Tag;

extern Scope *cur_scope;
extern Scope file_scope;
extern unsigned char opt_word_align;  /* -a */
extern int type_size[];           /* indexed by TK_* */

Tag *lookup_tag(char *name);
Tag *declare_tag(char *name, int kind);
Member *lookup_struct_member(char *name, Tag *tag, int quiet);
Member *declare_struct_member(char *name, Tag *tag, Type *type, int bits);
void layout_bitfield(Tag *tag, int bits);
void end_struct_declaration(Tag *tag);
int types_compatible(Type *a, Type *b, int strict);
Type *make_bitfield_type(int width, char pos, Type *t, int a3);
int type_sizeof(Type *t);
int type_alignment(Type *t);

/* ---- structgn.c (segment 26f0) */

/* Once the code generator has a Node (gen_value), the bytes of its type pointer describe the operand. */
#define OPND_MODE(n)  (((char *)&(n)->type)[0])   /* +2 */
#define OPND_FLAGS(n) (((char *)&(n)->type)[1])   /* +3: 8 = far address */
#define OPND_SEG(n)   (((char *)&(n)->type)[2])   /* +4: segment override register, 0 = none */
#define OPND_REG(n)   ((n)->u.s.val)              /* +0Ah: register of an OP_REGVAR operand */

extern int small_struct_kind[4];  /* TypeKind for a struct of 1..4 bytes (0 = none for 3) */

Node *gen_push_struct(Node *n, int reg);
Node *gen_struct_copy(Node *dst, Node *src, int how);
int gen_struct_arg_copy(Node *n);
void retype_small_struct(Node *n, int size);

/* ---- codeq.c (segment 22e4) */

typedef struct CodeItem {         /* 20 bytes: one entry of the per-function code queue */
    struct CodeItem *prev;
    struct CodeItem *next;
    unsigned char kind;           /* 1 jmp, 2 label, 3 jcc, 4/5 jcc short/long, 6/7 jmp short/long, 8 bytes, 9 marker */
    unsigned char sub;            /* jcc: condition code; marker: subtype */
    int min_size;                 /* smallest encoding */
    int max_size;                 /* largest encoding */
    int nbytes;                   /* kind 8: bytes in the ring buffer work_buf */
    union {
        Label *label;             /* jumps and labels */
        char *bytes;              /* kind 8: first byte in work_buf */
        char *arg;                /* kind 9 */
        struct { int line, file; } pos;  /* kind 9, subtype 0x0c: line-number record */
    } u;
} CodeItem;

void code_flush_all(void);
void code_marker(int sub, char *arg);

/* ---- regalloc.c (segment 21ab) */

typedef struct RegDesc {          /* 16 bytes; reg_desc[0] unused, the table ends at name == 0 */
    char near *name;
    unsigned class_mask;
    struct RegDesc near *lo;
    struct RegDesc near *hi;
    unsigned char has_halves;
    char busy;                    /* 0 free, 1 busy, -1 unavailable (reg_reset) */
    Node *value;
    int lru;
} RegDesc;

typedef struct RegValue {         /* 20 bytes */
    struct RegValue *next;
    Node node;
} RegValue;

extern RegDesc reg_desc[36];
extern unsigned reg_lru_clock;
extern RegValue *regvalue_free;
extern RegValue *regvalue_list;

void spill_value(Node *n, int class_mask);
void regalloc_init(void);
void regalloc_free_values(void);
int node_in_reg_class(Node *n, int mask);
Node *get_reg(int pref, int mask, int kind);  /* callers push kind as a word (structgn) */
void reg_reset(int reg);
void reserve_reg(int reg);
void free_reg(int reg);
int reg_is_free(int reg);
int reg_is_free_tree(RegDesc near *r);
void free_reg_if_owner(Node *n);
void spill_all_registers(void);
Node *take_lo_half(Node *n);
Node *take_hi_half(Node *n);
int reg_lo_half(Node *n);
int reg_hi_half(Node *n);
char *reg_name(Node *n);
char *reg_lo_name(Node *n);
char *reg_hi_name(Node *n);
void release_operand(Node *n);

/* ---- intrin.c (segment 171d) */

extern Intrinsic intrinsics[8];
Node *gen_inline_function(Node *n);
void expand_intrinsic_call(int index, Node *n);

/* ---- initzr.c (segment 2a2e) */


void cdecl syntax_error_recover(int msgno, ...);   /* stmt passes the construct's name as a 2nd arg */
void stmt_expr(Node *e, int file, int line, int end_file, int end_line);
Type *parse_static_initializer(Type *type);
void parse_local_initializer(Symbol *sym);

/* ---- source.c (segment 25ce) */

#define SRC_END    0xfffc         /* Source.handle values that are not DOS handles */
#define SRC_STRING 0xfffd
#define SRC_MACRO  0xfffe

typedef struct Source {           /* 26 bytes for a file (1K buffer follows), 22 for macro text */
    unsigned handle;
    unsigned len;
    unsigned pos;
    unsigned char *buf;
    struct Source *prev;
    union { char *file_name; struct MacroArg *args; } u;                 /* +0Eh */
    union { struct { unsigned line; int omf_file; } f; Macro *macro; } v; /* +12h */
    struct IfState *if_stack;                                             /* +16h */
} Source;

typedef struct StringSource {     /* 14 bytes: the leading fields of a Source */
    unsigned handle;
    unsigned len;
    unsigned pos;
    unsigned char *buf;
    Source *prev;
} StringSource;

extern StringSource string_source;

int open_source_file(char *name);
int close_source_file(int mode);
void push_macro_text_source(Macro *m, struct MacroArg *args, char *text);
void push_string_source(char *text);

/* ---- asmstmt.c (segment 12d6) */

typedef struct AsmKeyword {       /* 4 bytes: the inline assembler's sorted keyword table */
    char near *name;
    unsigned char token;          /* 0x5e..0x67 */
    char pad;
} AsmKeyword;

extern AsmKeyword asm_keywords[237];
extern int asm_seen;              /* set by the first asm statement */
extern char *asm_text_ptr;
extern char asm_text_buf[480];    /* text of the current asm statement */
extern char regvar_level;         /* SI/DI used by inline asm: 1 = SI, 2 = SI and DI */
extern unsigned char _ctype[];    /* Borland ctype table; _ctype[c + 1] */

unsigned char next_token(void);
void __itoa10_far(int value, char *buf);
int struct_needs_hidden_return(Type *t);
int asm_keyword_cmp(char *key, AsmKeyword *kw);
int asm_next_token(void);
void asm_statement(void);
void stmt_asm_text(char *text, int a2, unsigned char a3, int a4);

/* ---- declartr.c (segment 2ab5) */

typedef struct Declarator {       /* 14 bytes, chained inner to outer; recycled through declarator_free */
    unsigned char kind;           /* 7 pointer, 0x10 array, 0x11 function, 0 name/modifier only */
    char quals;                   /* pointer: const/volatile bits 0x40/0x80 */
    int dim;                      /* array dimension */
    int modifiers;                /* low byte: _cs/_ds/_es/_ss/near/far/huge; high byte: cdecl/pascal/interrupt */
    Tag *params;                  /* function: prototype parameters (a Tag of Members), &empty_params for () */
    struct Declarator *next;      /* next (outer) declarator; free-list link */
} Declarator;

extern unsigned char cur_token;
extern unsigned long token_value;
extern Tag *decl_params;          /* identifier list of an old-style definition */
extern Tag empty_params;          /* returned for an empty "()" */
extern char stack_limit[];        /* recursion guard, compared with SP */

void *declare_prototype_param(Tag *list, char *name, Type *type, int sclass, int kind);
Type *make_function_type(Type *ret, Tag *params, int flags);

/* ---- types.c (segment 2668) */

extern char kind_rank[];          /* conversion rank, indexed by TypeKind - 1 (kinds 1..14) */
extern int type_align[];          /* alignment by TypeKind, follows type_size[] */
Type *make_pointer_type_temp(Type *t, int flags);

/* ---- options.c (segment 1edd) */

char *parse_options(int argc, char **argv);
void add_cmdline_define(char *name, char *value);

/* ---- symbol.c (segment 1153) */

extern int promoted_kind[];       /* TK_* after default argument promotion, 0 = unchanged */
extern unsigned char intrinsic_count;  /* next Symbol.offset for sclass 13 (intrinsic) */

Symbol *lookup_symbol(char *name);
Type *merge_incomplete_type(Type *t, Type *old);
Symbol *check_redeclaration(char *name, int sclass, Type *type, int flags);
void declare_parameter(Tag *list, char *name, int sclass, Type *type);
void finalize_param_symbols(Tag *list);
void check_param_names(Tag *list);
void check_file_scope_symbols(void);
void check_block_scope_symbols(Scope *scope);

/* ---- lower.c (segment 23da) */

extern int machine_kind[];        /* TypeKind as the code generator sees it (int -> short, enum -> short) */
extern char reg_need_table[][14]; /* registers needed, by NodeOp and TypeKind - 1 */

void gen_stmt_list(struct Stmt *list);
void gen_expr_discard(Node *n);
Node *gen_value(Node *n, int mask);
void lower_tree(Node **pn);
int tree_has_side_effects(Node *n);

/* ---- frame.c (segment 120d) */

extern char func_type_flags;      /* low 3 bits: 1 pascal, 3 interrupt; 8 far; 0x18 prologue kind; 0x20 load DS */
void gen_function_epilogue(struct StmtScope *scope, int file, int line);

/* ---- pp.c (segment 24e5) */

typedef struct PpDirective {      /* 6 bytes */
    char near *name;
    char code;                    /* pp_directive_code value */
    char pad;
    void (near *handler)(int c);  /* called with the first character after the name */
} PpDirective;

extern PpDirective pp_directive_table[12];

/* ---- main.c (segment 1f7a) */

typedef struct SearchDir {        /* 10 bytes: one -I or -L directory */
    int unused;
    struct SearchDir *next;
    char *dir;                    /* ends in a backslash (dup_dir_with_slash) */
} SearchDir;

extern SearchDir *include_paths;
extern SearchDir *library_paths;
extern int have_source_files;     /* set when a compile, assemble or link step failed: exit status 1 */
extern int link_needed;           /* a .lib was named on the command line */
extern struct CmdlineDefine *cmdline_tail;
extern char compile_errors_fmt[]; /* "*** %d errors in Compile ***", in the message strings */
extern char version_signature[];  /* "``````TC2.0 ": unreferenced */
extern char banner[];
extern char available_memory_fmt[];
extern char usage_text[];

void far int18_dispatch(void);    /* int 18h handler in the start-up code */
void set_carry(void);             /* stc; retf: makes the int 23h handler's return abort the program */
int __dos_exec(char *path, int zero, void *block);
void huge ctrl_break_handler(void);
void run_assembler(char *file, int remove_src, int ignore_objname);

/* ---- genstmt.c (segment 2212) */

struct StmtExpr *make_deferred_expr_stmt(Node *e, int file, int line, int end_file, int end_line);
void gen_function_body(struct StmtScope *scope, int file, int line);
int invert_relop(int op);

/* ---- stmt.c (segment 2c3f) */

typedef struct LoopCtx {          /* 14 bytes, a local of parse_statement; loop_ctx_stack chains them */
    struct LoopCtx *prev;
    Label *break_label;
    Label *continue_label;        /* a switch outside any loop: 0 */
    int falls_through;            /* set by break: the code after the loop is reachable */
} LoopCtx;

extern int loop_weight;
extern LoopCtx *loop_ctx_stack;

int parse_compound_statement(int scoped);
Node *parse_expression(char *name, int mode);
struct StmtJump *stmt_jump(Label *target, int file, int line);
void stmt_return(Node *e, int file, int line, int end_file, int end_line);
void stmt_switch_begin(Node *e, int file, int line, int end_file, int end_line);
void stmt_switch_end(int *reach);

/* ---- fold.c (segment 2d9f) */

int __ld_cmp(char *a, char *b);   /* long double helpers: compare; a op= b */
void __ld_add(char *a, char *b);
void __ld_sub(char *a, char *b);
void __ld_mul(char *a, char *b);
void __ld_div(char *a, char *b);
long truncate_to_kind(long value, int kind);

/* ---- expr.c (segment 2ef5) */

extern char token_num_kind;       /* TypeKind of the current numeric constant */

/* ---- decl.c (segment 27cf) */

extern unsigned char token_flags[];   /* indexed by token: 0x30 = starts a declaration */
extern char kind_is_float[];          /* indexed by TypeKind: 1 for float */
extern int scope_7430;                /* cleared when a function scope opens; never read */

Type *intern_type_from(Type *t, int flags);   /* defined old-style in types.c */

/* ---- objout.c (segment 177a) */

typedef struct FpInsn {           /* 4 bytes, indexed by Insn (I_FLD .. I_FXCH) */
    unsigned opcode;              /* both bytes of the register form, low byte first */
    unsigned char esc;            /* ESC opcode of the memory form */
    char modrm;                   /* its ModR/M reg field */
} FpInsn;

extern FpInsn fp_insns[30];
extern char insn_code[33];        /* opcode by insn - I_ADD */
extern char reg_code[26];
extern char jcc_signed[12];       /* by relop - OP_EQ */
extern char jcc_unsigned[12];

typedef struct InsnOperand {      /* 10 bytes: insn_dst / insn_src, the operands of backend.emit_insn */
    unsigned char kind;           /* 0 none, 1 register, 2..4 immediate/address forms, 5 memory with segment override */
    unsigned char b1;             /* kind 5: the segment register (Reg) */
    unsigned char b2;             /* index register (6 = DI in the r/m encoding) */
    unsigned char reg;            /* register (Reg); memory: base register */
    int value;                    /* displacement or immediate: compared signed */
    Symbol *sym;                  /* symbol for the fixup; CALL tests its sclass */
} InsnOperand;

extern Backend obj_backend;
void obj_slot00_begin_proc(void);
void omf_write_scope_debug(void *scope);
void code_cond_jump(Label *label, int cond);   /* codeq.c: was unsigned char; objout pushes the jcc byte with cbw */
void obj_emit_code_item(CodeItem *item);
void obj_emit_byte(char c);
void obj_begin_data_segment(void);
void obj_select_segment3(void);
void obj_begin_bss_segment(void);
void obj_begin_segment(void);
void obj_slot05_inline_text(char *text);
void obj_slot10_emit_word(int w);
void obj_slot01_define_symbol(unsigned n);
void obj_slot19_align(int align);
void obj_emit_label(Symbol *sym);
void obj_begin_proc(Symbol *sym);
void obj_emit_cond_jump(int relop, int kind, Label *label);
void obj_emit_switch_jump(Label *label);
void obj_slot02_emit_code(void *target);
void obj_emit_switch_lookup(void *target);
void obj_slot14_loop(int a, int b);
void obj_slot09_emit_nop_seq(void);
void obj_emit_load_ds(int reg);
void obj_emit_reg_op_fixup(int reg, void *target);
void obj_emit_switch_indexed(unsigned disp);
void obj_emit_insn(int insn, int form);
void obj_emit_call(char *name);

/* ---- insn.c (segment 104e) */

typedef struct RegLoc {           /* 8 bytes: a memory location whose value a register holds */
    unsigned kind;                /* node op of the location (1 global, 2 constant, 7/8 auto); 0 = none */
    unsigned aux;                 /* offset, or the constant's value */
    Symbol *sym;                  /* symbol of a global location */
} RegLoc;

typedef struct RegTrack {         /* 20 bytes, regtrack[] is indexed by Reg number */
    struct RegTrack near *outer;  /* register pair that contains this one (BX -> ES:BX), else regtrack[0] */
    struct RegTrack near *inner;  /* register contained in this pair (ES:BX -> BX), else regtrack[0] */
    RegLoc loc1;                  /* first location whose value the register holds */
    RegLoc loc2;                  /* second location */
} RegTrack;


extern RegTrack regtrack[26];     /* 3420:0020 */
extern RegLoc regtrack_key;       /* the location being looked up or stored to */
extern InsnOperand insn_dst;
extern InsnOperand insn_src;
extern char arith_insn_table[][4];/* 3420:14AC, by op - OP_ADD: mnemonic for forms 0x40, 0x00, 0x80 */
extern unsigned sp_offset;

void regtrack_reset(void);
void regtrack_forget_location(int size);
int regtrack_forget_flags(void);
void gen_insn(unsigned form, Node *insn, Node *dst, Node *src);
int symbol_is_near(Node *n);

/* ---- genexpr.c (segment 1abb) */

Node *gen_bitfield_assign(Node *dst, Node *src, int mask);

/* ---- lex.c (segment 28ee) */

extern char month_names[36];      /* "JanFeb...Dec", no NUL: __DATE__ */
extern unsigned char punct_token[10];         /* by -class: the operator alone */
extern unsigned char punct_assign_token[10];  /* the operator followed by '=' */
extern unsigned char punct_double_token[10];  /* the operator doubled (++, &&, <<...), 0 = none */
extern char char_class[3][256];   /* by character: C text, #define/#include/#line text, macro arguments */
extern char near *char_class_ptr; /* one of char_class[] */
extern char no_expand_next;       /* the next identifier is not macro-expanded */
extern void *lex_source_5038;     /* 3420:5038, cleared by lex_init and never read */

void lex_init(void);
void unget_token(void);
void pp_read_line_text(struct MacroArg *params, int mode);
unsigned char lex_read_macro_arg_text(void);
void lex_newline(void);
void scan_identifier(int c);
int lookup_identifier(void);
void read_string_literal(int emit);
void tokbuf_putc_escaped(char c);
void __ld_scan(char *text, void *dest);   /* long double from text */

/* ---- omf.c (segment 1891) */

struct Symbol {                   /* 20 bytes */
    char *name;                   /* interned name */
    struct Symbol *next;          /* next symbol in the same scope */
    char sclass;                  /* storage class (signed: switches widen it with cbw; 2 = block-scope alias of a global: 'type' then holds the target Symbol*; 0x0C = macro) */
    unsigned char flags;          /* 1/2 set for classes 4/8/9; 0x08 address taken; 0x20 visible globally; 0x40 register variable; 0x80 public name already decorated */
    int offset;                   /* frame offset (autos/params) or register */
    struct Type *type;
    unsigned uses;                /* use weight for register allocation; register variables: the register */
    char segkind;                 /* SEG_*; signed: omf.c widens it with cbw */
    char _pad0[1];
};

typedef struct OmfLine {          /* 8 bytes: one LINNUM entry */
    struct OmfLine *next;
    unsigned line;
    unsigned offset;              /* code offset */
} OmfLine;

typedef struct OmfSource {        /* 26 bytes: a source or include file, for LINNUM and the debug file records */
    struct OmfSource *next;
    char *name;
    int nlines;                   /* entries in lines_head */
    unsigned index;               /* file index (omf_source_count); reset by omf_write_line_records */
    unsigned written;             /* debug file number once the file-info comment is written */
    struct OmfSource *alias;      /* record of the same file opened earlier; omf_write_file_info uses that one */
    OmfLine *lines_head;
    OmfLine *lines_tail;
} OmfSource;

typedef struct OmfSegGroup {      /* 10 bytes */
    char **group_name;            /* -> code_group_name / data_group_name / bss_group_name */
    unsigned char segdef;         /* SEGDEF index of the segment */
    unsigned char in_group;       /* group name is set */
    unsigned grpdef;              /* GRPDEF index; segments whose group names match share one */
    unsigned grp_lname;           /* LNAMES index of the group name */
} OmfSegGroup;

extern Symbol seg_symbol[5];             /* "d@", "s@", "b@" at SEG_DATA/STRING/BSS */
extern OmfSegGroup omf_seg_groups[5];   /* indexed by SEG_*; [0] unused */
extern char reg_debug_code[25];         /* debug-info register number, by Reg - 1 */
extern unsigned char fixup_locat[12];   /* FIXUPP locat byte, by fixup kind */

void obj_write_header(char *name);
void obj_slot13_end_function(Scope *scope, Type *fntype);

/* ---- asmout.c (segment 136b) */

typedef struct AsmSegGroup {      /* 10 bytes, indexed by SEG_*; [0] and [SEG_STRING] are empty */
    char **group_name;            /* -> code_group_name / data_group_name / bss_group_name */
    int segdef;                   /* nonzero while the segment still has to be named in a GROUP line */
    char **seg_name;              /* -> code_seg_name / data_seg_name / bss_seg_name */
} AsmSegGroup;

extern Backend asm_backend;
extern char *asm_insn_names[80];          /* mnemonic by Insn */
extern char near *asm_jcc_text[16];       /* "\tjo\t@" ..., by condition code - 0x70 */
extern AsmSegGroup asm_seg_groups[5];
extern char near *asm_size_names[20];     /* "byte", "word", ... by TypeKind - 1 */
extern char asm_jcc_signed[12];           /* by relop - OP_EQ */
extern char asm_jcc_unsigned[12];
extern struct OmfSource *asm_code_offset; /* source file of the last line record (Ghidra: long) */

void asm_debug_record(int len);
void asm_emit_code_item(CodeItem *item);
void asm_slot13_end_function(Scope *scope, void *info);
void asm_begin_data_segment(void);
void asm_select_segment3(void);
void asm_begin_bss_segment(void);
void asm_begin_segment(void);
void asm_slot05_inline_text(char *text, char flag);
void asm_end_module(void);
void asm_emit_byte(char c);
void asm_slot10_emit_word(int w);
void asm_slot01_define_symbol(unsigned n);
void asm_slot19_align(int align);
void asm_emit_label(Symbol *sym);
void asm_begin_proc(Symbol *sym);
void asm_slot00_begin_proc(void);
void asm_emit_cond_jump(int relop, int kind, Label *label);
void asm_emit_switch_jump(Label *label);
void asm_slot02_emit_code(Label *label);
void asm_emit_switch_lookup(Label *label);
void asm_slot14_loop(Label *label);
void asm_slot09_emit_nop_seq(void);
void asm_emit_load_ds(int reg);
void asm_emit_mov_reg_offset(int reg, Label *label);
void asm_emit_switch_indexed(int disp);
void asm_write_file_record(void);
void asm_emit_insn(int insn, int form);
void asm_emit_call(char *name);
void asm_write_db_byte(unsigned char b);

/* ---- check.c (segment 2fbe) */

int is_lvalue(Node *n);
void __ld_from_long(long value, char *ld);      /* long double helpers (run-time library) */
void __ld_from_ulong(unsigned long value, char *ld);
long __ld_to_long(char *ld);
unsigned long __ld_to_ulong(char *ld);
void __ld_round_to_float(char *ld);
void __ld_round_to_double(char *ld);
extern char kind_size_class[];   /* 3420:0232, indexed by TypeKind: 0, 1 char, 3 short/int, 8 long/far pointer */

/* ---- operand.c (segment 14f5) */

typedef struct FloatOp {          /* 6 bytes: 8087 instruction and run-time helper for + - * / */
    char insn;
    char rinsn;                   /* reversed operands */
    char near *helper;
    char near *rhelper;
} FloatOp;

extern char *long_helpers[5][2];   /* run-time helper names by operator, signed/unsigned */
extern FloatOp float_ops[4];       /* by op - OP_ADD */

Symbol *declare_runtime_helper(char *name);

/* ---- called by verified modules; argument passing confirmed by their byte match */

void *arena_alloc(int size);
void *xalloc(int size);
Symbol *new_symbol(char *name, int sclass, Type *type, int flags);
Node *build_expr(int op, Node *left, Node *right);
Type *basic_type(int kind, int flags);

#include "tccgen.h"

#endif
