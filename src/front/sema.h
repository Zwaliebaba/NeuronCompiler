/* sema.h — semantic analysis of a parsed translation unit (Design/03 §4). */
#ifndef NC_SEMA_H
#define NC_SEMA_H

#include "../core/diag.h"
#include "ast.h"
#include "source.h"

/* Resolves names, types every expression and checks the constraints of the first slice. Errors are
 * reported to `_diag`; the AST must not be lowered if any were. */
void SemaUnit(const Source* _source, Diag* _diag, AstUnit* _unit);

#endif
