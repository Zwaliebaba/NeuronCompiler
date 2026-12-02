/* macro.c - preprocessor macro table (TCC.EXE code segment 24bc).
 * Derived from the reconstructed compiler; adapted for the native NCC host build. */

#include "tcc.h"

static int names_equal_sig(char* a, char* b);

/* #define: binds a macro to name. Redefining with a different body or parameter count warns (W186). */
Macro* define_macro(char* name, char* body, int nparams)
{
  Ident* id;
  Macro* old;
  Macro* m;

  id = intern_name(name, 0);
  old = (Macro*)id->binding;
  if (old != 0 && old->sclass == 12)
  {
    if (strcmp(body, &old->body) != 0 || old->nparams != nparams)
    {
      id->binding = old->shadowed;
      old = (Macro*)id->binding;
      warning(0xba, name); /* Redefinition of '%s' is not identical */
    }
    else
      return old;
  }
  m = MemoryAlloc(strlen(body) + sizeof(Macro));
  strcpy(&m->body, body);
  id->binding = (Symbol*)m;
  m->name = &id->name;
  m->shadowed = (Symbol*)old;
  m->nparams = nparams;
  m->sclass = 12;
  return m;
}

/* #undef: removes the macro definition from the name entry. */
void undefine_macro(char* name)
{
  Ident* id;
  Macro* m;

  id = intern_name(name, 0);
  m = (Macro*)id->binding;
  if (m != 0 && m->sclass == 12)
  {
    id->binding = m->shadowed;
  }
}

/* defined(name) / #ifdef test, including built-in macros. */
int is_macro_defined(char* name)
{
  Macro* m;

  if (expand_builtin_macro(name))
    return 1;
  m = (Macro*)intern_name(name, 0)->binding;
  return m != 0 && m->sclass == 12;
}

/* Interns the current token into cur_ident and returns whether it names a macro. */
int lookup_macro_for_token(void)
{
  Ident* id;
  Macro* m;

  id = intern_name(tokbuf_ptr, 0);
  cur_ident = id;
  m = (Macro*)id->binding;
  return m != 0 && m->sclass == 12;
}

/* 1-based index of the current token in a macro's parameter list, 0 if none. */
int macro_param_index(MacroArg* params)
{
  int i;

  for (i = 1; params != 0; i++, params = params->next)
    if (names_equal_sig(&params->text, tokbuf_ptr))
      break;
  if (params != 0)
    return i;
  return 0;
}

/* Compares two names up to the significant length (-i). */
static int names_equal_sig(char* a, char* b)
{
  int i;

  for (i = 0; i < opt_ident_length; i++, a++, b++)
  {
    if (*a != *b)
      return 0;
    if (*a == 0)
      break;
  }
  return 1;
}