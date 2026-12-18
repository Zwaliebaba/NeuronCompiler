/* parse.h — the recursive-descent parser (Design/03 §3). */
#ifndef NC_PARSE_H
#define NC_PARSE_H

#include "../core/arena.h"
#include "../core/diag.h"
#include "ast.h"
#include "lex.h"
#include "source.h"

/* Parses a translation unit into `_unit`, with every node in `_arena`. Syntax errors are reported and
 * the parser resynchronizes at the next statement or declaration, so the result is always a unit. */
void ParseUnit(const Source* _source, Arena* _arena, Diag* _diag, LexLanguage _language, AstUnit* _unit);

#endif
