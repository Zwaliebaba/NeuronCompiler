/* globals.c - compiler state and diagnostics, separate from the host runtime. */
#include "tcc.h"

char compile_errors_fmt[] = "*** %d errors in Compile ***\n";
char fatal_str[] = "Fatal";
char in_function_fmt[] = " in function %s";
char warning_str[] = "Warning";
char error_str[] = "Error";

char  *msg_table[193] = {
    "Irreducible expression tree",
    "Register allocation failure",
    "Bad call of in-line function",
    0,
    "Unable to open input file '%s'",
    "Unable to create output file '%s'",
    "Out of memory",
    "Error writing output file",
    "Error directive: %s",
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    "No file names given",
    "Unable to create turboc.$ln",
    "Too much global data defined in file",
    "Unable to execute command '%s'",
    "May only compile one file when an output file name is given",
    "Incorrect %s option: %s",
    "File name too long",
    "Unexpected end of file in conditional started on line %d",
    "# operator not followed by macro argument name",
    "Unknown preprocessor directive: '%s'",
    "Bad file name format in include directive",
    "No file name ending",
    "Unable to open include file '%s'",
    "Mismatched number of parameters in definition",
    "Macro expansion too long",
    "Define directive needs an identifier",
    "Macro argument syntax error",
    "Invalid macro argument separator",
    "Bad undef directive syntax",
    "Misplaced elif directive",
    "Bad ifdef directive syntax",
    "Bad ifndef directive syntax",
    "Misplaced else directive",
    "Misplaced endif directive",
    0,
    0,
    0,
    "Wrong number of arguments in call of '%s'",
    "Unexpected end of file in comment started on line %d",
    "Illegal character '%c' (0x%x)",
    "Expression syntax",
    "Illegal octal digit",
    0,
    "Division by zero",
    "Cannot modify a const object",
    "Not an allowed type",
    "Type mismatch in redeclaration of '%s'",
    "Declaration needs type or storage class",
    "'%s' not an argument",
    "Ambiguous symbol '%s'",
    "Two consecutive dots",
    "Redeclaration of '%s'",
    "Undefined label '%s'",
    "Undefined symbol '%s'",
    "Improper use of a typedef symbol",
    "Lvalue required",
    "Illegal use of floating point",
    "Illegal structure operation",
    "Too much code defined in file",
    "Invalid indirection",
    "Pointer required on left side of ->",
    "Too few parameters in call",
    "Too few parameters in call to '%s'",
    "Type mismatch in parameter %d in call to '%s'",
    "Type mismatch in parameter '%s' in call to '%s'",
    "Type mismatch in parameter %d",
    "Type mismatch in parameter '%s'",
    "Extra parameter in call",
    "Extra parameter in call to %s",
    0,
    "Must take address of memory location",
    "Invalid pointer addition",
    "Illegal use of pointer",
    "Illegal pointer subtraction",
    "Incompatible type conversion",
    "Size of structure or array not known",
    "Must be addressable",
    "Enumeration constant syntax error",
    "Call of non-function",
    "Array size too large",
    "Too much auto memory in function",
    "Structure size too large",
    "Function doesn't take a variable number of arguments",
    "Too many decimal points",
    "Misplaced decimal point",
    "Too many exponents",
    "Incorrect number format",
    "Non-portable pointer assignment",
    "Non-portable pointer conversion",
    "Non-portable pointer comparison",
    0,
    "Character constant too long",
    "Unterminated string or character constant",
    "Assembler statement too long",
    "Subscripting missing ]",
    "Function call missing )",
    "Invalid use of dot",
    "Invalid use of arrow",
    "Cast syntax error",
    "Array bounds missing ]",
    "Bit field size syntax",
    "Case statement missing :",
    "Constant expression required",
    "Compound statement missing }",
    "Case outside of switch",
    "Duplicate case",
    "Too many cases",
    "Incorrect use of default",
    "Default outside of switch",
    "Too many default cases",
    "Misplaced else",
    "%s statement missing (",
    "%s statement missing )",
    "%s statement missing ;",
    "Do statement must have while",
    "Argument %d missing name",
    0,
    "Misplaced break",
    "Misplaced continue",
    "Goto statement missing label",
    "Statement missing ;",
    "Incompatible storage class",
    "Illegal parameter to '__emit__'",
    "Structure or union syntax error",
    "Declaration missing ;",
    "Enum syntax error",
    "Declaration syntax error",
    "Function definition out of place",
    "Numeric constant too large",
    "Argument list syntax error",
    "Illegal initialization",
    "Too many initializers",
    "Initializer syntax error",
    "Bit field too large",
    "Undefined structure '%s'",
    "Too many storage classes in declaration",
    "Conflicting type modifiers",
    "Too many types in declaration",
    "Could not find file '%s'",
    0,
    0,
    0,
    "Too many error or warning messages",
    "'%s' not part of structure",
    "Superfluous & with function or array",
    "Non-portable pointer conversion",
    "Non-portable pointer assignment",
    "Non-portable pointer comparison",
    "Constant out of range in comparison",
    "Zero length structure",
    "Constant is long",
    "Possible use of '%s' before definition",
    "'%s' is assigned a value which is never used",
    "'%s' declared but never used",
    "Void functions may not return a value",
    "Both return and return of a value used",
    "Function should return a value",
    "Suspicious pointer conversion",
    "Conversion may lose significant digits",
    "Unreachable code",
    "Code has no effect",
    "Parameter '%s' is never used",
    "Ambiguous operators need parentheses",
    "Possibly incorrect assignment",
    "Structure passed by value",
    "Undefined structure '%s'",
    "Unknown assembler instruction",
    "Redefinition of '%s' is not identical",
    "Restarting compile using assembly",
    "Call to function with no prototype",
    "No declaration for function '%s'",
    "Mixing pointers to signed and unsigned char",
    "Call to function '%s' with no prototype",
    "Hexadecimal or octal constant too large"
};

struct WarningEntry warning_table[35] = {
    { {'s', 't', 'r'}, 1 },
    { {'a', 'm', 'p'}, 0 },
    { {'r', 'p', 't'}, 1 },
    { {'a', 'p', 't'}, 1 },
    { {'c', 'p', 't'}, 1 },
    { {'r', 'n', 'g'}, 1 },
    { {'z', 's', 't'}, 1 },
    { {'c', 'l', 'n'}, 0 },
    { {'d', 'e', 'f'}, 1 },
    { {'a', 'u', 's'}, 1 },
    { {'u', 's', 'e'}, 0 },
    { {'v', 'o', 'i'}, 1 },
    { {'r', 'e', 't'}, 1 },
    { {'r', 'v', 'l'}, 0 },
    { {'s', 'u', 's'}, 1 },
    { {'s', 'i', 'g'}, 0 },
    { {'r', 'c', 'h'}, 1 },
    { {'e', 'f', 'f'}, 1 },
    { {'p', 'a', 'r'}, 1 },
    { {'a', 'm', 'b'}, 0 },
    { {'p', 'i', 'a'}, 1 },
    { {'s', 't', 'v'}, 0 },
    { {'s', 't', 'u'}, 1 },
    { {'a', 's', 'm'}, 0 },
    { {'d', 'u', 'p'}, 1 },
    { {'a', 's', 'c'}, 1 },
    { {'p', 'r', 'o'}, 0 },
    { {'n', 'o', 'd'}, 0 },
    { {'u', 'c', 'p'}, 0 },
    { {'p', 'r', 'o'}, 0 },
    { {'b', 'i', 'g'}, 1 },
    { {'m', 'l', 't'}, 0 },
    { {'m', 'l', 't'}, 0 },
    { {'s', 't', 'k'}, 1 },
    { "", 0 }
};


KeywordEntry keywords_group0[11] = {
    { 0x4c, "_cs" },
    { 0x4d, "_ds" },
    { 0x4e, "_es" },
    { 0x4f, "_ss" },
    { 0x34, "asm" },
    { 0x69, "cdecl" },
    { 0x4b, "far" },
    { 0x6a, "huge" },
    { 0x45, "interrupt" },
    { 0x4a, "near" },
    { 0x46, "pascal" }
};
KeywordEntry keywords_group1[3] = {
    { 0x48, "const" },
    { 0x5d, "signed" },
    { 0x49, "volatile" }
};
KeywordEntry keywords_group2[2] = {
    { 0x43, "enum" },
    { 0x44, "void" }
};
KeywordEntry keywords_group3[27] = {
    { 0x39, "auto" },
    { 0x59, "break" },
    { 0x5c, "case" },
    { 0x3a, "char" },
    { 0x5a, "continue" },
    { 0x5b, "default" },
    { 0x56, "do" },
    { 0x40, "double" },
    { 0x53, "else" },
    { 0x36, "extern" },
    { 0x3f, "float" },
    { 0x54, "for" },
    { 0x51, "goto" },
    { 0x52, "if" },
    { 0x3c, "int" },
    { 0x3e, "long" },
    { 0x38, "register" },
    { 0x58, "return" },
    { 0x3b, "short" },
    { 0x2a, "sizeof" },
    { 0x35, "static" },
    { 0x41, "struct" },
    { 0x57, "switch" },
    { 0x37, "typedef" },
    { 0x42, "union" },
    { 0x3d, "unsigned" },
    { 0x55, "while" }
};
KeywordGroup keyword_groups[4] = {
    { keywords_group0, 11 },
    { keywords_group1, 3 },
    { keywords_group2, 2 },
    { keywords_group3, 27 }
};


/* Compiler state is shared by the reconstructed pipeline and reset per unit. */
unsigned seg_size[5];
DataBlock* seg_first_block[5];
DataBlock* seg_cur_block[5];
Backend backend;
unsigned char* src_ptr;
unsigned char* src_end;
unsigned src_line;
int label_counter;
char ld_one[10] = {0, 0, 0, 0, 0, 0, 0, (char)0x80, (char)0xff, 0x3f};
int out_handle = -1;
char* out_ptr;
char out_buf[OUT_BUF_SIZE];
char* out_file_name;
char* cur_file_name;
char* cur_func_name;
int cur_line;
jmp_buf top_level_jmpbuf;
Ident* ident_hash[1024];
GotoLabel* goto_labels;
Options saved_options;
char g_tokenFloat[10];
TypeChunk* type_chunks;
TypeChunk* type_chunk_cur;
unsigned char func_flag_748b;
unsigned char flag_743c;
Scope* cur_scope;
Scope file_scope;
unsigned reg_lru_clock;
RegValue* regvalue_free;
RegValue* regvalue_list;
int asm_seen;
char* asm_text_ptr;
char asm_text_buf[480];
char regvar_level;
unsigned char cur_token;
uintptr_t token_value;
Tag* decl_params;
Tag empty_params;
unsigned char intrinsic_count;
char func_type_flags;
SearchDir* include_paths;
SearchDir* library_paths;
int have_source_files;
struct CmdlineDefine* cmdline_tail;
int loop_weight;
LoopCtx* loop_ctx_stack;
char token_num_kind;
int scope_7430;
RegLoc regtrack_key;
InsnOperand insn_dst;
InsnOperand insn_src;
unsigned sp_offset;
char* char_class_ptr;
char no_expand_next;
void* lex_source_5038;
struct OmfSource* asm_code_offset;
unsigned pending_code_size;
unsigned queue_min_size;
unsigned queue_max_size;
char s_STDC___3420_2e58;
char pp_pragma_table_init;
unsigned func_line;
unsigned func_file;
unsigned asm_open_segment;
unsigned frame_reg_noted;
char  *omf_rec_ptr;
unsigned omf_checksum;
struct OmfSource *omf_sources_tail;
char *bss_seg_name;
unsigned cur_segment;
char *code_seg_name;
char *data_seg_name;
char *bss_group_name;
char *code_group_name;
char *data_group_name;
char *bss_class;
unsigned separate_bss;
struct Type *type_short;
char *code_class;
char *data_class;
unsigned ds_not_dgroup;
char *config_text;
unsigned ctrl_break_count;
struct DosDate compile_date;
struct DosTime compile_time;
struct CmdlineDefine *cmdline_defines;
unsigned func_has_asm;
unsigned jumps_changed;
unsigned building_stmt_list;
char  *code_flush_ptr;
char  *code_chunk_start;
struct Symbol *stklen_sym;
unsigned param_offset_base;
char  *tokbuf_ptr;
struct Ident *cur_ident;
struct IfState *if_stack;
unsigned pp_directive_code;
struct Source *macro_source_free;
struct Source *cur_file_source;
struct Type type_key;
struct Scope func_scope;
struct Symbol *cur_func;
struct Label *return_label;
unsigned func_static_base;
unsigned frame_size;
struct Type *func_return_type;
unsigned char return_kinds;
unsigned param_bytes;
unsigned saved_reg_bytes;
struct Stmt *stmt_head;
struct Stmt *stmt_tail;
unsigned char prologue_kind;
char *param_name;
unsigned decl_call_conv;
unsigned decl_modifier5;
char *decl_name;
unsigned decl_line;
unsigned decl_storage_class;
unsigned decl_file;
unsigned token_file;
unsigned token_line;
char *declarator_name;
unsigned declarator_line;
unsigned declarator_file;
unsigned char warning_flags[34];
char work_buf[4096];
char ident_buf[258];
struct Type *type_free;
struct Type *type_int;
struct Type *type_char;
struct Type *type_int_func;
struct StmtSwitch *cur_switch;
char token_pushed_back;
unsigned char line_mode;
char *pending_string;
struct Declarator *declarator_free;
struct OmfSource *omf_sources;
unsigned static_label_count;
unsigned init_bits_pending;
unsigned init_bits_value;
unsigned init_offset;
unsigned char flags8087_defined;
unsigned char need_dgroup_ref;
unsigned flags8087_offset;
struct CodeItem *code_head;
struct CodeItem *code_tail;
struct CodeItem *code_free;
char  *code_ptr;
unsigned code_pending;
unsigned char float_used;
unsigned char model_far_code;
unsigned char model_far_data;
unsigned src_file_index;
unsigned omf_source_count;
unsigned omf_next_type_index;
unsigned char saveregs_pending;
unsigned char ident_is_disabled_macro;
struct Source *cur_source;
unsigned arg_number;

void CompilerResetUnit(void)
{
  memset(&work_buf, 0, sizeof work_buf);
  memset(&ident_hash, 0, sizeof ident_hash);
  memset(&out_buf, 0, sizeof out_buf);
  memset(&ident_buf, 0, sizeof ident_buf);
  memset(&type_free, 0, sizeof type_free);
  memset(&type_int, 0, sizeof type_int);
  memset(&type_char, 0, sizeof type_char);
  memset(&type_int_func, 0, sizeof type_int_func);
  memset(&type_chunks, 0, sizeof type_chunks);
  memset(&type_chunk_cur, 0, sizeof type_chunk_cur);
  memset(&label_counter, 0, sizeof label_counter);
  memset(&file_scope, 0, sizeof file_scope);
  memset(&scope_7430, 0, sizeof scope_7430);
  memset(&loop_weight, 0, sizeof loop_weight);
  memset(&loop_ctx_stack, 0, sizeof loop_ctx_stack);
  memset(&cur_switch, 0, sizeof cur_switch);
  memset(&flag_743c, 0, sizeof flag_743c);
  memset(&token_pushed_back, 0, sizeof token_pushed_back);
  memset(&line_mode, 0, sizeof line_mode);
  memset(&pending_string, 0, sizeof pending_string);
  memset(&declarator_free, 0, sizeof declarator_free);
  memset(&seg_size, 0, sizeof seg_size);
  memset(&seg_first_block, 0, sizeof seg_first_block);
  memset(&seg_cur_block, 0, sizeof seg_cur_block);
  memset(&omf_sources, 0, sizeof omf_sources);
  memset(&static_label_count, 0, sizeof static_label_count);
  memset(&init_bits_pending, 0, sizeof init_bits_pending);
  memset(&init_bits_value, 0, sizeof init_bits_value);
  memset(&init_offset, 0, sizeof init_offset);
  memset(&func_flag_748b, 0, sizeof func_flag_748b);
  memset(&flags8087_defined, 0, sizeof flags8087_defined);
  memset(&need_dgroup_ref, 0, sizeof need_dgroup_ref);
  memset(&flags8087_offset, 0, sizeof flags8087_offset);
  memset(&code_head, 0, sizeof code_head);
  memset(&code_tail, 0, sizeof code_tail);
  memset(&code_free, 0, sizeof code_free);
  memset(&code_ptr, 0, sizeof code_ptr);
  memset(&code_pending, 0, sizeof code_pending);
  memset(&float_used, 0, sizeof float_used);
  memset(&model_far_code, 0, sizeof model_far_code);
  memset(&model_far_data, 0, sizeof model_far_data);
  memset(&src_file_index, 0, sizeof src_file_index);
  memset(&omf_source_count, 0, sizeof omf_source_count);
  memset(&omf_next_type_index, 0, sizeof omf_next_type_index);
  memset(&saveregs_pending, 0, sizeof saveregs_pending);
  memset(&ident_is_disabled_macro, 0, sizeof ident_is_disabled_macro);
}
