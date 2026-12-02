/* macros.c - macro table, targets, dependencies and implicit-rule extensions
 * (MAKE.EXE code 1000:23F6-2D6B). Reconstructed from the binary. */

#include "make.h"

/* _BSS is laid out in TCC's identifier-hash order, not declaration order */
Target *fileend;                /* 17D6 */
Macro *macros[1000];            /* 17DA */
Suffix *extlist;                /* 277A */
Macro *inclibs;                 /* 277E: the -I directories */
Suffix *lastext;                /* 2782 */
Target *targets;                /* 2786 */

static int hash(char *s);
static int namecmp(char *a, char *b);
static char *add_slash(char *path);
static void strlower(char *s);

Macro *define(char *name, char *value)
{
    Macro *m;
    int h;

    if (debug)
        print("define(%s, %s)\n", name, value);
    h = hash(name);
    for (m = macros[h]; m; m = m->next)
        if (namecmp(m->name, name)) {
            undefine(name);
            break;
        }
    m = xmalloc(strlen(name) + strlen(value) + 12);
    strcpy(m->name, name);
    m->value = NULL;
    m->next = macros[h];
    m->flags = 0;
    macros[h] = m;
    strcpy(m->name + strlen(m->name) + 1, value);
    return m;
}

void undefine(char *name)
{
    Macro *m;
    Macro *prev;
    int h;

    if (debug)
        print("undefine(%s)\n", name);
    h = hash(name);
    prev = NULL;
    for (m = macros[h]; m; m = m->next) {
        if (namecmp(name, m->name)) {
            if (prev)
                prev->next = m->next;
            else
                macros[h] = m->next;
            return;
        }
        prev = m;
    }
}

void reverse_inclibs(void)
{
    Macro *p;
    Macro *next;

    p = inclibs;
    inclibs = NULL;
    while (p) {
        next = p->next;
        p->next = inclibs;
        inclibs = p;
        p = next;
    }
}

void inclib(char *path)
{
    Macro *l;

    if (debug)
        print("inclib(%s)\n", path);
    l = xmalloc(10);
    l->value = add_slash(path);
    l->next = inclibs;
    inclibs = l;
}

int isdef(char *name)
{
    Macro *m;

    if (debug)
        print("isdef(%s)\n", name);
    for (m = macros[hash(name)]; m; m = m->next)
        if (namecmp(m->name, name))
            return 1;
    return 0;
}

Macro *find_macro(void)
{
    Macro *m;

    for (m = macros[hash(Tokenbuf)]; m; m = m->next)
        if (namecmp(m->name, Tokenbuf)) {
            if (m->flags & 2)
                return NULL;
            break;
        }
    return m;
}

static int hash(char *s)
{
    char *p;
    int shift;
    int h;
    int i;

    i = 0;
    p = s;
    h = 0;
    shift = h;
    while (*p && i < sig_chars) {
        if (shift > 8)
            shift = 0;
        h += *p << shift;
        p++;
        shift++;
        i++;
    }
    h = (int)((h * 0x643a71e3L) >> 16);
    h = h % 1000;
    if (h < 0)
        h = -h;
    return h;
}

static int namecmp(char *a, char *b)
{
    int i;

    for (i = 0; i < sig_chars; i++, a++, b++) {
        if (*a != *b)
            return 0;
        if (*a == 0)
            return 1;
    }
    return 1;
}

Target *definefile(char *name, char *dir)
{
    Target *t;
    char *s;

    if (debug)
        print("definefile(%s)\n", name);
    strlower(name);
    strlower(dir);
    for (t = targets; t; t = t->next)
        if (strcmp(t->name, name) == 0 && (*dir == 0 || *t->dir == 0 || strcmp(t->dir, dir) == 0)) {
            if (*t->dir == 0)
                t->dir = dir;
            return t;
        }
    t = xmalloc(30);
    t->name = name;
    t->dir = dir;
    t->cmds = NULL;
    t->deps = NULL;
    t->next = NULL;
    t->flag = 0;
    t->time = 0;
    for (s = name + strlen(name) - 1; s >= name; s--)
        if (*s == '.')
            break;
    if (s >= name)
        t->suffix = defineextension(s + 1);
    else
        t->suffix = NULL;
    if (targets)
        fileend->next = t;
    else
        targets = t;
    fileend = t;
    return t;
}

Rule *defineedepend(Suffix *to, Suffix *from)
{
    Rule *r;
    Rule *prev;

    if (debug)
        print("defineedepend(%s, %s)\n", to->name, from->name);
    prev = NULL;
    for (r = to->rules; r; r = r->next) {
        if (r->src == from)
            return r;
        prev = r;
    }
    r = xmalloc(12);
    r->cmds = NULL;
    r->src = from;
    r->next = NULL;
    if (prev)
        prev->next = r;
    else
        to->rules = r;
    return r;
}

Suffix *defineextension(char *ext)
{
    Suffix *e;

    if (debug)
        print("defineextension(%s)\n", ext);
    strlower(ext);
    for (e = extlist; e; e = e->next)
        if (strcmp(e->name, ext) == 0)
            return e;
    if (e == NULL) {
        e = xmalloc(12);
        e->name = ext;
        e->next = NULL;
        e->rules = NULL;
        if (extlist)
            lastext->next = e;
        else
            extlist = e;
        lastext = e;
    }
    return e;
}

void add_dependency(Target *t, char *name, char *dir)
{
    Dep *l;
    Dep *prev;
    Target *d;

    d = definefile(name, dir);
    prev = NULL;
    for (l = t->deps; l; l = l->next) {
        if (l->target == d)
            return;
        prev = l;
    }
    l = xmalloc(8);
    l->target = d;
    l->next = NULL;
    if (prev)
        prev->next = l;
    else
        t->deps = l;
}

Cmd *newcmd(Cmd *prev, char *text, void *spare)
{
    Cmd *c;

    c = xmalloc(12);
    c->text = text;
    c->spare = spare;
    c->next = NULL;
    if (prev)
        prev->next = c;
    return c;
}

static void strlower(char *s)
{
    while (*s) {
        *s = tolower(*s);
        s++;
    }
}

static char *add_slash(char *path)
{
    char *s;
    int need;

    s = path + strlen(path);
    if (s == path || s[-1] == '/' || s[-1] == '\\' || s[-1] == ':')
        need = 0;
    else
        need = 1;
    s = xmalloc(strlen(path) + need + 1);
    strcpy(s, path);
    if (need)
        strcat(s, slash);
    return s;
}
