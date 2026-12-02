/* options.c - command-line and TURBOC.CFG option parsing (TCC.EXE code segment 1edd).
 * Derived from the reconstructed compiler; adapted for the native NCC host build. */

#define OPTIONS_C
#include "tcc.h"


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
char* opt_zC_code_seg = "*";
char* opt_zP_code_group = "*";
char* opt_zA_code_class = "*";
char* opt_zR_data_seg = "*";
char* opt_zS_data_group = "*";
char* opt_zT_data_class = "*";
char* opt_zD_bss_seg = "*";
char* opt_zG_bss_group = "*";
char* opt_zB_bss_class = "*";
char* opt_output_dir = "";
char* opt_object_name = 0;
char* opt_unused_2446 = "";
char* opt_include_dir = "";
char* opt_unused_244e = 0;
char* opt_exe_name = 0;

#define FLAG(x) ((unsigned char *)&(x))

OptionEntry option_table[37] = {
  {'1', 0, 0, FLAG(opt_186)},
  {'A', 0, 1, 0},
  {'B', 0, 0, FLAG(opt_via_asm)},
  {'C', 0, 0, FLAG(opt_nested_comments)},
  {'D', 0, 1, 0},
  {'E', 0, 1, 0},
  {'F', 0, 0, FLAG(opt_near_helpers)},
  {'G', 0, 0, FLAG(opt_speed)},
  {'I', 0, 1, 0},
  {'K', 0, 0, FLAG(opt_unsigned_char)},
  {'L', 0, 1, 0},
  {'M', 1, 0, FLAG(opt_link_map)},
  {'N', 0, 0, FLAG(opt_stack_check)},
  {'O', 0, 0, FLAG(opt_jump_opt)},
  {'S', 0, 0, FLAG(opt_asm_output)},
  {'U', 0, 1, 0},
  {'Z', 0, 0, FLAG(opt_reg_reuse)},
  {'a', 0, 0, FLAG(opt_word_align)},
  {'c', 0, 0, FLAG(opt_compile_only)},
  {'d', 0, 0, FLAG(opt_merge_strings)},
  {'e', 0, 1, 0},
  {'f', 0, 1, 0},
  {'g', 0, 1, 0},
  {'i', 0, 1, 0},
  {'j', 0, 1, 0},
  {'k', 0, 0, FLAG(opt_std_frame)},
  {'l', 0, 1, 0},
  {'m', 0, 1, 0},
  {'n', 0, 1, 0},
  {'o', 0, 1, 0},
  {'p', 0, 0, FLAG(opt_pascal)},
  {'r', 0, 1, 0},
  {'u', 0, 0, FLAG(opt_underscores)},
  {'v', 1, 0, FLAG(opt_debug_info)},
  {'w', 0, 1, 0},
  {'y', 1, 0, FLAG(opt_line_numbers)},
  {'z', 0, 1, 0},
};

static int next_config_token(char* buf);
static void apply_option(char* opt, char* where, int pass);
static void process_option(char* opt, char* where);

char* parse_options(int argc, char** argv)
{
  int fd;
  char** p;
  int i;
  char buf[130];
  char drive[3];
  char dir[OS_PATH_BYTES];
  char path[OS_PATH_BYTES];
  int size;

  for (i = argc - 1, p = argv + 1; i > 0 && **p == '-'; p++, i--)
    apply_option(*p + 1, "command line", -1);
  fd = OsOpenRead("turboc.cfg");
  if (fd < 0)
  {
    OsExecutablePath(path, sizeof path, argv[0]);
    OsSplitPath(path, drive, dir, 0, 0);
    OsMergePath(path, drive, dir, "turboc.cfg", 0);
    fd = OsOpenRead(path);
  }
  if (fd >= 0)
  {
    size = OsSeek(fd, 0L, 2);
    OsSeek(fd, 0L, 0);
    config_text = MemoryAllocFunction(size + 1);
    OsRead(fd, config_text, size);
    OsClose(fd);
    config_text[size] = 0x1a;
    for (;;)
    {
      i = next_config_token(buf);
      if (i == -1)
        break;
      if (buf[0] != '-')
      {
        max_errors = 0;
        error(34, "configuration file", buf);
        exit(1);
      }
      else
        apply_option(buf + 1, "configuration file", 1);
    }
  }
  for (argc--, argv++; argc > 0 && **argv == '-'; argv++, argc--)
    apply_option(*argv + 1, "command line", 0);
  opt_compile_only |= opt_asm_output;
  opt_asm_output |= opt_via_asm;
  return *argv;
}

static int next_config_token(char* buf)
{
  int c;

  for (;;)
  {
    do
    {
      c = *config_text++;
    } while (isspace(c) || c == '\r');
    if (c == 0 || c == 0x1a)
      return -1;
    if (c != ';')
      break;
    while (c != 0 && c != '\n')
      c = *config_text++;
  }
  do
  {
    *buf++ = c;
    c = *config_text++;
  } while (!isspace(c) && c != 0 && c != '\r' && c != 0x1a);
  *buf = 0;
  return 1;
}

int option_name_cmp(const void* key, const void* entry)
{
  if (*(const char*)key < ((const OptionEntry*)entry)->letter)
    return -1;
  if (*(char*)key > ((OptionEntry*)entry)->letter)
    return 1;
  return 0;
}

static void apply_option(char* opt, char* where, int pass)
{
  OptionEntry* e;

  if (*opt == 'I' || *opt == 'L')
  {
    if (pass == 0)
      return;
  }
  else if (pass == -1)
    return;
  e = bsearch(opt, option_table, 37, sizeof(OptionEntry), option_name_cmp);
  if (e == 0)
  {
    max_errors = 0;
    error(34, where, opt - 1);
    exit(1);
  }
  switch (e->kind)
  {
  case 0:
    if (opt[1] == '-')
      *e->flag = 0;
    else
      *e->flag = 1;
    if (e->also_linker)
    {
      switch (*opt)
      {
      case 'M':
        if (opt[1] == '-')
        {
          link_opts['m' - 'a'] = 0;
          link_opts['x' - 'a'] = 1;
        }
        else
        {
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

static void process_option(char* opt, char* where)
{
  char* name;
  char* value;
  char* p;
  char* start;
  char* zname;
  int n;
  int i;
  WarningEntry* w;

  start = opt;
  switch (*opt++)
  {
  case 'A':
    if (*opt == 0)
      opt_keywords = 1;
    else
    {
      if (*opt == 'K')
      {
        opt_keywords = 3;
        opt++;
      }
      else if (*opt == 'U')
      {
        opt_keywords = 2;
        opt++;
      }
      else if (*opt == 'T')
      {
        opt_keywords = 0;
        break;
      }
      if (*opt == '-')
        opt_keywords = 0;
    }
    break;
  case 'w':
    if (*opt == '-')
    {
      i = 0;
      opt++;
    }
    else
    {
      if (*opt == '+')
        opt++;
      i = 1;
    }
    if (*opt == 0)
    {
      for (w = warning_table; w->code[0]; w++)
        w->default_on = i;
    }
    else
    {
      for (w = warning_table; w->code[0]; w++)
        if (opt[0] == w->code[0] && opt[1] == w->code[1] && opt[2] == w->code[2])
          w->default_on = i;
    }
    break;
  case 'n':
    opt_output_dir = MemoryAlloc(strlen(opt) + 1);
    strcpy(opt_output_dir, opt);
    break;
  case 'o':
    opt_object_name = MemoryAlloc(strlen(opt) + 1);
    strcpy(opt_object_name, opt);
    break;
  case 'm':
    switch (*opt)
    {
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
    zname = MemoryAlloc(strlen(opt + 1) + 1);
    strcpy(zname, opt + 1);
    switch (*opt)
    {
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
    while (*opt)
    {
      for (p = opt; *p && *p != ';'; p++)
        if (*p == '\\' && p[1] != 0)
          p += 2;
      if (*p)
      {
        *p = 0;
        p++;
      }
      value = "";
      for (name = opt; *opt; opt++)
        if (*opt == '=')
        {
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
    opt_exe_name = MemoryAlloc(strlen(opt) + 1);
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
    opt_assembler_name = MemoryAlloc(strlen(opt) + 1);
    strcpy(opt_assembler_name, opt);
    break;
  case 'l':
    if (*opt == '-' && opt[1] == 0)
      memset(link_opts, 0, 36);
    else
      while (*opt)
      {
        n = 1;
        if (*opt == '-')
        {
          n = 0;
          opt++;
        }
        if (!isalnum(*opt))
        {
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
Options OptionsSave(void)
{
  return (Options){
    .debugGenTrace = debug_gen_trace,
    .optModel = opt_model,
    .opt186 = opt_186,
    .optNearHelpers = opt_near_helpers,
    .optWordAlign = opt_word_align,
    .optFloat = opt_float,
    .optKeywords = opt_keywords,
    .optUnsignedChar = opt_unsigned_char,
    .optNestedComments = opt_nested_comments,
    .optUnused2403 = opt_unused_2403,
    .maxErrors = max_errors,
    .maxWarnings = max_warnings,
    .optIdentLength = opt_ident_length,
    .optCompileOnly = opt_compile_only,
    .optLinkMap = opt_link_map,
    .optStackCheck = opt_stack_check,
    .optDebugInfo = opt_debug_info,
    .optLineNumbers = opt_line_numbers,
    .optSpeed = opt_speed,
    .optJumpOpt = opt_jump_opt,
    .optRegReuse = opt_reg_reuse,
    .optPascal = opt_pascal,
    .optStdFrame = opt_std_frame,
    .optRegisterVars = opt_register_vars,
    .optMergeStrings = opt_merge_strings,
    .optAsmOutput = opt_asm_output,
    .optUnused2414 = opt_unused_2414,
    .optViaAsm = opt_via_asm,
    .optUnderscores = opt_underscores,
    .optUnused2417 = opt_unused_2417,
    .optUnused2418 = opt_unused_2418,
    .optUnused2419 = opt_unused_2419,
    .optZCCodeSeg = opt_zC_code_seg,
    .optZPCodeGroup = opt_zP_code_group,
    .optZACodeClass = opt_zA_code_class,
    .optZRDataSeg = opt_zR_data_seg,
    .optZSDataGroup = opt_zS_data_group,
    .optZTDataClass = opt_zT_data_class,
    .optZDBssSeg = opt_zD_bss_seg,
    .optZGBssGroup = opt_zG_bss_group,
    .optZBBssClass = opt_zB_bss_class,
    .optOutputDir = opt_output_dir,
    .optObjectName = opt_object_name,
    .optUnused2446 = opt_unused_2446,
    .optIncludeDir = opt_include_dir,
    .optUnused244e = opt_unused_244e,
    .optExeName = opt_exe_name,
  };
}

void OptionsRestore(Options _options)
{
  debug_gen_trace = _options.debugGenTrace;
  opt_model = _options.optModel;
  opt_186 = _options.opt186;
  opt_near_helpers = _options.optNearHelpers;
  opt_word_align = _options.optWordAlign;
  opt_float = _options.optFloat;
  opt_keywords = _options.optKeywords;
  opt_unsigned_char = _options.optUnsignedChar;
  opt_nested_comments = _options.optNestedComments;
  opt_unused_2403 = _options.optUnused2403;
  max_errors = _options.maxErrors;
  max_warnings = _options.maxWarnings;
  opt_ident_length = _options.optIdentLength;
  opt_compile_only = _options.optCompileOnly;
  opt_link_map = _options.optLinkMap;
  opt_stack_check = _options.optStackCheck;
  opt_debug_info = _options.optDebugInfo;
  opt_line_numbers = _options.optLineNumbers;
  opt_speed = _options.optSpeed;
  opt_jump_opt = _options.optJumpOpt;
  opt_reg_reuse = _options.optRegReuse;
  opt_pascal = _options.optPascal;
  opt_std_frame = _options.optStdFrame;
  opt_register_vars = _options.optRegisterVars;
  opt_merge_strings = _options.optMergeStrings;
  opt_asm_output = _options.optAsmOutput;
  opt_unused_2414 = _options.optUnused2414;
  opt_via_asm = _options.optViaAsm;
  opt_underscores = _options.optUnderscores;
  opt_unused_2417 = _options.optUnused2417;
  opt_unused_2418 = _options.optUnused2418;
  opt_unused_2419 = _options.optUnused2419;
  opt_zC_code_seg = _options.optZCCodeSeg;
  opt_zP_code_group = _options.optZPCodeGroup;
  opt_zA_code_class = _options.optZACodeClass;
  opt_zR_data_seg = _options.optZRDataSeg;
  opt_zS_data_group = _options.optZSDataGroup;
  opt_zT_data_class = _options.optZTDataClass;
  opt_zD_bss_seg = _options.optZDBssSeg;
  opt_zG_bss_group = _options.optZGBssGroup;
  opt_zB_bss_class = _options.optZBBssClass;
  opt_output_dir = _options.optOutputDir;
  opt_object_name = _options.optObjectName;
  opt_unused_2446 = _options.optUnused2446;
  opt_include_dir = _options.optIncludeDir;
  opt_unused_244e = _options.optUnused244e;
  opt_exe_name = _options.optExeName;
}
