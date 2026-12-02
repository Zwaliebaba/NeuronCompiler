/* main.c - the compiler driver: main(), the Ctrl-Break handler, compiling, assembling and linking each file,
 * -D/-U/-I/-L lists (TCC.EXE code segment 1f7a).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code and data bytes. */

#include "tcc.h"

/* _BSS 3420:4FCA-4FF3, laid out by TCC in identifier-hash order */
unsigned ctrl_break_count;               /* 4FCA */
char unused_4fcc_2[2];                   /* 4FCC: unreferenced */
struct DosDate cur_date;                 /* 4FCE */
struct DosTime cur_time;                 /* 4FD2 */
int any_failed;                          /* 4FD6 */
char unused_buf_4fd8[4];                 /* 4FD8: unreferenced */
SearchDir *inc_paths;                    /* 4FDC */
SearchDir *lib_paths;                    /* 4FE0 */
struct CmdlineDefine *cmdline_tail;      /* 4FE4 */
void *int18_vector;                      /* 4FE8 */
void *int23_vector;                      /* 4FEC */
struct CmdlineDefine *cmdline_macros;    /* 4FF0 */

#define FN_EXTENSION 2            /* fnsplit() flag, as in dir.h */

typedef struct ExecBlock {        /* DOS EXEC (int 21h/4Bh) parameter block */
    unsigned envseg;
    char *cmdtail;
    char *fcb1;
    char *fcb2;
} ExecBlock;

ModelFiles model_files[6] = {
    { "c0t.obj", "cs.lib", "maths.lib" },
    { "c0s.obj", "cs.lib", "maths.lib" },
    { "c0m.obj", "cm.lib", "mathm.lib" },
    { "c0c.obj", "cc.lib", "mathc.lib" },
    { "c0l.obj", "cl.lib", "mathl.lib" },
    { "c0h.obj", "ch.lib", "mathh.lib" },
};
char *opt_assembler_name = "tasm.exe";
unsigned char link_opts[36] = { 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 };
char version_signature[] = "``````TC2.0 ";
char banner[] = "Turbo C  Version 2.0  Copyright (c) 1987, 1988 Borland International\r\n";
char available_memory_fmt[] = "\r\n\tAvailable memory %ld\r\n";
int link_needed = 0;
char usage_text[] =
    "Syntax is: TCC [ options ] file[s]       * = default; -x- = turn switch x off\r\n"
    "  -1      80186/286 Instructions          -A      Disable non-ANSI extensions\r\n"
    "  -B      Compile via assembly            -C      Allow nested comments\r\n"
    "  -Dxxx   Define macro                    -Exxx   Alternate assembler name\r\n"
    "  -G      Generate for speed              -Ixxx   Include files directory\r\n"
    "  -K      Default char is unsigned        -Lxxx   Libraries directory\r\n"
    "  -M      Generate link map               -N      Check stack overflow\r\n"
    "  -O      Optimize jumps                  -S      Produce assembly output\r\n"
    "  -Uxxx   Undefine macro                  -Z      Optimize register usage\r\n"
    "  -a      Generate word alignment         -c      Compile only\r\n"
    "  -d      Merge duplicate strings         -exxx   Executable file name\r\n"
    "  -f    * Floating point emulator         -f87    8087 floating point\r\n"
    "  -gN     Stop after N warnings           -iN     Maximum identifier length N\r\n"
    "  -jN     Stop after N errors             -k      Standard stack frame\r\n"
    "  -lx     Pass option x to linker         -mc     Compact Model\r\n"
    "  -mh     Huge Model                      -ml     Large Model\r\n"
    "  -mm     Medium Model                    -ms   * Small Model\r\n"
    "  -mt     Tiny Model                      -nxxx   Output file directory\r\n"
    "  -oxxx   Object file name                -p      Pascal calls\r\n"
    "  -r    * Register variables              -u    * Underscores on externs\r\n"
    "  -v      Source level debugging          -w      Enable all warnings\r\n"
    "  -wxxx   Enable warning xxx              -w-xxx  Disable warning xxx\r\n"
    "  -y      Produce line number info        -zxxx   Set segment names";

static void near print_string(char *s);
static int near compile_source_cb(char *filename);
static char *near add_default_ext(char *name, char *ext);
static void near add_command_line_file(char *arg);
static void near compile_file_and_report(char *filename);
static void near resp_puts(char *s);
static void near resp_put_path(char *path);
static int near resp_add_object_cb(char *filename);
static void near add_link_file(char *arg);
static int near resp_add_library_cb(char *filename);
static void near link_program(int nfiles, char **files);
static int near is_lib_file(char *name);
static int near run_program(char *prog, char *cmdtail);
static int near for_each_file(char *pattern, int (near *callback)(char *));
static void near strip_extension(char *path);
static void near usage(void);
static void near error_exit(int msgno);
static void near add_search_paths(char *list, SearchDir **head);
static void near find_library(char *name, int try_cwd);

/* int 23h: restore int 18h, remove the output file and return with carry set, so that DOS ends the program. */
void huge ctrl_break_handler(void)
{
    setvect(0x18, int18_vector);
    out_abort();
    set_carry();
}

int cdecl main(int argc, char **argv)
{
    char **files;
    int nfiles;

    int18_vector = getvect(0x18);
    setvect(0x18, int18_dispatch);
    getdate(&cur_date);
    gettime(&cur_time);
    print_string(banner);
    if (argc == 1)
        usage();
    int23_vector = getvect(0x23);
    setvect(0x23, ctrl_break_handler);
    if (setjmp(toplevel_jmpbuf))
        exit(1);
    parse_options(argc, argv);
    if (opt_object_name)
        opt_object_name = add_default_ext(opt_object_name, opt_via_asm == 0 && opt_asm_output ? ".asm" : ".obj");
    reverse_search_paths();
    for (argc--, argv++; argc > 0 && **argv == '-'; argv++, argc--)
        ;
    if (argc == 0)
        error_exit(29);
    nfiles = argc;
    files = argv;
    for (; argc > 0; argv++, argc--)
        add_command_line_file(*argv);
    link_program(nfiles, files);
    arena_release_all();
    printf(available_memory_fmt, mem_low_water);
    exit(any_failed ? 1 : 0);
}

static void near print_string(char *s)
{
    _write(1, s, strlen(s));
}

static int near compile_source_cb(char *filename)
{
    char ext[5];
    char name[9];

    fnsplit(filename, 0, 0, name, ext);
    if (stricmp(ext, ".obj") == 0) {
        strip_extension(filename);
        if (opt_exe_name == 0) {
            opt_exe_name = xalloc(strlen(filename) + 1);
            strcpy(opt_exe_name, filename);
        }
    } else {
        print_string(filename);
        print_string(":\r\n");
        if (stricmp(ext, ".asm") == 0)
            run_assembler(filename, 0, 1);
        else
            compile_file_and_report(filename);
        strip_extension(filename);
        if (opt_exe_name == 0) {
            opt_exe_name = xalloc(strlen(name) + 1);
            strcpy(opt_exe_name, name);
        }
    }
    return 1;
}

static char *near add_default_ext(char *name, char *ext)
{
    char *p;

    if ((fnsplit(name, 0, 0, 0, 0) & FN_EXTENSION) == 0) {
        p = xalloc(strlen(name) + strlen(ext) + 1);
        strcpy(p, name);
        strcat(p, ext);
        name = p;
    }
    return name;
}

static void near add_command_line_file(char *arg)
{
    int save;

    if (is_lib_file(arg) == 0) {
        arg = add_default_ext(arg, ".c");
        if (for_each_file(arg, compile_source_cb) < 0) {
            save = max_errors;
            max_errors = 0;
            error(157, arg);
            any_failed = 1;
            max_errors = save;
        }
    }
}

void run_assembler(char *file, int remove_src, int ignore_objname)
{
    char cmdline[130];
    char src[82];
    char name[9];
    char near *p;
    int status;
    register char near *cmd;
    register char near *model;

    cmd = (char near *)(cmdline + 1);
    strncpy(src, file, 80);
    fnsplit(file, 0, 0, name, 0);
    strip_extension(file);
    strcpy(cmd, file);
    switch (opt_model) {
    case 0:
        model = "/D__TINY__ ";
        break;
    case 1:
        model = "/D__SMALL__ ";
        break;
    case 2:
        model = "/D__MEDIUM__ ";
        break;
    case 3:
        model = "/D__COMPACT__ ";
        break;
    case 4:
        model = "/D__LARGE__ ";
        break;
    case 5:
        model = "/D__HUGE__ ";
        break;
    }
    strcat(cmd, model);
    if (opt_pascal)
        strcat(cmd, "/D__PASCAL__ ");
    else
        strcat(cmd, "/D__CDECL__ ");
    strcat(cmd, opt_float == 1 ? (char near *)"/e" : (char near *)"/r");
    strcat(cmd, "/ml,");
    if (ignore_objname == 0 && opt_object_name)
        strcat(cmd, opt_object_name);
    else {
        p = cmd + strlen(cmd);
        strcat(cmd, opt_output_dir);
        path_add_backslash(p);
        strcat(cmd, name);
    }
    strcat(cmd, "  ;");
    status = run_program(opt_assembler_name, cmdline);
    if (status == 11)
        exit(1);
    if (status)
        any_failed = 1;
    else if (remove_src)
        unlink(src);
}

static void near compile_file_and_report(char *filename)
{
    int r;

    r = compile_file(filename);
    if (r || error_count) {
        printf(compile_errors_fmt, error_count);
        any_failed = 1;
    }
}

static void near resp_puts(char *s)
{
    while (*s)
        out_putc(*s++);
}

static void near resp_put_path(char *path)
{
    char *s;

    s = path;
    for (; *path; path++)
        if (*path == '/')
            *path = '\\';
    resp_puts(s);
}

static int near resp_add_object_cb(char *filename)
{
    char ext[5];
    char name[9];

    fnsplit(filename, 0, 0, name, ext);
    if (stricmp(ext, ".obj") == 0) {
        strip_extension(filename);
        resp_puts("+\r\n");
        resp_put_path(filename);
    } else {
        resp_puts("+\r\n");
        strcpy(work_buf, opt_output_dir);
        path_add_backslash(work_buf);
        resp_put_path(work_buf);
        resp_put_path(name);
    }
    return 1;
}

static void near add_link_file(char *arg)
{
    if (is_lib_file(arg))
        link_needed = 1;
    else {
        arg = add_default_ext(arg, ".c");
        for_each_file(arg, resp_add_object_cb);
    }
}

static int near resp_add_library_cb(char *filename)
{
    resp_put_path(filename);
    resp_puts("+\r\n");
    return 1;
}

static void near link_program(int nfiles, char **files)
{
    char **f;
    int i;
    int n;

    if (opt_compile_only)
        return;
    if (any_failed > 0)
        return;
    i = out_create("turboc.$ln");
    if (i < 0)
        error_exit(30);
    find_library(model_files[opt_model].startup, 0);
    resp_put_path(work_buf);
    n = nfiles;
    f = files;
    for (; nfiles > 0; files++, nfiles--)
        add_link_file(*files);
    resp_puts("\r\n");
    strcpy(work_buf, opt_output_dir);
    path_add_backslash(work_buf);
    resp_put_path(work_buf);
    resp_put_path(opt_exe_name);
    resp_puts("\r\n");
    for (i = 0; i < 26; i++)
        if (link_opts[i]) {
            out_putc('/');
            out_putc(i + 'a');
        }
    for (; i < 36; i++)
        if (link_opts[i]) {
            out_putc('/');
            out_putc(i - 26 + '0');
        }
    resp_puts("\r\n");
    if (link_needed)
        for (; n > 0; f++, n--)
            if (is_lib_file(*f)) {
                find_library(*f, 1);
                for_each_file(work_buf, resp_add_library_cb);
            }
    if (opt_float) {
        if (opt_float == 1)
            find_library("EMU.LIB", 0);
        else
            find_library("FP87.LIB", 0);
        resp_put_path(work_buf);
        resp_puts("+\r\n");
        find_library(model_files[opt_model].mathlib, 0);
        resp_put_path(work_buf);
        resp_puts("+\r\n");
    }
    find_library(model_files[opt_model].clib, 0);
    resp_put_path(work_buf);
    out_close();
    i = run_program("tlink.exe", " @turboc.$ln");
    unlink("turboc.$ln");
    if (i >= 1)
        any_failed = 1;
}

static int near is_lib_file(char *name)
{
    char ext[5];
    int flags;

    flags = fnsplit(name, 0, 0, 0, ext);
    if ((flags & FN_EXTENSION) && stricmp(ext, ".lib") == 0)
        return 1;
    return 0;
}

static int near run_program(char *prog, char *cmdtail)
{
    char *path;
    ExecBlock blk;
    int r;

    release_memory_for_exec();
    *cmdtail = strlen(cmdtail + 1);
    setmem(&blk, sizeof blk, 0);
    blk.envseg = _envseg;
    blk.cmdtail = cmdtail;
    path = searchpath(prog);
    if (path == 0) {
        max_errors = 0;
        error(32, prog);
        exit(1);
    }
    setvect(0x23, int23_vector);
    setvect(0x18, int18_vector);
    r = __dos_exec(path, 0, &blk);
    setvect(0x18, int18_dispatch);
    setvect(0x23, ctrl_break_handler);
    reclaim_memory_after_exec();
    if ((r & 0xff00) == 0x100 || (r & 0xff00) == 0x200)
        exit(1);
    if (r < 0) {
        max_errors = 0;
        error(32, prog);
        exit(1);
    }
    return r;
}

static int near for_each_file(char *pattern, int (near *callback)(char *))
{
    struct ffblk ff;
    char path[82];
    char drive[3];
    char dir[68];
    char *p;

    if (findfirst(pattern, &ff, 0) < 0)
        return -1;
    fnsplit(pattern, drive, dir, 0, 0);
    do {
        fnmerge(path, drive, dir, ff.ff_name, 0);
        for (p = path; *p; p++)
            *p = tolower(*p);
        if (callback(path) == 0)
            return 0;
    } while (findnext(&ff) >= 0);
    return 1;
}

static void near strip_extension(char *path)
{
    if (fnsplit(path, 0, 0, 0, 0) & FN_EXTENSION)
        *strrchr(path, '.') = 0;
}

static void near usage(void)
{
    print_string(usage_text);
    exit(0);
}

static void near error_exit(int msgno)
{
    max_errors = 0;
    error(msgno);
    exit(1);
}

void poll_ctrl_break(void)
{
    ctrl_break_count++;
    if (ctrl_break_count > 200) {
        bdos(0x0b, 0, 0);
        ctrl_break_count = 0;
    }
}

void add_cmdline_define(char *name, char *value)
{
    CmdlineDefine *d;
    char *p;

    for (d = cmdline_macros; d; d = d->next)
        if (strcmp(name, &d->text) == 0) {
            warning(186, name);
            return;
        }
    d = xalloc(strlen(name) + strlen(value) + 7);
    p = &d->text;
    strcpy(p, name);
    p += strlen(p) + 1;
    strcpy(p, value);
    strcat(p, " ");
    if (cmdline_macros)
        cmdline_tail->next = d;
    else
        cmdline_macros = d;
    cmdline_tail = d;
    d->next = 0;
}

void remove_cmdline_define(char *name)
{
    CmdlineDefine *d;
    CmdlineDefine *prev;

    prev = 0;
    for (d = cmdline_macros; d; prev = d, d = d->next)
        if (strcmp(name, &d->text) == 0) {
            if (prev)
                prev->next = d->next;
            else
                cmdline_macros = d->next;
            return;
        }
}

void reverse_search_paths(void)
{
    SearchDir *d;
    SearchDir *next;

    d = inc_paths;
    inc_paths = 0;
    while (d) {
        next = d->next;
        d->next = inc_paths;
        inc_paths = d;
        d = next;
    }
    d = lib_paths;
    lib_paths = 0;
    while (d) {
        next = d->next;
        d->next = lib_paths;
        lib_paths = d;
        d = next;
    }
}

void add_include_paths(char *list)
{
    add_search_paths(list, &inc_paths);
}

static void near add_search_paths(char *list, SearchDir **head)
{
    SearchDir *d;
    char *p;

    p = list;
    while (*list) {
        while (*p && *p != ';')
            p++;
        if (*p) {
            *p = 0;
            p++;
        }
        d = xalloc(sizeof(SearchDir));
        d->dir = dup_dir_with_slash(list);
        d->next = *head;
        *head = d;
        list = p;
    }
}

void add_library_paths(char *list)
{
    add_search_paths(list, &lib_paths);
}

static void near find_library(char *name, int try_cwd)
{
    SearchDir *d;
    struct ffblk ff;

    if (name[1] != ':' && *name != '\\' && *name != '/' && (try_cwd == 0 || findfirst(name, &ff, 0) < 0))
        for (d = lib_paths; d; d = d->next) {
            strcpy(work_buf, d->dir);
            strcat(work_buf, name);
            if (findfirst(work_buf, &ff, 0) >= 0)
                return;
        }
    strcpy(work_buf, name);
}

int search_include_paths(void)
{
    SearchDir *d;

    for (d = inc_paths; d; d = d->next) {
        strcpy(work_buf, d->dir);
        strcat(work_buf, ident_buf);
        if (open_source_file(work_buf))
            return 1;
    }
    return 0;
}

void define_cmdline_macros(void)
{
    CmdlineDefine *d;
    char *name;

    for (d = cmdline_macros; d; d = d->next) {
        name = &d->text;
        define_macro(name, name + strlen(name) + 1, -1);
    }
}

char *dup_dir_with_slash(char *dir)
{
    char *p;
    int slash;

    p = dir + strlen(dir);
    if (p == dir || p[-1] == '/' || p[-1] == '\\' || p[-1] == ':')
        slash = 0;
    else
        slash = 1;
    p = xalloc(strlen(dir) + slash + 1);
    strcpy(p, dir);
    if (slash)
        strcat(p, "\\");
    return p;
}
