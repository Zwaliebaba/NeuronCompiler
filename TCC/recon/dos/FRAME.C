/* frame.c - function prologue and epilogue, stack frame and parameter layout, register variables
 * (TCC.EXE code segment 120d).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code bytes. */

#include "tcc.h"

/* _BSS 3420:4CF8-4CFB, laid out by TCC in identifier-hash order */
unsigned func_line;                      /* 4CF8 */
unsigned func_file;                      /* 4CFA */

static void near gen_alloc_frame(void);
static void near gen_free_frame(void);
static void near gen_stack_check(void);
static unsigned near assign_local_offsets(Scope *scope, int base);
static unsigned near assign_param_offsets(Scope *scope, Type *fntype);
static void near gen_param_setup(Type *fntype);
static void near choose_register_vars(Scope *scope);
static int near pick_register_var(int level, Scope *scope);
static void near find_register_candidate(int level, Scope *scope, unsigned *best_weight, Symbol **best_sym,
                                         Scope **best_scope);
static void near set_scope_levels(Scope *scope, int level);
static unsigned near register_var_weight(Symbol *sym);

/* Function entry: register variables, frame offsets, push bp/si/di, frame, stack check, parameters. */
void gen_function_prologue(void)
{
    regtrack_reset();
    (*backend.begin_code_segment)();
    code_line_marker(func_file, func_line);
    (*backend.begin_proc)(cur_func);
    if (opt_register_vars)
        choose_register_vars(&outer_func_scope);
    frame_size = (assign_local_offsets(&outer_func_scope, 0) + 1) & ~1;
    param_bytes = assign_param_offsets(&outer_func_scope, cur_func->type);
    if (outer_func_scope.reg_level > regvar_count)
        regvar_count = outer_func_scope.reg_level;
    reg_save_size = 0;
    if (opt_register_vars) {
        reg_reset(R_SI);
        reg_reset(R_DI);
    }
    if ((func_flags & 7) == 3) {           /* interrupt */
        prologue_style = 8;
        reg_save_size = 0x12;
        regvar_count = 2;
        gen_op_r(I_PUSH, R_AX);
        gen_op_r(I_PUSH, R_BX);
        gen_op_r(I_PUSH, R_CX);
        gen_op_r(I_PUSH, R_DX);
        gen_op_r(I_PUSH, R_ES);
        gen_op_r(I_PUSH, R_DS);
        gen_op_r(I_PUSH, R_SI);
        gen_op_r(I_PUSH, R_DI);
        gen_op_r(I_PUSH, R_BP);
        (*backend.emit_load_ds)(R_BP);
        if (frame_size != 0 || param_bytes != 0 || opt_std_frame)
            gen_op_r_r(I_MOV, R_BP, R_SP);
        gen_alloc_frame();
    } else {
        prologue_style = func_flags & 0x18;
        if (frame_size != 0 || param_bytes != 0 || opt_std_frame) {
            reg_save_size = 2;
            if (opt_186 && !opt_speed && frame_size > 0) {
                gen_insn(0xc4, (Node *)0x3e, 0, (Node *)frame_size);    /* enter */
                sp_offset = -frame_size;
            } else {
                gen_op_r(I_PUSH, R_BP);
                gen_op_r_r(I_MOV, R_BP, R_SP);
                gen_alloc_frame();
            }
        }
        if (regvar_count != 0)
            gen_op_r(I_PUSH, R_SI);
        if (regvar_count > 1)
            gen_op_r(I_PUSH, R_DI);
        if (opt_model == 5 || (func_flags & 0x20)) {
            gen_op_r(I_PUSH, R_DS);
            if (saveregs_on) {
                gen_op_r(I_PUSH, R_AX);
                (*backend.emit_load_ds)(R_AX);
                gen_op_r(I_POP, R_AX);
            } else
                (*backend.emit_load_ds)(R_AX);
        }
    }
    gen_stack_check();
    gen_param_setup(cur_func->type);
    if (reg_save_size != 0)
        cur_func->flags |= 0x40;
    saveregs_on = 0;
}

/* sub sp,<locals> */
static void near gen_alloc_frame(void)
{
    if (frame_size >= 1) {
        gen_op_r_i(I_SUB, R_SP, frame_size);
        sp_offset = -frame_size;
    } else
        sp_offset = 0;
}

/* mov sp,bp / leave, pop bp */
static void near gen_free_frame(void)
{
    if (frame_size != 0) {
        if (opt_186)
            gen_op(I_LEAVE);
        else {
            gen_op_r_r(I_MOV, R_SP, R_BP);
            gen_op_r(I_POP, R_BP);
        }
    } else if (param_bytes != 0 || opt_std_frame || (func_flags & 7) == 3)
        gen_op_r(I_POP, R_BP);
}

/* -N: compare SP with _stklen and call overflow@ */
static void near gen_stack_check(void)
{
    Label *ok;
    Label *frame_ok;
    Node *limit;

    if (opt_stack_check) {
        ok = new_label_with_buf();
        if (frame_size > 200)
            frame_ok = new_label_with_buf();
        limit = make_global_ref(type_int, stklen_sym);
        stklen_sym->uses = 1;
        lower_tree(&limit);
        if (opt_model == 5) {
            gen_insn(0xe7, (Node *)I_MOV, (Node *)R_AX, (Node *)limit);
            gen_op_r_r(I_MOV, R_ES, R_AX);
            OPND_SEG(limit) = R_ES;
        }
        if (frame_size > 200) {
            gen_op_r_r(I_CMP, R_BP, R_SP);
            (*backend.emit_cond_jump)(OP_LT, TK_UINT, frame_ok);
        }
        gen_op_n_r(I_CMP, limit, R_SP);
        if (is_far_data)
            (*backend.emit_cond_jump)(OP_GT, TK_UINT, ok);
        else
            (*backend.emit_cond_jump)(OP_LT, TK_UINT, ok);
        if (frame_size > 200)
            code_label(frame_ok);
        (*backend.emit_call)("overflow@");
        code_label(ok);
    }
}

/* Function exit: restore registers, ret/retf/iret, flush the code queue. */
void gen_function_epilogue(struct StmtScope *scope, int file, int line)
{
    int insn;

    code_line_marker(file, line);
    if ((func_flags & 7) == 3) {           /* interrupt */
        gen_free_frame();
        gen_op_r(I_POP, R_DI);
        gen_op_r(I_POP, R_SI);
        gen_op_r(I_POP, R_DS);
        gen_op_r(I_POP, R_ES);
        gen_op_r(I_POP, R_DX);
        gen_op_r(I_POP, R_CX);
        gen_op_r(I_POP, R_BX);
        gen_op_r(I_POP, R_AX);
        gen_op(I_IRET);
    } else {
        if (opt_model == 5 || (func_flags & 0x20))
            gen_op_r(I_POP, R_DS);
        if (regvar_count > 1)
            gen_op_r(I_POP, R_DI);
        if (regvar_count != 0)
            gen_op_r(I_POP, R_SI);
        gen_free_frame();
        if (func_flags & 8)
            insn = I_RET_3D;
        else
            insn = I_RET;
        if ((func_flags & 7) == 1 && param_bytes != 0)
            gen_op_r_i(insn, 0x0c, param_bytes);   /* ret n */
        else
            gen_op(insn);
    }
    free_reg(R_DI);
    free_reg(R_SI);
    if (opt_debug_info)
        code_marker_e(scope->scope);
    code_flush_bytes();
    code_flush_all();
    (*backend.slot00_begin_proc)();
}

/* Negative BP offsets for the autos of a scope tree; nested scopes overlap. Returns the frame size. */
static unsigned near assign_local_offsets(Scope *scope, int base)
{
    Symbol *sym;
    Scope *s;
    unsigned size;
    unsigned max;

    for (sym = scope->symbols; sym != 0; sym = sym->next)
        if (sym->sclass == 5 && sym->uses != 0 && !(sym->flags & 0x80)) {
            sym->offset = base - type_sizeof(sym->type);
            if (sym->type->kind > TK_UCHAR)
                sym->offset &= ~1;
            base = sym->offset;
        }
    max = -base;
    for (s = scope->children; s != 0; s = s->sibling) {
        size = assign_local_offsets(s, base);
        if (size > max)
            max = size;
    }
    return max;
}

/* Bytes of parameters. */
static unsigned near assign_param_offsets(Scope *scope, Type *fntype)
{
    Symbol *sym;
    Type *t;
    unsigned size;
    int k;

    size = 0;
    for (sym = scope->symbols; sym != 0; sym = sym->next)
        if (sym->sclass == 6) {
            t = sym->type;
            k = promoted_kind[t->kind];
            if (k != 0 && fntype->tag == 0)
                size += type_size[k];
            else
                size += type_sizeof(sym->type);
            if (size & 1)
                size++;
        }
    return size;
}

/* Positive BP offsets for the parameters; register parameters are loaded, float parameters widened. */
static void near gen_param_setup(Type *fntype)
{
    Symbol *sym;
    Type *t;
    int base;
    Node *dst;
    Node *src;
    unsigned off;
    int k;

    if ((func_flags & 7) == 3)
        base = 0;
    else {
        if (func_flags & 8)
            base = 4;
        else
            base = 2;
        base += reg_save_size;
    }
    param_offset = base;
    if ((func_flags & 7) != 1)
        off = param_bytes;
    else
        off = 0;
    for (sym = outer_func_scope.symbols; sym != 0; sym = sym->next)
        if (sym->sclass == 6) {
            if ((func_flags & 7) != 1) {
                t = sym->type;
                k = promoted_kind[t->kind];
                if (k != 0 && fntype->tag == 0)
                    off -= type_size[k];
                else
                    off -= type_sizeof(sym->type);
                if (off & 1)
                    off--;
                sym->offset = off + base;
            } else {
                sym->offset = off + base;
                t = sym->type;
                k = promoted_kind[t->kind];
                if (k != 0 && fntype->tag == 0)
                    off += type_size[k];
                else
                    off += type_sizeof(sym->type);
                if (off & 1)
                    off++;
            }
        }
    sym = outer_func_scope.symbols;
    if (opt_debug_info)
        (*backend.end_function)(&outer_func_scope, fntype);
    for (; sym != 0; sym = sym->next)
        if (sym->sclass == 6) {
            if (sym->flags & 0x80) {
                dst = make_int_leaf(8, sym->type, sym->offset);
                dst->type = 0;
                gen_op_r_n(I_MOV, reg_var_register(sym->uses), dst);
            } else if (sym->type->kind == TK_FLOAT && fntype->tag == 0) {
                src = make_int_leaf(8, type_int, sym->offset);
                src->type = 0;
                src->kind = TK_DOUBLE;
                dst = make_int_leaf(8, type_int, sym->offset);
                dst->type = 0;
                dst->kind = TK_FLOAT;
                gen_op_n(I_FLD, src);
                gen_op_n(I_FSTP_17, dst);
                gen_op(I_FWAIT);
            }
        }
}

/* Hands out SI and then DI to the heaviest variables. */
static void near choose_register_vars(Scope *scope)
{
    int level;

    for (level = regvar_count + 1; level <= 2; level++)
        if (!pick_register_var(level, scope))
            break;
}

static int near pick_register_var(int level, Scope *scope)
{
    Scope *s;
    Scope *best_scope;
    Symbol *best_sym;
    unsigned weight;
    int found;

    found = 0;
    for (;;) {
        weight = 1;
        best_sym = 0;
        best_scope = 0;
        find_register_candidate(level, scope, &weight, &best_sym, &best_scope);
        if (best_sym == 0)
            break;
        best_sym->flags |= 0x80;
        best_sym->uses = level - 1;
        for (s = best_scope; s != 0; s = s->outer)
            s->reg_level = level;
        set_scope_levels(best_scope->children, level);
        found = 1;
    }
    return found;
}

static void near find_register_candidate(int level, Scope *scope, unsigned *best_weight, Symbol **best_sym,
                                         Scope **best_scope)
{
    Symbol *sym;
    unsigned w;

    if (scope->reg_level < level)
        for (sym = scope->symbols; sym != 0; sym = sym->next) {
            w = register_var_weight(sym);
            if (*best_weight <= w) {
                *best_sym = sym;
                *best_scope = scope;
                *best_weight = w;
            }
        }
    for (scope = scope->children; scope != 0; scope = scope->sibling)
        find_register_candidate(level, scope, best_weight, best_sym, best_scope);
}

static void near set_scope_levels(Scope *scope, int level)
{
    for (; scope != 0; scope = scope->sibling) {
        scope->reg_level = level;
        set_scope_levels(scope->children, level);
    }
}

/* Use weight of an int, unsigned or near-pointer variable that may live in SI/DI; 0 = not eligible. */
static unsigned near register_var_weight(Symbol *sym)
{
    Type *t;
    unsigned w;
    unsigned bias;

    if (sym->sclass == 4)
        return 0;
    if (sym->sclass == 2)
        return 0;
    if (sym->flags & 0x88)
        return 0;
    t = sym->type;
    if (t->flags & 0x80)
        return 0;
    switch (t->kind) {
    case TK_INT:
    case TK_UINT:
    case TK_KIND7_SIZE2:
        break;
    default:
        return 0;
    }
    if (sym->flags & 0x40)                      /* declared register */
        w = 0x8000;
    else {
        if (opt_register_vars == 2)
            return 0;
        if ((func_flags & 7) == 3 && sym->sclass == 6)
            return 0;
        w = 0;
    }
    if ((unsigned)sym->uses > 0x7fff)
        w += 0x7fff;
    else
        w += sym->uses;
    if (sym->sclass == 6)
        bias = 2;
    else
        bias = 1;
    if (w < bias)
        return 0;
    return w - bias;
}

/* Moves the return value into AX, DX:AX or ST(0); small structs are retyped and tried again. */
void gen_return_value(Node *n)
{
    int mask;

again:
    switch (n->kind) {
    case TK_FLOAT:
    case TK_DOUBLE:
    case TK_LDOUBLE:
        mask = 0x8080;
        break;
    case TK_STRUCT:
        mask = ((Tag *)n->type->tag)->size;
        if (mask <= 4 && mask != 3) {
            retype_small_struct(n, mask);
            goto again;
        }
        if (func_flags & 8) {
            if (ds_not_dgroup)
                gen_insn(0xe7, (Node *)I_MOV, (Node *)R_DX, (Node *)n);
            else
                gen_op_r_r(I_MOV, R_DX, R_DS);
        }
        gen_insn(0xe6, (Node *)I_MOV, (Node *)R_AX, (Node *)n);
        return;
    case TK_LONG:
    case TK_ULONG:
    case TK_PTR_FAR_B:
        mask = R_AXDX;
        break;
    case TK_CHAR:
    case TK_UCHAR:
    case TK_SHORT:
    case TK_USHORT:
    case TK_KIND7_SIZE2:
    case TK_PTR_NEAR_A:
        mask = R_AX;
    }
    gen_value(n, mask);
}
