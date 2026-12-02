#ifndef NC_TCCGEN_H
#define NC_TCCGEN_H

/* tccgen.h - compiler declarations, initially recovered from Ghidra.
 * Provisional declarations: Ghidra's current understanding, not yet confirmed by a matching module.
 * Names declared in tcc.h are skipped. Enum-typed fields are emitted as char/int (Ghidra's enums are
 * 1 byte); the enumerators are given as constants. */

enum { /* Insn */
    I_FLD = 0,
    I_FCHS = 1,
    I_FADD = 2,
    I_FSUB = 3,
    I_FMUL = 4,
    I_FDIV = 5,
    I_FCOMPP = 6,
    I_FTST = 7,
    I_FSTP = 8,
    I_FST = 9,
    I_FLD_0A = 10,
    I_FSUBR = 11,
    I_FDIVR = 12,
    I_FFREE = 13,
    I_FDECSP = 14,
    I_FLDZ = 15,
    I_FILD = 16,
    I_FISTP = 17,
    I_FSTSW = 18,
    I_FSTP_13 = 19,
    I_FILD_14 = 20,
    I_FISTP_15 = 21,
    I_FLD_16 = 22,
    I_FSTP_17 = 23,
    I_FST_18 = 24,
    I_FLD_19 = 25,
    I_FSTP_1A = 26,
    I_FLD1 = 27,
    I_FCOMP = 28,
    I_FXCH = 29,
    I_INT = 30,
    I_IN = 31,
    I_OUT = 32,
    I_DD = 33,
    I_DW = 34,
    I_CALL = 35,
    I_MOV = 36,
    I_RET = 37,
    I_SHL = 38,
    I_SHR = 39,
    I_SAR = 40,
    I_RCL = 41,
    I_RCR = 42,
    I_POP = 43,
    I_PUSH = 44,
    I_DEC = 45,
    I_INC = 46,
    I_ADD = 47,
    I_SUB = 48,
    I_AND = 49,
    I_OR = 50,
    I_CMP = 51,
    I_XOR = 52,
    I_MUL = 53,
    I_DIV = 54,
    I_IDIV = 55,
    I_ADC = 56,
    I_NOT = 57,
    I_SBB = 58,
    I_NEG = 59,
    I_TEST = 60,
    I_RET_3D = 61,
    I_ENTER = 62,
    I_LEAVE = 63,
    I_LEA = 64,
    I_LES = 65,
    I_CWD = 66,
    I_CBW = 67,
    I_CALL_44 = 68,
    I_INT_45 = 69,
    I_IRET = 70,
    I_PUSHF = 71,
    I_CLI = 72,
    I_STI = 73,
    I_CLC = 74,
    I_STC = 75,
    I_LAHF = 76,
    I_SAHF = 77,
    I_FWAIT = 78,
    I_POPF = 79
};

enum { /* Reg */
    R_NONE = 0,
    R_AX = 1,
    R_DX = 2,
    R_BX = 3,
    R_CX = 4,
    R_SI = 5,
    R_DI = 6,
    R_ESBX = 7,
    R_ESDI = 8,
    R_ESSI = 9,
    R_ES = 10,
    R_DS = 11,
    R_CS = 12,
    R_SS = 13,
    R_AL = 14,
    R_BL = 15,
    R_CL = 16,
    R_DL = 17,
    R_AH = 18,
    R_BH = 19,
    R_CH = 20,
    R_DH = 21,
    R_AXDX = 22,
    R_BXCX = 23,
    R_BP = 24,
    R_SP = 25,
    R_FLAGS = 26,
    R_F0 = 27,
    R_F1 = 28,
    R_F2 = 29,
    R_F3 = 30,
    R_F4 = 31,
    R_F5 = 32,
    R_F6 = 33,
    R_F7 = 34
};

enum { /* NodeOp */
    OP_NULL = 0,
    OP_GLOBAL = 1,
    OP_ICONST = 2,
    OP_FCONST = 3,
    OP_REGVAR = 4,
    OP_LABEL = 5,
    OP_AUTO = 7,
    OP_08 = 8,
    OP_VARARGS = 9,
    OP_ADD = 13,
    OP_SUB = 14,
    OP_MUL = 15,
    OP_DIV = 16,
    OP_MOD = 17,
    OP_SHL = 18,
    OP_SHR = 19,
    OP_AND = 20,
    OP_OR = 21,
    OP_XOR = 22,
    OP_ASSIGN = 23,
    OP_ADD_ASG = 24,
    OP_SUB_ASG = 25,
    OP_MUL_ASG = 26,
    OP_DIV_ASG = 27,
    OP_MOD_ASG = 28,
    OP_SHL_ASG = 29,
    OP_SHR_ASG = 30,
    OP_AND_ASG = 31,
    OP_OR_ASG = 32,
    OP_XOR_ASG = 33,
    OP_EQ = 34,
    OP_NE = 35,
    OP_GT = 36,
    OP_LT = 37,
    OP_GE = 38,
    OP_LE = 39,
    OP_NEG = 40,
    OP_COMPL = 41,
    OP_NOT = 42,
    OP_DEREF = 43,
    OP_ADDR = 44,
    OP_BITFIELD = 45,
    OP_POSTINC = 46,
    OP_POSTDEC = 47,
    OP_COND = 48,
    OP_COLON = 49,
    OP_ANDAND = 50,
    OP_OROR = 51,
    OP_34 = 52,
    OP_35 = 53,
    OP_CALL = 54,
    OP_37 = 55,
    OP_COMMA = 56,
    OP_ARGLIST = 57,
    OP_PTRDIFF = 58
};

enum { /* Token */
    TOK_EOF = 0,
    TOK_LPAREN = 1,
    TOK_RPAREN = 2,
    TOK_LBRACKET = 3,
    TOK_RBRACKET = 4,
    TOK_LBRACE = 5,
    TOK_RBRACE = 6,
    TOK_SEMI = 7,
    TOK_COMMA = 8,
    TOK_ASSIGN = 9,
    TOK_ADD_ASSIGN = 10,
    TOK_SUB_ASSIGN = 11,
    TOK_MUL_ASSIGN = 12,
    TOK_DIV_ASSIGN = 13,
    TOK_MOD_ASSIGN = 14,
    TOK_AND_ASSIGN = 15,
    TOK_OR_ASSIGN = 16,
    TOK_XOR_ASSIGN = 17,
    TOK_SHL_ASSIGN = 18,
    TOK_SHR_ASSIGN = 19,
    TOK_PLUS = 20,
    TOK_MINUS = 21,
    TOK_STAR = 22,
    TOK_SLASH = 23,
    TOK_PERCENT = 24,
    TOK_AMP = 25,
    TOK_BAR = 26,
    TOK_CARET = 27,
    TOK_SHL = 28,
    TOK_SHR = 29,
    TOK_QUESTION = 30,
    TOK_COLON = 31,
    TOK_OROR = 32,
    TOK_ANDAND = 33,
    TOK_EQ = 34,
    TOK_NE = 35,
    TOK_LT = 36,
    TOK_GT = 37,
    TOK_LE = 38,
    TOK_GE = 39,
    TOK_NOT = 40,
    TOK_TILDE = 41,
    TOK_SIZEOF = 42,
    TOK_INC = 43,
    TOK_DEC = 44,
    TOK_DOT = 45,
    TOK_ARROW = 46,
    TOK_IDENT = 47,
    TOK_INTCONST = 48,
    TOK_FLOATCONST = 49,
    TOK_STRING = 50,
    TOK_ELLIPSIS = 51,
    TOK_ASM = 52,
    TOK_STATIC = 53,
    TOK_EXTERN = 54,
    TOK_TYPEDEF = 55,
    TOK_REGISTER = 56,
    TOK_AUTO = 57,
    TOK_CHAR = 58,
    TOK_SHORT = 59,
    TOK_INT = 60,
    TOK_UNSIGNED = 61,
    TOK_LONG = 62,
    TOK_FLOAT = 63,
    TOK_DOUBLE = 64,
    TOK_STRUCT = 65,
    TOK_UNION = 66,
    TOK_ENUM = 67,
    TOK_VOID = 68,
    TOK_INTERRUPT = 69,
    TOK_PASCAL = 70,
    TOK_CONST = 72,
    TOK_VOLATILE = 73,
    TOK_NEAR = 74,
    TOK_FAR = 75,
    TOK__CS = 76,
    TOK__DS = 77,
    TOK__ES = 78,
    TOK__SS = 79,
    TOK_GOTO = 81,
    TOK_IF = 82,
    TOK_ELSE = 83,
    TOK_FOR = 84,
    TOK_WHILE = 85,
    TOK_DO = 86,
    TOK_SWITCH = 87,
    TOK_RETURN = 88,
    TOK_BREAK = 89,
    TOK_CONTINUE = 90,
    TOK_DEFAULT = 91,
    TOK_CASE = 92,
    TOK_SIGNED = 93,
    TOK_NEWLINE = 104,
    TOK_CDECL = 105,
    TOK_HUGE = 106
};

enum { /* StmtKind */
    SK_EXPR = 0,
    SK_IF_TRUE = 1,
    SK_IF_FALSE = 2,
    SK_SWITCH = 3,
    SK_JUMP = 4,
    SK_LABEL = 5,
    SK_RETURN = 6,
    SK_ASM = 7,
    SK_SCOPE_BEGIN = 8,
    SK_SCOPE_END = 9
};

enum { /* CodeKind */
    CK_NONE = 0,
    CK_JMP = 1,
    CK_LABEL = 2,
    CK_JCC = 3,
    CK_JCC_SHORT = 4,
    CK_JCC_LONG = 5,
    CK_DELETED = 6,
    CK_LONG_JMP = 7,
    CK_BYTES = 8,
    CK_MARKER = 9
};

enum { /* TypeKind */
    TK_NONE = 0,
    TK_CHAR = 1,
    TK_UCHAR = 2,
    TK_SHORT = 3,
    TK_USHORT = 4,
    TK_INT = 5,
    TK_UINT = 6,
    TK_KIND7_SIZE2 = 7,
    TK_LONG = 8,
    TK_ULONG = 9,
    TK_PTR_NEAR_A = 10,
    TK_PTR_FAR_B = 11,
    TK_FLOAT = 12,
    TK_DOUBLE = 13,
    TK_LDOUBLE = 14,
    TK_KIND_F = 15,
    TK_ARRAY = 16,
    TK_KIND_11 = 17,
    TK_STRUCT = 18,
    TK_ENUM = 19,
    TK_BITFIELD = 20
};

typedef struct ModelFiles ModelFiles;
typedef struct OmfSegdefRec OmfSegdefRec;
typedef struct ModelEntry ModelEntry;
typedef struct OptionEntry OptionEntry;
typedef struct IntRange IntRange;
typedef struct MacroArg MacroArg;
typedef struct WarningEntry WarningEntry;
typedef struct SwitchCase SwitchCase;
typedef struct StmtJump StmtJump;
typedef struct DosTime DosTime;
typedef struct StmtExpr StmtExpr;
typedef struct IfState IfState;
typedef struct StmtSwitch StmtSwitch;
typedef struct StmtAsm StmtAsm;
typedef struct StmtScope StmtScope;
typedef struct Stmt Stmt;
typedef struct CmdlineDefine CmdlineDefine;
typedef struct DosDate DosDate;
typedef struct StmtCond StmtCond;

struct ModelFiles { /* 6 bytes */
    char  *startup; /* c0?.obj */
    char  *clib; /* c?.lib */
    char  *mathlib; /* math?.lib */
};

struct OmfSegdefRec { /* 10 bytes */
    unsigned char rectype; /* 0x98 SEGDEF */
    unsigned reclen; /* 7 */
    unsigned char acbp; /* 0x28 byte-aligned public / 0x48 word-aligned public */
    unsigned seg_len; /* segment length, filled in by obj_end_module */
    unsigned char name_idx; /* LNAMES index of the segment name */
    unsigned char class_idx; /* LNAMES index of the class */
    unsigned char overlay_idx;
    unsigned char checksum;
};

struct ModelEntry { /* 6 bytes */
    char *macro; /* __TINY__ ... __HUGE__ */
    unsigned char far_data;
    unsigned char far_code;
};

struct OptionEntry { /* 6 bytes */
    char letter; /* option letter after '-' */
    unsigned char also_linker; /* 1: apply_option also sets a TLINK flag (-M, -v, -y) */
    unsigned kind; /* 0: on/off flag at 'flag' ('-X-' clears); 1: handled by process_option */
    unsigned char  *flag; /* near pointer to the flag byte (kind 0) */
};

struct IntRange { /* 8 bytes */
    int32_t min;
    int32_t max;
};

struct MacroArg { /* 11 bytes */
    char *unused; /* Symbol-header slot, not set */
    struct MacroArg *next;
    char _pad0[2];
    char text; /* NUL-terminated: parameter name (pp_define) or argument text (expand_macro_call) */
};

struct WarningEntry { /* 4 bytes */
    char code[3]; /* -w code, e.g. 'amp' */
    unsigned char default_on; /* copied to warning_flags by reset_compiler_state */
};

struct SwitchCase { /* 10 bytes */
    struct SwitchCase *next;
    int value;
    struct Label *label;
};

struct StmtJump { /* 24 bytes */
    char kind;
    unsigned char sub; /* jump: condition code; asm: flag */
    struct Stmt *prev;
    struct Stmt *next;
    struct StmtJump *user_next; /* ring of jumps to the same label (head is the Label) */
    struct StmtJump *user_prev;
    int line;
    struct Label *target;
};

struct DosTime { /* 4 bytes */
    unsigned char ti_min;
    unsigned char ti_hour;
    unsigned char ti_hund;
    unsigned char ti_sec;
};

struct StmtExpr { /* 20 bytes */
    char kind;
    unsigned char sub; /* jump: condition code; asm: flag */
    struct Stmt *prev;
    struct Stmt *next;
    int line;
    int end_line; /* second line marker */
    unsigned char file; /* file index (0 = none) */
    unsigned char end_file;
    struct Node *expr;
};

struct IfState { /* 8 bytes */
    struct IfState *prev;
    unsigned state;
    unsigned line; /* line of the #if */
};

struct StmtSwitch { /* 30 bytes */
    char kind;
    unsigned char sub; /* jump: condition code; asm: flag */
    struct Stmt *prev;
    struct Stmt *next;
    int line;
    int end_line; /* second line marker */
    unsigned char file; /* file index (0 = none) */
    unsigned char end_file;
    struct Node *expr;
    int ncases;
    struct Label *default_label;
    struct SwitchCase *cases;
};

struct StmtAsm { /* 21 bytes */
    char kind;
    unsigned char sub; /* jump: condition code; asm: flag */
    struct Stmt *prev;
    struct Stmt *next;
    int line;
    int end_line; /* second line marker */
    unsigned char file; /* file index (0 = none) */
    unsigned char end_file;
    char _pad0[4];
    char text; /* NUL-terminated asm text, allocated inline */
};

struct StmtScope { /* 14 bytes */
    char kind;
    unsigned char sub; /* jump: condition code; asm: flag */
    struct Stmt *prev;
    struct Stmt *next;
    struct Scope *scope;
};

struct Stmt { /* 10 bytes */
    char kind;
    unsigned char sub; /* jump: condition code; asm: flag */
    struct Stmt *prev;
    struct Stmt *next;
};

struct CmdlineDefine { /* 5 bytes */
    struct CmdlineDefine *next;
    char text; /* 'name\0value\0' */
};

struct DosDate { /* 4 bytes */
    unsigned da_year;
    char da_day;
    char da_mon;
};

struct StmtCond { /* 24 bytes */
    char kind;
    unsigned char sub; /* jump: condition code; asm: flag */
    struct Stmt *prev;
    struct Stmt *next;
    int line;
    int end_line; /* second line marker */
    unsigned char file; /* file index (0 = none) */
    unsigned char end_file;
    struct Label *target;
    struct Node *cond;
};

/* ---- DGROUP globals */
extern struct IntRange int_kind_limits[8]; /* 3420:122c */
extern unsigned char modend_record[6]; /* 3420:1c30 */
extern struct OmfSegdefRec segdef_records[3]; /* 3420:1c36 */
extern unsigned char expr_table[63][19]; /* 3420:1ca0 */
extern unsigned char conv_table[15][15]; /* 3420:214d */
extern struct ModelEntry model_table[6]; /* 3420:2268 */
extern struct PseudoReg pseudo_regs[26]; /* 3420:228c */
extern unsigned char opt_186; /* 3420:23fc */
extern unsigned char opt_near_helpers; /* 3420:23fd */
extern unsigned char opt_float; /* 3420:23ff */
extern unsigned char opt_unsigned_char; /* 3420:2401 */
extern unsigned char opt_compile_only; /* 3420:2407 */
extern unsigned char opt_link_map; /* 3420:2408 */
extern unsigned char opt_stack_check; /* 3420:2409 */
extern unsigned char opt_debug_info; /* 3420:240a */
extern unsigned char opt_line_numbers; /* 3420:240b */
extern unsigned char opt_speed; /* 3420:240c */
extern unsigned char opt_jump_opt; /* 3420:240d */
extern unsigned char opt_reg_reuse; /* 3420:240e */
extern unsigned char opt_pascal; /* 3420:240f */
extern unsigned char opt_std_frame; /* 3420:2410 */
extern unsigned char opt_register_vars; /* 3420:2411 */
extern unsigned char opt_merge_strings; /* 3420:2412 */
extern unsigned char opt_asm_output; /* 3420:2413 */
extern unsigned char opt_via_asm; /* 3420:2415 */
extern unsigned char opt_underscores; /* 3420:2416 */
extern char *opt_zC_code_seg; /* 3420:241a */
extern char *opt_zP_code_group; /* 3420:241e */
extern char *opt_zA_code_class; /* 3420:2422 */
extern char *opt_zR_data_seg; /* 3420:2426 */
extern char *opt_zS_data_group; /* 3420:242a */
extern char *opt_zT_data_class; /* 3420:242e */
extern char *opt_zD_bss_seg; /* 3420:2432 */
extern char *opt_zG_bss_group; /* 3420:2436 */
extern char *opt_zB_bss_class; /* 3420:243a */
extern char *opt_output_dir; /* 3420:243e */
extern char *opt_object_name; /* 3420:2442 */
extern char *opt_include_dir; /* 3420:244a */
extern char *opt_exe_name; /* 3420:2452 */
extern struct OptionEntry option_table[37]; /* 3420:2456 */
extern struct ModelFiles model_files[6]; /* 3420:2562 */
extern char *opt_assembler_name; /* 3420:2586 */
extern unsigned char link_opts[36]; /* 3420:258a */
extern char op_has_effect[66]; /* 3420:2dea */
extern int invert_relop_table[6]; /* 3420:2e2c */
extern int swap_relop_table[6]; /* 3420:2e38 */
extern unsigned pending_code_size; /* 3420:2e44 */
extern unsigned queue_min_size; /* 3420:2e46 */
extern unsigned queue_max_size; /* 3420:2e48 */
extern char s_STDC___3420_2e58; /* 3420:2e58 */
extern char pp_pragma_table_init; /* 3420:2ec4 */
extern struct WarningEntry warning_table[35]; /* 3420:3578 */
extern struct KeywordEntry keywords_group0[11]; /* 3420:47d6 */
extern struct KeywordEntry keywords_group1[3]; /* 3420:4802 */
extern struct KeywordEntry keywords_group2[2]; /* 3420:480e */
extern struct KeywordEntry keywords_group3[27]; /* 3420:4816 */
extern char postop_asg_op[2]; /* 3420:49da */
extern char binop_prec[40]; /* 3420:49dc */
extern char binop_op[40]; /* 3420:4a04 */
extern char prec_assoc[16]; /* 3420:4a2c */
extern int op_flags[39]; /* 3420:4a3c */
extern unsigned char op_kind_mask[14]; /* 3420:4a8a */
extern int op_kind_msg[12]; /* 3420:4a98 */
extern unsigned char op_tbl_4ab0[66]; /* 3420:4ab0 */
extern char op_tbl_4af2[66]; /* 3420:4af2 */
extern unsigned func_line; /* 3420:4cf8 */
extern unsigned func_file; /* 3420:4cfa */
extern unsigned asm_open_segment; /* 3420:4f00 */
extern unsigned frame_reg_noted; /* 3420:4f0c */
extern char  *omf_rec_ptr; /* 3420:4f0e */
extern unsigned omf_checksum; /* 3420:4f10 */
extern struct OmfSource *omf_sources_tail; /* 3420:4f16 */
extern char *bss_seg_name; /* 3420:4f1c */
extern unsigned cur_segment; /* 3420:4f20 */
extern char *code_seg_name; /* 3420:4f22 */
extern char *data_seg_name; /* 3420:4f26 */
extern char *bss_group_name; /* 3420:4f2a */
extern char *code_group_name; /* 3420:4f9a */
extern char *data_group_name; /* 3420:4f9e */
extern char *bss_class; /* 3420:4fa2 */
extern unsigned separate_bss; /* 3420:4fa6 */
extern struct Type *type_short; /* 3420:4fa8 */
extern char *code_class; /* 3420:4fac */
extern char *data_class; /* 3420:4fb0 */
extern unsigned ds_not_dgroup; /* 3420:4fb4 */
extern char *config_text; /* 3420:4fc4 */
extern unsigned ctrl_break_count; /* 3420:4fca */
extern struct DosDate compile_date; /* 3420:4fce */
extern struct DosTime compile_time; /* 3420:4fd2 */
extern struct CmdlineDefine *cmdline_defines; /* 3420:4ff0 */
extern unsigned func_has_asm; /* 3420:4ffe */
extern unsigned jumps_changed; /* 3420:5000 */
extern unsigned building_stmt_list; /* 3420:500c */
extern char  *code_flush_ptr; /* 3420:500e */
extern char  *code_chunk_start; /* 3420:5010 */
extern struct Symbol *stklen_sym; /* 3420:5012 */
extern unsigned param_offset_base; /* 3420:5016 */
extern char  *tokbuf_ptr; /* 3420:501c */
extern struct Ident *cur_ident; /* 3420:501e */
extern struct IfState *if_stack; /* 3420:5022 */
extern unsigned pp_directive_code; /* 3420:502a */
extern struct Source *macro_source_free; /* 3420:5030 */
extern struct Source *cur_file_source; /* 3420:503c */
extern struct Type type_key; /* 3420:5040 */
extern struct Scope func_scope; /* 3420:5050 */
extern struct Symbol *cur_func; /* 3420:5066 */
extern struct Label *return_label; /* 3420:5072 */
extern unsigned func_static_base; /* 3420:5076 */
extern unsigned frame_size; /* 3420:5078 */
extern struct Type *func_return_type; /* 3420:507a */
extern unsigned char return_kinds; /* 3420:507e */
extern unsigned param_bytes; /* 3420:5080 */
extern unsigned saved_reg_bytes; /* 3420:5082 */
extern struct Stmt *stmt_head; /* 3420:5084 */
extern struct Stmt *stmt_tail; /* 3420:5088 */
extern unsigned char prologue_kind; /* 3420:508f */
extern char *param_name; /* 3420:5090 */
extern unsigned decl_call_conv; /* 3420:50ae */
extern unsigned decl_modifier5; /* 3420:50b0 */
extern char *decl_name; /* 3420:50b2 */
extern unsigned decl_line; /* 3420:50ba */
extern unsigned decl_storage_class; /* 3420:50bc */
extern unsigned decl_file; /* 3420:50be */
extern unsigned token_file; /* 3420:50c2 */
extern unsigned token_line; /* 3420:50c4 */
extern char *declarator_name; /* 3420:50d2 */
extern unsigned declarator_line; /* 3420:50d6 */
extern unsigned declarator_file; /* 3420:50d8 */
extern unsigned char warning_flags[34]; /* 3420:50da */
extern char work_buf[4096]; /* 3420:50fe */
extern char ident_buf[258]; /* 3420:72fe */
extern struct Type *type_free; /* 3420:7400 */
extern struct Type *type_int; /* 3420:7404 */
extern struct Type *type_char; /* 3420:7408 */
extern struct Type *type_int_func; /* 3420:740c */
extern struct StmtSwitch *cur_switch; /* 3420:7438 */
extern char token_pushed_back; /* 3420:743d */
extern unsigned char line_mode; /* 3420:743e */
extern char *pending_string; /* 3420:7444 */
extern struct Declarator *declarator_free; /* 3420:7448 */
extern struct OmfSource *omf_sources; /* 3420:747e */
extern unsigned static_label_count; /* 3420:7482 */
extern unsigned init_bits_pending; /* 3420:7484 */
extern unsigned init_bits_value; /* 3420:7486 */
extern unsigned init_offset; /* 3420:7488 */
extern unsigned char flags8087_defined; /* 3420:748c */
extern unsigned char need_dgroup_ref; /* 3420:748d */
extern unsigned flags8087_offset; /* 3420:748e */
extern struct CodeItem *code_head; /* 3420:7490 */
extern struct CodeItem *code_tail; /* 3420:7494 */
extern struct CodeItem *code_free; /* 3420:7498 */
extern char  *code_ptr; /* 3420:749c */
extern unsigned code_pending; /* 3420:749e */
extern unsigned char float_used; /* 3420:74a0 */
extern unsigned char model_far_code; /* 3420:74a1 */
extern unsigned char model_far_data; /* 3420:74a2 */
extern unsigned src_file_index; /* 3420:74a6 */
extern unsigned omf_source_count; /* 3420:74a8 */
extern unsigned omf_next_type_index; /* 3420:74aa */
extern unsigned char saveregs_pending; /* 3420:74ac */
extern unsigned char ident_is_disabled_macro; /* 3420:74ae */
extern struct Source *cur_source; /* 3420:74b0 */
extern unsigned arg_number; /* 3420:752e */

/* ---- far functions (near functions are module-static and are declared in their module) */
void gen_op(int insn); /* 104e:0e53 */
void gen_op_r(int insn, int reg); /* 104e:0e6e */
void gen_op_n(int insn, struct Node *dst); /* 104e:0e8d */
void gen_op_r_r(int insn, int dst, int src); /* 104e:0eac */
void gen_op_r_n(int insn, int dst, struct Node *src); /* 104e:0ecd */
void gen_op_r_nhi(int insn, int dst, struct Node *src); /* 104e:0eee */
void gen_op_nlo_nlo(int insn, struct Node *dst, struct Node *src); /* 104e:0f0f */
void gen_op_nlo(int insn, struct Node *dst); /* 104e:0f30 */
void gen_op_nhi(int insn, struct Node *dst); /* 104e:0f4f */
void gen_op_nhi_nhi(int insn, struct Node *dst, struct Node *src); /* 104e:0f6e */
void gen_arith(struct Node *opnode, struct Node *dst, struct Node *src); /* 104e:0f8f */
void gen_op_r_nlo(int insn, int dst, struct Node *src); /* 104e:0fb0 */
void gen_op_r_i(int insn, int dst, int imm); /* 104e:0fd1 */
void gen_op_n_r(int insn, struct Node *dst, int src); /* 104e:0ff2 */
void gen_op_n_n(int insn, struct Node *dst, struct Node *src); /* 104e:1013 */
void gen_op_n_i(int insn, struct Node *dst, int imm); /* 104e:1034 */
void gen_function_prologue(void); /* 120d:0003 */
void gen_return_value(struct Node *n); /* 120d:0bb9 */
void fpu_discard(int a1); /* 14f5:0092 */
void gen_fpu_push_double(void); /* 14f5:00e5 */
void gen_fpu_load_ldouble(void); /* 14f5:00f7 */
void gen_move_reg(int a1, int a2, int a3); /* 14f5:0109 */
int operand_uses_ds(struct Node *n); /* 14f5:0154 */
void gen_switch_code(struct StmtSwitch *sw); /* 14f5:0173 */
struct Node *gen_operand(struct Node *n); /* 14f5:057b */
void gen_binary_operands(struct Node * *pn1, int mask1, struct Node * *pn2, int mask2); /* 14f5:0b11 */
struct Node *gen_simple_operand(struct Node *n, int mask); /* 14f5:0cc3 */
struct Node *gen_word_operand(struct Node *n, int mask); /* 14f5:0d2a */
struct Node *gen_force_word_reg(struct Node *n, int mask); /* 14f5:0d98 */
struct Node *gen_operand_or_value(struct Node *n, int mask); /* 14f5:0dcf */
int const_operand_class(struct Node *n); /* 14f5:0e53 */
int is_reg_or_label(struct Node *n); /* 14f5:0e82 */
struct Node *gen_bitfield_op(struct Node *n, int a1); /* 14f5:1103 */
void gen_shift_const(struct Node *n, int a1, int a2); /* 14f5:12b2 */
void gen_runtime_helper_call(struct Node *n); /* 14f5:1319 */
int reg_var_register(int a1); /* 14f5:135a */
int segreg_for_modifier(int a1); /* 14f5:136f */
int flags_set_by_value(struct Node *n); /* 14f5:13a9 */
void gen_push_address(struct Node *n); /* 14f5:1463 */
void gen_fpu_stack_transfer(int a1, int a2, int a3); /* 14f5:152c */
struct Node *gen_float_binop(struct Node *n1, struct Node *n2, struct Node *n3); /* 14f5:15f9 */
struct Node *gen_float_incdec(struct Node *n1, struct Node *n2); /* 14f5:173c */
int is_long_shl16(struct Node *n1, struct Node *n2); /* 14f5:1882 */
int is_long_shr16(struct Node *n); /* 14f5:1905 */
struct Node *gen_long_helper_op(struct Node *n1, struct Node *n2, int mask); /* 14f5:197b */
struct Node *gen_long_to_int(struct Node *n, int mask); /* 14f5:1b5e */
struct Node *gen_cond_expr(struct Node *n1, struct Node *n2, struct Label *label1, struct Label *label2, int mask); /* 14f5:1c0f */
void gen_push_float_const(struct Node *n); /* 14f5:1cc8 */
void gen_store_float_const(struct Node *n1, struct Node *n2); /* 14f5:1dbf */
void fix_reg_operand_class(struct Node *n); /* 14f5:1f6a */
void gen_expr_root(struct Node *n); /* 14f5:1fb0 */
struct Type *ptrdiff_type(struct Node *n); /* 14f5:2080 */
void data_emit_byte(int a1); /* 14f5:20b1 */
void note_si_di_use(int a1); /* 14f5:20d0 */
void declare_runtime_symbol(char *name); /* 14f5:2160 */
struct Node *ref_flags8087(void); /* 14f5:21a3 */
void obj_end_module_stub(void); /* 177a:034a */
int omf_note_source_open(char *name); /* 1891:000a */
int omf_note_source_close(int index); /* 1891:00b8 */
void omf_add_line_number(int file, int line); /* 1891:01a5 */
struct OmfSource *omf_find_source(int index); /* 1891:02f1 */
void omf_write_file_info(struct OmfSource *os); /* 1891:0330 */
void omf_dump_blocks_as_db(void); /* 1891:05e8 */
void omf_add_fixup_entry(int kind, struct Node *target); /* 1891:0631 */
void omf_write_source_comment(void); /* 1891:089b */
void obj_end_module(void); /* 1891:0922 */
void omf_write_comment_e5(void); /* 1891:152b */
void omf_write_global_debug(void); /* 1891:195f */
void omf_put_data_byte(unsigned char a1); /* 1891:2118 */
void omf_add_fixup_kind3(struct Node *target); /* 1891:21b0 */
void omf_add_fixup_kind5(struct Node *target); /* 1891:21c5 */
int gen_expr_node(struct Node * *pn, int mask); /* 1abb:0006 */
int option_name_cmp(const void *a1, const void *a2); /* 1edd:02a2 */
void poll_ctrl_break(void); /* 1f7a:0aff */
void remove_cmdline_define(char *name); /* 1f7a:0c2b */
void reverse_search_paths(void); /* 1f7a:0caf */
void add_include_paths(char *list); /* 1f7a:0d59 */
void add_library_paths(char *list); /* 1f7a:0e02 */
int search_include_paths(void); /* 1f7a:0ec9 */
void define_cmdline_macros(void); /* 1f7a:0f2d */
char *dup_dir_with_slash(char *dir); /* 1f7a:0f84 */
void optimize_jumps(void); /* 20a7:000a */
void unlink_stmt(struct Stmt *s); /* 20a7:0ea3 */
void mark_expr_uses(struct Node *n); /* 2212:005b */
void stmt_emit_deferred(struct StmtExpr *s, char *file_name); /* 2212:036b */
int stmt_if_false_jump(struct Node *cond, struct Label *target, int file, int line, int end_file, int end_line); /* 2212:03b6 */
void cond_jump_false_simple(struct Node *cond, struct Label *target); /* 2212:03f6 */
int stmt_do_while_jump(struct Node *cond, struct Label *target, int file, int line, int end_file, int end_line); /* 2212:059a */
struct Node *prepare_condition(struct Node *n); /* 2212:05c5 */
int gen_cond_jump_true(struct Node *cond, struct Label *target, int file, int line, int end_file, int end_line); /* 2212:05f0 */
void stmt_label(struct Label *label); /* 2212:0a20 */
void begin_function_body(int file, int line); /* 2212:0a99 */
struct StmtScope *stmt_scope_begin(struct Scope *scope); /* 2212:0ad3 */
void stmt_scope_end(struct StmtScope *begin); /* 2212:0b10 */
int swap_relop(int a1); /* 2212:0c69 */
int tree_uses_value(struct Node *n, int a1); /* 2212:0c7c */
void code_jump(struct Label *label); /* 22e4:00f4 */
void code_label(struct Label *label); /* 22e4:0129 */
void code_flush_bytes(void); /* 22e4:01f9 */
void code_resolve_and_emit(void); /* 22e4:0248 */
void code_byte(unsigned char b); /* 22e4:05a5 */
void code_line_marker(int file, int line); /* 22e4:05e2 */
void code_marker_d(void *a1); /* 22e4:0675 */
void code_marker_e(void *a1); /* 22e4:068a */
int expand_macro_call(void); /* 2493:0006 */
int expand_builtin_macro(char *name); /* 2493:01f0 */
void pp_directive(int execute); /* 24e5:0007 */
void pp_skip_false_group(int mode, int taken); /* 24e5:0b30 */
struct Type *make_array_type(int dim, struct Type *t, int flags); /* 2668:0431 */
struct Type *make_pointer_type(struct Type *t, int a1); /* 2668:0641 */
struct Type *make_tagged_type(int kind, struct Tag *tag, int flag); /* 2668:06bc */
void parse_translation_unit(void); /* 27cf:000b */
int is_decl_specifier_start(int a1); /* 27cf:00d4 */
struct Type *parse_decl_specifiers(void); /* 27cf:0100 */
void parse_local_declaration(void); /* 27cf:095d */
void begin_function_scope(void); /* 27cf:119e */
struct Declarator *parse_declarator(int mode); /* 2ab5:000f */
struct Declarator *parse_param_declarator(void); /* 2ab5:0053 */
struct Declarator *parse_abstract_declarator(void); /* 2ab5:0086 */
struct Type *build_declarator_type(struct Declarator *d, struct Type *base); /* 2ab5:07cc */
int is_empty_declarator(struct Declarator *d); /* 2ab5:0949 */
int compile_file(char *filename); /* 2b4b:0000 */
void gen_branch_true(struct Node *cond, struct Label *target); /* 2b7c:000b */
void gen_branch_false(struct Node *cond, struct Label *target); /* 2b7c:011d */
struct Node *gen_call(struct Node *n); /* 2d2e:0005 */
void gen_push_arg_int(struct Node *n); /* 2d2e:044b */
struct Node *fold_expression(struct Node *n); /* 2d9f:000f */
struct Node *fold_tree(struct Node *n); /* 2d9f:0318 */
struct Node *fold_float_binary(struct Node *n); /* 2d9f:0a15 */
int log2_exact(uint32_t value); /* 2d9f:1516 */
struct Type *parse_type_name(void); /* 2ef5:0a8f */
int parse_constant_expr(int mode); /* 2ef5:0afb */
struct Node *expr_identifier(char *name); /* 2fbe:0049 */
struct Node *decay_array(struct Node *n); /* 2fbe:01c9 */
struct Node *build_init_assign(struct Node *n1, struct Node *n2); /* 2fbe:0ee4 */
struct Node *check_assignment_in_condition(struct Node *n); /* 2fbe:0fcc */
struct Node *convert_switch_selector(struct Node *n, struct Type *t); /* 2fbe:10cb */
struct Node *narrow_expression(struct Node *n); /* 2fbe:144e */
struct Node *convert_expr(struct Node *e, struct Type *to, int explicit, int ctx2, int ctx1); /* 2fbe:1562 */
struct Node *build_array_index(struct Node *n1, struct Node *n2); /* 2fbe:1d2c */
struct Node *build_member_access(struct Node *n, char *name); /* 2fbe:21d3 */
struct Node *build_member_ref(struct Node *n, struct Type *t, int a1); /* 2fbe:223c */
struct Node *build_call_expr(struct Node *n1, struct Node *n2); /* 2fbe:232d */
void optimize_far_pointers(struct Node *n); /* 2fbe:26ad */
int is_simple_operand(struct Node *n); /* 2fbe:292d */

#endif
