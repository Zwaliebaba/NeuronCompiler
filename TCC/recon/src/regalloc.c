/* regalloc.c - register tracking and allocation for the code generator (TCC.EXE code segment 21ab).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:5002-500B, laid out by TCC in identifier-hash order */
unsigned lru_clock;                      /* 5002 */
RegValue *regvalue_free;                 /* 5004 */
RegValue *regvalue_list;                 /* 5008 */

#define OPERAND_SEGREG(n) (((char *)(n))[4])   /* segment register of a memory operand */

static void near spill_lru_register(void);
static void near mark_reg_busy_tree(RegDesc near *r);
static void near mark_reg_free_tree(RegDesc near *r);
static void near free_tree_regs(Node *n);

/* Clears the value free list and the live list. */
void regalloc_init(void)
{
    regvalue_free = 0;
    regvalue_list = 0;
}

/* Allocates a register-value record and returns its embedded OP_REGVAR node. */
static Node *near new_reg_value(int reg)
{
    Node *n;
    RegValue *v;

    if (regvalue_free != 0) {
        v = regvalue_free;
        regvalue_free = v->next;
    } else
        v = arena_alloc(sizeof(RegValue));
    v->next = regvalue_list;
    regvalue_list = v;
    n = &v->node;
    n->type = 0;
    n->op = OP_REGVAR;
    n->kind = 0;
    n->u.s.val = reg;
    n->u.s.sym = 0;
    return n;
}

/* Returns all live value records to the free list. */
void regalloc_free_values(void)
{
    RegValue *v;
    RegDesc near *r;

    while (regvalue_list != 0) {
        v = regvalue_list;
        regvalue_list = v->next;
        v->next = regvalue_free;
        regvalue_free = v;
    }
    lru_clock = 0;
    for (r = &reg_desc[1]; r->name != 0; r++)
        if (r->busy > 0) {
            r->busy = 0;
            r->value = 0;
        }
}

/* 1 if the node is OP_REGVAR in the wanted register (or, with bit 0x8000, in the wanted class mask). */
int node_in_reg_class(Node *n, int mask)
{
    if (n != 0 && n->op == OP_REGVAR) {
        if ((mask & 0x8000) == 0) {
            if (n->u.s.val == mask)
                return 1;
        } else {
            mask &= 0x7fff;
            if (reg_desc[n->u.s.val].class_mask & mask)
                return 1;
        }
    }
    return 0;
}

/* Gets a register: pref is a register number, mask a register number or (bit 0x8000) a class mask.
 * Spills the least recently used register until one is free; returns an OP_REGVAR operand node. */
Node *get_reg(int pref, int mask, int kind)
{
    register RegDesc near *r;
    register int i;

    if ((pref & 0x8000) == 0 && (mask & 0x8000) != 0) {
        r = &reg_desc[pref];
        if (r->class_mask & mask & 0x7fff)
            mask = pref;
    }
    if ((mask & 0x8000) == 0) {
        r = &reg_desc[mask];
        while (!reg_is_free_tree(r))
            spill_lru_register();
        i = mask;
    } else {
        mask &= 0x7fff;
        if (pref & mask)
            mask &= pref;
        for (;;) {
            for (i = 1, r = &reg_desc[1]; r->name != 0; i++, r++)
                if ((r->class_mask & mask) && reg_is_free_tree(r))
                    break;
            if (r->name != 0)
                break;
            spill_lru_register();
        }
    }
    r->busy = 1;
    r->lru = lru_clock++;
    r->value = new_reg_value(i);
    r->value->kind = kind;
    mark_reg_busy_tree(r->lo);
    mark_reg_busy_tree(r->hi);
    return r->value;
}

/* Spills the busy register with the lowest LRU stamp; F1 Register allocation failure if none. */
static void near spill_lru_register(void)
{
    RegDesc near *r;
    RegDesc near *best;

    for (r = &reg_desc[1], best = 0; r->name != 0; r++)
        if (r->busy > 0 && (best == 0 || r->lru < best->lru))
            best = r;
    if (best == 0)
        fatal(1);
    spill_value(best->value, best->class_mask);
    mark_reg_free_tree(best);
}

/* Clears one register's owner and marks it unavailable. */
void reg_reset(int reg)
{
    RegDesc near *r;

    r = &reg_desc[reg];
    r->busy = -1;
    r->value = 0;
}

/* Spills until a specific register is free, then marks it busy. */
void reserve_reg(int reg)
{
    RegDesc near *r;

    r = &reg_desc[reg];
    while (!reg_is_free_tree(r))
        spill_lru_register();
    r->busy = 1;
    r->lru = lru_clock++;
    r->value = 0;
}

/* Frees a register and its halves. */
void free_reg(int reg)
{
    mark_reg_free_tree(&reg_desc[reg]);
}

/* Marks a register and its sub-registers busy. */
static void near mark_reg_busy_tree(RegDesc near *r)
{
    if (r != 0) {
        r->busy = 1;
        r->lru = 25000;
        r->value = 0;
        mark_reg_busy_tree(r->lo);
        mark_reg_busy_tree(r->hi);
    }
}

/* 1 if a register (and its sub-registers) is free. */
int reg_is_free(int reg)
{
    return reg_is_free_tree(&reg_desc[reg]);
}

int reg_is_free_tree(RegDesc near *r)
{
    if (r == 0)
        return 1;
    if (r->busy != 0)
        return 0;
    if (r->has_halves != 0 || r->lo == 0)
        return 1;
    return reg_is_free_tree(r->lo) && reg_is_free_tree(r->hi);
}

/* Frees the node's register if the node still owns it. */
void free_reg_if_owner(Node *n)
{
    RegDesc near *r;

    r = &reg_desc[n->u.s.val];
    if (r->value == n)
        mark_reg_free_tree(r);
}

/* Marks a register and its sub-registers free. */
static void near mark_reg_free_tree(RegDesc near *r)
{
    if (r != 0) {
        r->busy = 0;
        r->value = 0;
        mark_reg_free_tree(r->lo);
        mark_reg_free_tree(r->hi);
    }
}

/* Spills every busy register, least recently used first. */
void spill_all_registers(void)
{
    RegDesc near *r;
    RegDesc near *best;

    for (;;) {
        for (r = &reg_desc[1], best = 0; r->name != 0; r++)
            if (r->busy > 0 && (best == 0 || r->lru < best->lru))
                best = r;
        if (best == 0)
            break;
        spill_value(best->value, best->class_mask);
        mark_reg_free_tree(best);
    }
}

/* Turns a register-pair operand into its low half register. */
Node *take_lo_half(Node *n)
{
    RegDesc near *r;

    r = &reg_desc[n->u.s.val];
    mark_reg_free_tree(r);
    r = r->lo;
    r->busy = 1;
    r->lru = lru_clock++;
    r->value = new_reg_value(r - reg_desc);
    mark_reg_busy_tree(r->lo);
    mark_reg_busy_tree(r->hi);
    return r->value;
}

/* Turns a register-pair operand into its high half register. */
Node *take_hi_half(Node *n)
{
    RegDesc near *r;

    r = &reg_desc[n->u.s.val];
    mark_reg_free_tree(r);
    r = r->hi;
    r->busy = 1;
    r->lru = lru_clock++;
    r->value = new_reg_value(r - reg_desc);
    mark_reg_busy_tree(r->lo);
    mark_reg_busy_tree(r->hi);
    return r->value;
}

/* Low-half register number of an operand (its own if it is not a pair). */
int reg_lo_half(Node *n)
{
    if (reg_desc[n->u.s.val].lo != 0)
        return reg_desc[n->u.s.val].lo - reg_desc;
    return n->u.s.val;
}

/* High-half register number of an operand (its own if it is not a pair). */
int reg_hi_half(Node *n)
{
    if (reg_desc[n->u.s.val].hi != 0)
        return reg_desc[n->u.s.val].hi - reg_desc;
    return n->u.s.val;
}

char *reg_name(Node *n)
{
    return reg_desc[n->u.s.val].name;
}

char *reg_lo_name(Node *n)
{
    return reg_desc[n->u.s.val].lo->name;
}

char *reg_hi_name(Node *n)
{
    return reg_desc[n->u.s.val].hi->name;
}

/* Frees the registers held by an operand tree. */
static void near free_tree_regs(Node *n)
{
    while (n != 0) {
        switch (n->op) {
        case OP_REGVAR:
            free_reg_if_owner(n);
            return;
        case 1: case 2: case 3: case 5: case 6: case 7: case 8:
        case 9: case 10: case 11: case 12: case 0x3c:
            return;
        default:
            free_tree_regs(n->u.b.right);
        case OP_BITFIELD:
            break;
        }
        n = n->u.b.left;
    }
}

/* Frees the operand's segment register and the registers of its tree. */
void release_operand(Node *n)
{
    if (n != 0 && OPERAND_SEGREG(n) != 0 && n->kind != TK_STRUCT)
        free_reg(OPERAND_SEGREG(n));
    free_tree_regs(n);
}
