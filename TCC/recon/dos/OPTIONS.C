/* options.c - command-line and TURBOC.CFG option parsing (TCC.EXE code segment 1edd).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code and data bytes. */

#define OPTIONS_C
#include "tcc.h"

/* _BSS 3420:4FC4-4FC9, laid out by TCC in identifier-hash order */
char *config_text;                       /* 4FC4 */
char unused_4fc8_x[2];                   /* 4FC8: unreferenced */

#define MK_FP(seg, ofs) ((void far *)(((unsigned long)(seg) << 16) | (unsigned)(ofs)))   /* as in dos.h */
#define isspace(c) (_ctype[(c) + 1] & 0x01)
#define isalpha(c) (_ctype[(c) + 1] & 0x0c)
#define isalnum(c) (_ctype[(c) + 1] & 0x0e)

/* The option block: 92 bytes from debug_gen_trace, saved and restored per file by compile.c. */
char debug_gen_trace = 0;
char opt_model = 1;
unsigned char opt_186 = 0;
unsigned char opt_near_helpers = 0;
unsigned char opt_word_align = 0;
unsigned char opt_float = 1;
char opt_keywords = 0;
unsigned char opt_unsigned_char = 0;
unsigned char opt_nested_comments = 0;
unsigned char opt_unused_2403 = 0;
unsigned char max_errors = 25;
unsigned char max_warnings = 0;
char opt_ident_length = 32;
unsigned char opt_compile_only = 0;
unsigned char opt_link_map = 0;
unsigned char opt_stack_check = 0;
unsigned char opt_debug_info = 0;
unsigned char opt_line_numbers = 0;
unsigned char opt_speed = 0;
unsigned char opt_jump_opt = 0;
unsigned char opt_reg_reuse = 0;
unsigned char opt_pascal = 0;
unsigned char opt_std_frame = 0;
unsigned char opt_register_vars = 1;
unsigned char opt_merge_strings = 0;
unsigned char opt_asm_output = 0;
unsigned char opt_unused_2414 = 0;
unsigned char opt_via_asm = 0;
unsigned char opt_underscores = 1;
unsigned char opt_unused_2417 = 0;
unsigned char opt_unused_2418 = 0;
unsigned char opt_unused_2419 = 0;
char *opt_zC_code_seg = "*";
char *opt_zP_code_group = "*";
char *opt_zA_code_class = "*";
char *opt_zR_data_seg = "*";
char *opt_zS_data_group = "*";
char *opt_zT_data_class = "*";
char *opt_zD_bss_seg = "*";
char *opt_zG_bss_group = "*";
char *opt_zB_bss_class = "*";
char *opt_output_dir = "";
char *opt_object_name = 0;
char *opt_unused_2446 = "";
char *opt_include_dir = "";
char *opt_unused_244e = 0;
char *opt_exe_name = 0;

#define FLAG(x) ((unsigned char near *)&(x))

OptionEntry option_table[37] = {
    { '1', 0, 0, FLAG(opt_186) },
    { 'A', 0, 1, 0 },
    { 'B', 0, 0, FLAG(opt_via_asm) },
    { 'C', 0, 0, FLAG(opt_nested_comments) },
    { 'D', 0, 1, 0 },
    { 'E', 0, 1, 0 },
    { 'F', 0, 0, FLAG(opt_near_helpers) },
    { 'G', 0, 0, FLAG(opt_speed) },
    { 'I', 0, 1, 0 },
    { 'K', 0, 0, FLAG(opt_unsigned_char) },
    { 'L', 0, 1, 0 },
    { 'M', 1, 0, FLAG(opt_link_map) },
    { 'N', 0, 0, FLAG(opt_stack_check) },
    { 'O', 0, 0, FLAG(opt_jump_opt) },
    { 'S', 0, 0, FLAG(opt_asm_output) },
    { 'U', 0, 1, 0 },
    { 'Z', 0, 0, FLAG(opt_reg_reuse) },
    { 'a', 0, 0, FLAG(opt_word_align) },
    { 'c', 0, 0, FLAG(opt_compile_only) },
    { 'd', 0, 0, FLAG(opt_merge_strings) },
    { 'e', 0, 1, 0 },
    { 'f', 0, 1, 0 },
    { 'g', 0, 1, 0 },
    { 'i', 0, 1, 0 },
    { 'j', 0, 1, 0 },
    { 'k', 0, 0, FLAG(opt_std_frame) },
    { 'l', 0, 1, 0 },
    { 'm', 0, 1, 0 },
    { 'n', 0, 1, 0 },
    { 'o', 0, 1, 0 },
    { 'p', 0, 0, FLAG(opt_pascal) },
    { 'r', 0, 1, 0 },
    { 'u', 0, 0, FLAG(opt_underscores) },
    { 'v', 1, 0, FLAG(opt_debug_info) },
    { 'w', 0, 1, 0 },
    { 'y', 1, 0, FLAG(opt_line_numbers) },
    { 'z', 0, 1, 0 },
};

static int near next_config_token(char *buf);
static void near apply_option(char *opt, char *where, int pass);
static void near process_option(char *opt, char *where);

char *parse_options(int argc, char **argv)
{
    char far *env;
    int fd;
    char **p;
    int i;
    char buf[130];
    char drive[3];
    char dir[68];
    char path[82];
    int size;

    for (i = argc - 1, p = argv + 1; i > 0 && **p == '-'; p++, i--)
        apply_option(*p + 1, "command line", -1);
    fd = _open("turboc.cfg", 0);
    if (fd < 0) {
        i = bdos(0x30, 0, 0);
        i &= 0xff;
        if (i >= 3) {
            env = MK_FP(_envseg, 0);
            while (*env) {
                while (*++env)
                    ;
                env++;
            }
            env += 3;
            fnsplit(env, drive, dir, 0, 0);
            fnmerge(path, drive, dir, "turboc.cfg", 0);
            fd = _open(path, 0);
        }
    }
    if (fd >= 0) {
        size = lseek(fd, 0L, 2);
        lseek(fd, 0L, 0);
        config_text = arena_alloc(size + 1);
        _read(fd, config_text, size);
        _close(fd);
        config_text[size] = 0x1a;
        for (;;) {
            i = next_config_token(buf);
            if (i == -1)
                break;
            if (buf[0] != '-') {
                max_errors = 0;
                error(34, "configuration file", buf);
                exit(1);
            } else
                apply_option(buf + 1, "configuration file", 1);
        }
    }
    for (argc--, argv++; argc > 0 && **argv == '-'; argv++, argc--)
        apply_option(*argv + 1, "command line", 0);
    opt_compile_only |= opt_asm_output;
    opt_asm_output |= opt_via_asm;
    return *argv;
}

static int near next_config_token(char *buf)
{
    int c;

    for (;;) {
        do
            c = *config_text++;
        while (isspace(c) || c == '\r');
        if (c == 0 || c == 0x1a)
            return -1;
        if (c != ';')
            break;
        while (c != 0 && c != '\n')
            c = *config_text++;
    }
    do {
        *buf++ = c;
        c = *config_text++;
    } while (!isspace(c) && c != 0 && c != '\r' && c != 0x1a);
    *buf = 0;
    return 1;
}

int option_name_cmp(void *key, void *entry)
{
    if (*(char *)key < ((OptionEntry *)entry)->letter)
        return -1;
    if (*(char *)key > ((OptionEntry *)entry)->letter)
        return 1;
    return 0;
}

static void near apply_option(char *opt, char *where, int pass)
{
    OptionEntry *e;

    if (*opt == 'I' || *opt == 'L') {
        if (pass == 0)
            return;
    } else if (pass == -1)
        return;
    e = bsearch(opt, option_table, 37, sizeof(OptionEntry), option_name_cmp);
    if (e == 0) {
        max_errors = 0;
        error(34, where, opt - 1);
        exit(1);
    }
    switch (e->kind) {
    case 0:
        if (opt[1] == '-')
            *e->flag = 0;
        else
            *e->flag = 1;
        if (e->also_linker) {
            switch (*opt) {
            case 'M':
                if (opt[1] == '-') {
                    link_opts['m' - 'a'] = 0;
                    link_opts['x' - 'a'] = 1;
                } else {
                    link_opts['m' - 'a'] = 1;
                    link_opts['x' - 'a'] = 0;
                }
                break;
            case 'v':
                if (opt[1] == '-')
                    link_opts['v' - 'a'] = 0;
                else
                    link_opts['v' - 'a'] = 1;
                break;
            case 'y':
                if (opt[1] == '-')
                    link_opts['l' - 'a'] = 0;
                else
                    link_opts['l' - 'a'] = 1;
                break;
            }
        }
        break;
    case 1:
        process_option(opt, where);
        break;
    }
}

static void near process_option(char *opt, char *where)
{
    char *name;
    char *value;
    char *p;
    char *start;
    char *zname;
    int n;
    int i;
    WarningEntry *w;

    start = opt;
    switch (*opt++) {
    case 'A':
        if (*opt == 0)
            opt_keywords = 1;
        else {
            if (*opt == 'K') {
                opt_keywords = 3;
                opt++;
            } else if (*opt == 'U') {
                opt_keywords = 2;
                opt++;
            } else if (*opt == 'T') {
                opt_keywords = 0;
                break;
            }
            if (*opt == '-')
                opt_keywords = 0;
        }
        break;
    case 'w':
        if (*opt == '-') {
            i = 0;
            opt++;
        } else {
            if (*opt == '+')
                opt++;
            i = 1;
        }
        if (*opt == 0) {
            for (w = warning_table; w->code[0]; w++)
                w->default_on = i;
        } else {
            for (w = warning_table; w->code[0]; w++)
                if (opt[0] == w->code[0] && opt[1] == w->code[1] && opt[2] == w->code[2])
                    w->default_on = i;
        }
        break;
    case 'n':
        opt_output_dir = xalloc(strlen(opt) + 1);
        strcpy(opt_output_dir, opt);
        break;
    case 'o':
        opt_object_name = xalloc(strlen(opt) + 1);
        strcpy(opt_object_name, opt);
        break;
    case 'm':
        switch (*opt) {
        case 'c':
            opt_model = 3;
            break;
        case 'h':
            opt_model = 5;
            break;
        case 'l':
            opt_model = 4;
            break;
        case 'm':
            opt_model = 2;
            break;
        case 's':
            opt_model = 1;
            break;
        case 't':
            opt_model = 0;
            break;
        default:
            goto bad;
        }
        break;
    case 'z':
        zname = xalloc(strlen(opt + 1) + 1);
        strcpy(zname, opt + 1);
        switch (*opt) {
        case 'D':
            opt_zD_bss_seg = zname;
            break;
        case 'C':
            opt_zC_code_seg = zname;
            break;
        case 'G':
            opt_zG_bss_group = zname;
            break;
        case 'A':
            opt_zA_code_class = zname;
            break;
        case 'B':
            opt_zB_bss_class = zname;
            break;
        case 'P':
            opt_zP_code_group = zname;
            break;
        case 'R':
            opt_zR_data_seg = zname;
            break;
        case 'S':
            opt_zS_data_group = zname;
            break;
        case 'T':
            opt_zT_data_class = zname;
            break;
        default:
            goto bad;
        }
        break;
    case 'D':
        name = opt;
        while (*opt) {
            for (p = opt; *p && *p != ';'; p++)
                if (*p == '\\' && p[1] != 0)
                    p += 2;
            if (*p) {
                *p = 0;
                p++;
            }
            value = "";
            for (name = opt; *opt; opt++)
                if (*opt == '=') {
                    *opt = 0;
                    opt++;
                    value = opt;
                    break;
                }
            add_cmdline_define(name, value);
            opt = p;
        }
        break;
    case 'U':
        remove_cmdline_define(opt);
        break;
    case 'I':
        add_include_paths(opt);
        opt_include_dir = "g";
        break;
    case 'i':
        n = atol(opt);
        if (n == 0 || n > 32)
            n = 32;
        opt_ident_length = n;
        break;
    case 'L':
        add_library_paths(opt);
        break;
    case 'g':
        max_warnings = atol(opt);
        break;
    case 'j':
        max_errors = atol(opt);
        break;
    case 'e':
        opt_exe_name = xalloc(strlen(opt) + 1);
        strcpy(opt_exe_name, opt);
        break;
    case 'f':
        if (*opt == '8')
            opt_float = 2;
        else if (*opt == '-')
            opt_float = 0;
        else
            opt_float = 1;
        break;
    case 'r':
        if (*opt == '-')
            opt_register_vars = 0;
        else
            opt_register_vars = 1;
        break;
    case 'E':
        opt_assembler_name = xalloc(strlen(opt) + 1);
        strcpy(opt_assembler_name, opt);
        break;
    case 'l':
        if (*opt == '-' && opt[1] == 0)
            setmem(link_opts, 36, 0);
        else
            while (*opt) {
                n = 1;
                if (*opt == '-') {
                    n = 0;
                    opt++;
                }
                if (!isalnum(*opt)) {
                bad:
                    error(34, where, start - 1);
                    break;
                }
                if (isalpha(*opt))
                    i = tolower(*opt) - 'a';
                else
                    i = *opt - '0' + 26;
                link_opts[i] = n;
                opt++;
            }
        break;
    }
}
