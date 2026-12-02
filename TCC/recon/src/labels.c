/* labels.c - goto labels of the current function (TCC.EXE code segment 234d).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

Label *find_goto_label(char *name)
{
    GotoLabel *g;

    for (g = goto_labels; g != 0; g = g->next)
        if (g->name == name)
            return g->label;
    g = arena_alloc(sizeof(GotoLabel));
    g->next = goto_labels;
    goto_labels = g;
    g->name = name;
    g->label = new_label();
    return g->label;
}

Label *define_label(char *name)
{
    GotoLabel *g;

    for (g = goto_labels; g != 0; g = g->next)
        if (g->name == name) {
            if (g->label->prev != 0) {
                error(0x46, name);              /* Redeclaration of '%s' */
                return 0;
            }
            return g->label;
        }
    g = arena_alloc(sizeof(GotoLabel));
    g->next = goto_labels;
    goto_labels = g;
    g->name = name;
    g->label = new_label();
    return g->label;
}

void check_undefined_labels(void)
{
    GotoLabel *g;

    for (g = goto_labels; g != 0; g = g->next)
        if (g->label->prev == 0 && (Stmt *)g->label != stmt_head)
            error(0x47, g->name);               /* Undefined label '%s' */
}
