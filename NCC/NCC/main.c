/* main.c - the compiler driver: main(), the Ctrl-Break handler, compiling, assembling and linking each file,
 * -D/-U/-I/-L lists (TCC.EXE code segment 1f7a).
 * Derived from the reconstructed compiler; adapted for the native NCC host build. */

#include "tcc.h"

#define FN_EXTENSION 2            /* fnsplit() flag, as in dir.h */

ModelFiles model_files[6] = {
  {"c0t.obj", "cs.lib", "maths.lib"},
  {"c0s.obj", "cs.lib", "maths.lib"},
  {"c0m.obj", "cm.lib", "mathm.lib"},
  {"c0c.obj", "cc.lib", "mathc.lib"},
  {"c0l.obj", "cl.lib", "mathl.lib"},
  {"c0h.obj", "ch.lib", "mathh.lib"},
};
char* opt_assembler_name = "tasm.exe";
unsigned char link_opts[36] = {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1};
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

static void print_string(char* s);
static int compile_source_cb(char* filename);
static char* add_default_ext(char* name, char* ext);
static void add_command_line_file(char* arg);
static void compile_file_and_report(char* filename);
static void resp_puts(char* s);
static void resp_put_path(char* path);
static int resp_add_object_cb(char* filename);
static void add_link_file(char* arg);
static int resp_add_library_cb(char* filename);
static void link_program(int nfiles, char** files);
static int is_lib_file(char* name);
static int run_program(char* prog, char* cmdtail);
static int for_each_file(char* pattern, int (*callback)(char*));
static void strip_extension(char* path);
static void usage(void);
static void error_exit(int msgno);
static void add_search_paths(char* list, SearchDir** head);
static void find_library(char* name, int try_cwd);

int main(int argc, char** argv)
{
  char** files;
  int nfiles;

  OsInit();
  OsGetCompileTime(&compile_date, &compile_time);
  print_string(banner);
  if (argc == 1)
    usage();
  if (setjmp(top_level_jmpbuf))
    exit(1);
  parse_options(argc, argv);
  if (opt_object_name)
    opt_object_name = add_default_ext(opt_object_name, opt_via_asm == 0 && opt_asm_output ? ".asm" : ".obj");
  reverse_search_paths();
  for (argc--, argv++; argc > 0 && **argv == '-'; argv++, argc--);
  if (argc == 0)
    error_exit(29);
  nfiles = argc;
  files = argv;
  for (; argc > 0; argv++, argc--)
    add_command_line_file(*argv);
  link_program(nfiles, files);
  MemoryRelease();
  exit(have_source_files ? 1 : 0);
}

static void print_string(char* s)
{
  OsWrite(1, s, strlen(s));
}

static int compile_source_cb(char* filename)
{
  char ext[OS_PATH_BYTES];
  char name[OS_PATH_BYTES];

  OsSplitPath(filename, 0, 0, name, ext);
  if (OsComparePath(ext, ".obj") == 0)
  {
    strip_extension(filename);
    if (opt_exe_name == 0)
    {
      opt_exe_name = MemoryAlloc(strlen(filename) + 1);
      strcpy(opt_exe_name, filename);
    }
  }
  else
  {
    print_string(filename);
    print_string(":\r\n");
    if (OsComparePath(ext, ".asm") == 0)
      run_assembler(filename, 0, 1);
    else
      compile_file_and_report(filename);
    strip_extension(filename);
    if (opt_exe_name == 0)
    {
      opt_exe_name = MemoryAlloc(strlen(name) + 1);
      strcpy(opt_exe_name, name);
    }
  }
  return 1;
}

static char* add_default_ext(char* name, char* ext)
{
  char* p;

  if ((OsSplitPath(name, 0, 0, 0, 0) & FN_EXTENSION) == 0)
  {
    p = MemoryAlloc(strlen(name) + strlen(ext) + 1);
    strcpy(p, name);
    strcat(p, ext);
    name = p;
  }
  return name;
}

static void add_command_line_file(char* arg)
{
  int save;
  if (is_lib_file(arg) == 0)
  {
    arg = add_default_ext(arg, ".c");
    if (for_each_file(arg, compile_source_cb) < 0)
    {
      save = max_errors;
      max_errors = 0;
      error(157, arg);
      have_source_files = 1;
      max_errors = save;
    }
  }
}

void run_assembler(char* file, int remove_src, int ignore_objname)
{
  char cmdline[130];
  char src[OS_PATH_BYTES];
  char name[OS_PATH_BYTES];
  char* p;
  int status;
  register char* cmd;
  register char* model;

  cmd = (char*)(cmdline + 1);
  strncpy(src, file, 80);
  OsSplitPath(file, 0, 0, name, 0);
  strip_extension(file);
  strcpy(cmd, file);
  switch (opt_model)
  {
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
  strcat(cmd, opt_float == 1 ? (char*)"/e" : (char*)"/r");
  strcat(cmd, "/ml,");
  if (ignore_objname == 0 && opt_object_name)
    strcat(cmd, opt_object_name);
  else
  {
    p = cmd + strlen(cmd);
    strcat(cmd, opt_output_dir);
    OsPathAddSlash(p);
    strcat(cmd, name);
  }
  strcat(cmd, "  ;");
  status = run_program(opt_assembler_name, cmdline);
  if (status == 11)
    exit(1);
  if (status)
    have_source_files = 1;
  else if (remove_src)
    OsRemove(src);
}

static void compile_file_and_report(char* filename)
{
  int r;

  r = compile_file(filename);
  if (r || error_count)
  {
    printf(compile_errors_fmt, error_count);
    have_source_files = 1;
  }
}

static void resp_puts(char* s)
{
  while (*s)
    out_putc(*s++);
}

static void resp_put_path(char* path)
{
  char* s;

  s = path;
  for (; *path; path++)
    if (*path == '/')
      *path = '\\';
  resp_puts(s);
}

static int resp_add_object_cb(char* filename)
{
  char ext[OS_PATH_BYTES];
  char name[OS_PATH_BYTES];

  OsSplitPath(filename, 0, 0, name, ext);
  if (OsComparePath(ext, ".obj") == 0)
  {
    strip_extension(filename);
    resp_puts("+\r\n");
    resp_put_path(filename);
  }
  else
  {
    resp_puts("+\r\n");
    strcpy(work_buf, opt_output_dir);
    OsPathAddSlash(work_buf);
    resp_put_path(work_buf);
    resp_put_path(name);
  }
  return 1;
}

static void add_link_file(char* arg)
{
  if (is_lib_file(arg))
    link_needed = 1;
  else
  {
    arg = add_default_ext(arg, ".c");
    for_each_file(arg, resp_add_object_cb);
  }
}

static int resp_add_library_cb(char* filename)
{
  resp_put_path(filename);
  resp_puts("+\r\n");
  return 1;
}

static void link_program(int nfiles, char** files)
{
  char** f;
  int i;
  int n;

  if (opt_compile_only)
    return;
  if (have_source_files > 0)
    return;
  i = out_create("turboc.$ln");
  if (i < 0)
    error_exit(30);
  find_library(model_files[(unsigned char)opt_model].startup, 0);
  resp_put_path(work_buf);
  n = nfiles;
  f = files;
  for (; nfiles > 0; files++, nfiles--)
    add_link_file(*files);
  resp_puts("\r\n");
  strcpy(work_buf, opt_output_dir);
  OsPathAddSlash(work_buf);
  resp_put_path(work_buf);
  resp_put_path(opt_exe_name);
  resp_puts("\r\n");
  for (i = 0; i < 26; i++)
    if (link_opts[i])
    {
      out_putc('/');
      out_putc(i + 'a');
    }
  for (; i < 36; i++)
    if (link_opts[i])
    {
      out_putc('/');
      out_putc(i - 26 + '0');
    }
  resp_puts("\r\n");
  if (link_needed)
    for (; n > 0; f++, n--)
      if (is_lib_file(*f))
      {
        find_library(*f, 1);
        for_each_file(work_buf, resp_add_library_cb);
      }
  if (opt_float)
  {
    if (opt_float == 1)
      find_library("EMU.LIB", 0);
    else
      find_library("FP87.LIB", 0);
    resp_put_path(work_buf);
    resp_puts("+\r\n");
    find_library(model_files[(unsigned char)opt_model].mathlib, 0);
    resp_put_path(work_buf);
    resp_puts("+\r\n");
  }
  find_library(model_files[(unsigned char)opt_model].clib, 0);
  resp_put_path(work_buf);
  out_close();
  i = run_program("tlink.exe", " @turboc.$ln");
  OsRemove("turboc.$ln");
  if (i >= 1)
    have_source_files = 1;
}

static int is_lib_file(char* name)
{
  char ext[OS_PATH_BYTES];
  int flags;

  flags = OsSplitPath(name, 0, 0, 0, ext);
  if ((flags & FN_EXTENSION) && OsComparePath(ext, ".lib") == 0)
    return 1;
  return 0;
}

static int run_program(char* prog, char* cmdtail)
{
  int result = OsRunProgram(prog, cmdtail + 1);
  if (result < 0)
  {
    max_errors = 0;
    error(32, prog);
    exit(1);
  }
  return result;
}

static int for_each_file(char* pattern, int (*callback)(char*))
{
  return OsForEachFile(pattern, callback);
}

static void strip_extension(char* path)
{
  if (OsSplitPath(path, 0, 0, 0, 0) & FN_EXTENSION)
    *strrchr(path, '.') = 0;
}

static void usage(void)
{
  print_string(usage_text);
  exit(0);
}

static void error_exit(int msgno)
{
  max_errors = 0;
  error(msgno);
  exit(1);
}

void poll_ctrl_break(void)
{
  OsPollInterrupt();
}

void add_cmdline_define(char* name, char* value)
{
  CmdlineDefine* d;
  char* p;

  for (d = cmdline_defines; d; d = d->next)
    if (strcmp(name, &d->text) == 0)
    {
      warning(186, name);
      return;
    }
  d = MemoryAlloc(sizeof(CmdlineDefine) + strlen(name) + strlen(value) + 2);
  p = &d->text;
  strcpy(p, name);
  p += strlen(p) + 1;
  strcpy(p, value);
  strcat(p, " ");
  if (cmdline_defines)
    cmdline_tail->next = d;
  else
    cmdline_defines = d;
  cmdline_tail = d;
  d->next = 0;
}

void remove_cmdline_define(char* name)
{
  CmdlineDefine* d;
  CmdlineDefine* prev;

  prev = 0;
  for (d = cmdline_defines; d; prev = d, d = d->next)
    if (strcmp(name, &d->text) == 0)
    {
      if (prev)
        prev->next = d->next;
      else
        cmdline_defines = d->next;
      return;
    }
}

void reverse_search_paths(void)
{
  SearchDir* d;
  SearchDir* next;

  d = include_paths;
  include_paths = 0;
  while (d)
  {
    next = d->next;
    d->next = include_paths;
    include_paths = d;
    d = next;
  }
  d = library_paths;
  library_paths = 0;
  while (d)
  {
    next = d->next;
    d->next = library_paths;
    library_paths = d;
    d = next;
  }
}

void add_include_paths(char* list)
{
  add_search_paths(list, &include_paths);
}

static void add_search_paths(char* list, SearchDir** head)
{
  SearchDir* d;
  char* p;

  p = list;
  while (*list)
  {
    while (*p && *p != ';')
      p++;
    if (*p)
    {
      *p = 0;
      p++;
    }
    d = MemoryAlloc(sizeof(SearchDir));
    d->dir = dup_dir_with_slash(list);
    d->next = *head;
    *head = d;
    list = p;
  }
}

void add_library_paths(char* list)
{
  add_search_paths(list, &library_paths);
}

static void find_library(char* name, int try_cwd)
{
  SearchDir* d;

  if (name[1] != ':' && *name != '\\' && *name != '/' && (try_cwd == 0 || !OsFileExists(name)))
    for (d = library_paths; d; d = d->next)
    {
      strcpy(work_buf, d->dir);
      strcat(work_buf, name);
      if (OsFileExists(work_buf))
        return;
    }
  strcpy(work_buf, name);
}

int search_include_paths(void)
{
  SearchDir* d;

  for (d = include_paths; d; d = d->next)
  {
    strcpy(work_buf, d->dir);
    strcat(work_buf, ident_buf);
    if (open_source_file(work_buf))
      return 1;
  }
  return 0;
}

void define_cmdline_macros(void)
{
  CmdlineDefine* d;
  char* name;

  for (d = cmdline_defines; d; d = d->next)
  {
    name = &d->text;
    define_macro(name, name + strlen(name) + 1, -1);
  }
}

char* dup_dir_with_slash(char* dir)
{
  char* p;
  int slash;

  p = dir + strlen(dir);
  if (p == dir || p[-1] == '/' || p[-1] == '\\' || p[-1] == ':')
    slash = 0;
  else
    slash = 1;
  p = MemoryAlloc(strlen(dir) + slash + 1);
  strcpy(p, dir);
  if (slash)
    strcat(p, "\\");
  return p;
}