/* compile.c - per-file compile driver (TCC.EXE code segment 2b4b).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

static void near begin_compile(char *filename);
static void near reset_compiler_state(void);

int compile_file(char *filename)
{
    int result;

    heap_mark();
    saved_options = debug_gen_trace;
    result = setjmp(top_level_jmpbuf);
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
    src_line = 0;
    return result;
}

static void near begin_compile(char *filename)
{
    char name[10];
    char ext[6];
    char path[16];

    mem_at_start = mem_available();
    reset_compiler_state();
    func_flag_748b = 1;
    omf_next_type_index = 0x18;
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
        warning_flags[i] = warning_table[i].default_on;
    setmem(ident_hash, 0x1000, 0);
    setmem(work_buf, 0x23b2, 0);
    cur_scope = 0;
    loop_weight = 1;
    flag_743c = 1;
    for (i = opt_keywords; i <= 3; i++) {
        p = keyword_groups[i].entries;
        for (n = keyword_groups[i].count; n != 0; n--) {
            intern_name(p->name, p->token);
            p++;
        }
    }
    type_chunk_cur = type_chunks = xalloc(0x288);
    type_chunks->next = 0;
    type_chunks->prev = 0;
    type_free = (Type *)type_chunks;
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
