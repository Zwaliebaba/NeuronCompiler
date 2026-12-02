/* compile.c - per-file compile driver (TCC.EXE code segment 2b4b).
 * Derived from the reconstructed compiler; adapted for the native NCC host build. */

#include "tcc.h"

static void begin_compile(char* filename);
static void reset_compiler_state(void);

int compile_file(char* filename)
{
  int result;

  MemoryMarkUnit();
  saved_options = OptionsSave();
  result = setjmp(top_level_jmpbuf);
  if (result != 0)
  {
    if (cur_file_source != 0)
      do
      {
        ;
      } while (close_source_file(1));
    if (result == 1 || result == 4)
    {
      out_abort();
      fprintf(stderr, "resetting\n");
    MemoryResetUnit();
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
  fprintf(stderr, "parsed\n");
  check_file_scope_symbols();
  fprintf(stderr, "checked\n");
  (*backend.end_module)();
  if (error_count != 0)
  {
    out_abort();
    result = 2;
    MemoryResetUnit();
  }
  else
  {
    out_close();
    result = 0;
    if (opt_via_asm)
      run_assembler(out_file_name, 1, 0);
    MemoryResetUnit();
  }
done:
  fprintf(stderr, "restoring\n");
  OptionsRestore(saved_options);
  cur_file_name = 0;
  src_line = 0;
  return result;
}

static void begin_compile(char* filename)
{
  char name[OS_PATH_BYTES];
  char ext[OS_PATH_BYTES];
  char path[OS_PATH_BYTES];

  reset_compiler_state();
  func_flag_748b = 1;
  omf_next_type_index = 0x18;
  cur_file_name = filename;
  OsSplitPath(filename, 0, 0, name, ext);
  OsMergePath(path, 0, 0, name, ext);
  cur_source = 0;
  lex_init();
  open_source_file(filename);
  if (cur_source == 0)
    fatal(4, filename);
  init_predefined_symbols(name, path);
  (*backend.write_file_record)();
  define_cmdline_macros();
}

static void reset_compiler_state(void)
{
  int i;
  register int n;
  KeywordEntry* p;

  cur_func_name = 0;
  error_count = 0;
  message_count = 0;
  for (i = 0; i <= 33; i++)
    warning_flags[i] = warning_table[i].default_on;
  CompilerResetUnit();
  cur_scope = 0;
  loop_weight = 1;
  flag_743c = 1;
  for (i = opt_keywords; i <= 3; i++)
  {
    p = keyword_groups[i].entries;
    for (n = keyword_groups[i].count; n != 0; n--)
    {
      intern_name(p->name, p->token);
      p++;
    }
  }
  type_chunk_cur = type_chunks = MemoryAlloc(sizeof(TypeChunk));
  type_chunks->next = 0;
  type_chunks->prev = 0;
  type_free = type_chunks->data;
  type_int = basic_type(5, 0);
  type_char = basic_type(opt_unsigned_char ? 2 : 1, 0);
}

