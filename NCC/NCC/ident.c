/* ident.c - identifier hash table (TCC.EXE code segment 2652).
 * Derived from the reconstructed compiler; adapted for the native NCC host build. */

#include "tcc.h"

Ident* intern_name(char* name, int value)
{
  Ident* id;
  Ident* nw;
  int h;

  h = strlen(name);
  h = (h << 5) + (unsigned char)name[0] + ((unsigned char)name[h - 1] << 2) & 0x3ff;
  if (ident_hash[h] == 0)
  {
    ident_hash[h] = id = MemoryAlloc(strlen(name) + sizeof(Ident));
    id->next = 0;
    id->binding = 0;
    id->value = value;
    strcpy(&id->name, name);
    return id;
  }
  for (id = ident_hash[h]; ; id = id->next)
  {
    if (strcmp(&id->name, name) == 0)
      return id;
    if (id->next == 0)
      break;
  }
  id->next = nw = MemoryAlloc(strlen(name) + sizeof(Ident));
  nw->next = 0;
  nw->binding = 0;
  nw->value = value;
  strcpy(&nw->name, name);
  return nw;
}