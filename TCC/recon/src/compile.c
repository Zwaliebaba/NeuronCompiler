/* compile.c - per-file compile driver (TCC.EXE code segment 2b4b).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:74B0-752B, laid out by TCC in identifier-hash order */
struct Source *cur_source;               /* 74B0 */
char *out_file_name;                     /* 74B4 */
long mem_at_start;                       /* 74B8 */
Options saved_options;                   /* 74BC */
jmp_buf toplevel_jmpbuf;                 /* 7518 */

/* _DATA 3420:47C4-4999 */
char tcinst_area[18] = "$*$*$*\1\17\0\2TURBOC"; /* 47C4: patch area located by TCINST, never referenced */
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

/* _BSS 3420:74B0-752B, laid out by TCC in identifier-hash order */
struct Source *cur_source;               /* 74B0 */
char *out_file_name;                     /* 74B4 */
long mem_at_start;                       /* 74B8 */
Options saved_options;                   /* 74BC */
jmp_buf toplevel_jmpbuf;                 /* 7518 */

static void near begin_compile(char *filename);
static void near reset_compiler_state(void);

int compile_file(char *filename)
{
    int result;

    heap_mark();
    saved_options = debug_gen_trace;
    result = setjmp(toplevel_jmpbuf);
    if (result != 0) {
        if (cur_file_source != 0)
            do
                ;
            while (close_source_file(1));
        if (result == 1 || result == 4) {
            out_abort();
            heap_reset_to_mark();
            if (result == 1)
                result = 2;
            else
                result = 3;
            goto done;
        }
        out_abort();
        opt_asm_output = opt_via_asm = 1;
    }
    begin_compile(filename);
    parse_translation_unit();
    check_file_scope_symbols();
    (*backend.end_module)();
    if (error_count != 0) {
        out_abort();
        result = 2;
        heap_reset_to_mark();
    } else {
        out_close();
        result = 0;
        heap_reset_to_mark();
        if (opt_via_asm)
            run_assembler(out_file_name, 1, 0);
    }
done:
    debug_gen_trace = saved_options;
    cur_file_name = 0;
    source_line = 0;
    return result;
}

static void near begin_compile(char *filename)
{
    char name[10];
    char ext[6];
    char path[16];

    mem_at_start = mem_available();
    reset_compiler_state();
    first_func_x748b = 1;
    omf_type_no = 0x18;
    cur_file_name = filename;
    fnsplit(filename, 0, 0, name, ext);
    fnmerge(path, 0, 0, name, ext);
    cur_source = 0;
    lex_init();
    open_source_file(filename);
    if (cur_source == 0)
        fatal(4, filename);
    init_predefined_symbols(name, path);
    (*backend.write_file_record)();
    define_cmdline_macros();
}

static void near reset_compiler_state(void)
{
    int i;
    register int n;
    KeywordEntry *p;

    cur_func_name = 0;
    error_count = 0;
    message_count = 0;
    for (i = 0; i <= 33; i++)
        warning_switches[i] = warning_table[i].default_on;
    setmem(ident_tab, 0x1000, 0);
    setmem(work_buf, 0x23b2, 0);
    cur_scope = 0;
    loop_weight = 1;
    firstpassflag = 1;
    for (i = opt_keywords; i <= 3; i++) {
        p = keyword_groups[i].entries;
        for (n = keyword_groups[i].count; n != 0; n--) {
            intern_name(p->name, p->token);
            p++;
        }
    }
    curtypepool = type_list = xalloc(0x288);
    type_list->next = 0;
    type_list->prev = 0;
    type_free = (Type *)type_list;
    type_int = basic_type(5, 0);
    type_char = basic_type(opt_unsigned_char ? 2 : 1, 0);
}

void strupr(char *s)
{
    if (s != 0)
        while (*s) {
            *s = toupper(*s);
            s++;
        }
}
