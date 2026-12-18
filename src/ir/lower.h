/* lower.h — lowering from the checked AST to NIR (Design/02 §2, Design/05). The one place that knows
 * both C types and NIR. */
#ifndef NC_LOWER_H
#define NC_LOWER_H

#include "../core/arena.h"
#include "../front/ast.h"
#include "nir.h"

/* Lowers a checked function definition. `_arena` is the function arena; `_func` must be freed with
 * NirFree. */
void LowerFunction(const AstDecl* _decl, Arena* _arena, NirFunc* _func);

#endif
