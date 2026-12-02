/* genexpr.c - expression code generator (segment 1abb).
 *
 * gen_expr_node generates code for one node of a lowered expression tree. It dispatches on the node's
 * op and kind through expr_table (63 ops x 19 kinds) and returns 1 once *pn holds the operand
 * that represents the result, so that gen_value can test it against the register class it wants.
 * gen_convert does the same for the conversion node (op 0x35), through conv_table. */

#include "tcc.h"

/* _BSS 3420:4F1C-4F2D, laid out by TCC in identifier-hash order */
char *bss_seg_name;                      /* 4F1C */
unsigned cur_segment;                    /* 4F20 */
char *code_seg_name;                     /* 4F22 */
char *data_seg_name;                     /* 4F26 */
char *bss_group_name;                    /* 4F2A */

/* Case of gen_expr_node's switch, by node op and kind. */
unsigned char expr_table[63][19] = {
    {0, 0, 0, 0, 0, 81, 81, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 81, 0},   /* op 0 */
    {0, 61, 61, 59, 59, 81, 81, 59, 65, 65, 59, 16, 62, 66, 66, 81, 81, 81, 56},   /* op 1 */
    {0, 43, 43, 44, 44, 81, 81, 44, 45, 45, 44, 17, 81, 81, 81, 81, 81, 81, 81},   /* op 2 */
    {0, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 2, 3, 4, 81, 81, 81, 81},   /* op 3 */
    {8, 8, 8, 8, 8, 81, 81, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 81, 8},   /* op 4 */
    {0, 60, 60, 59, 59, 81, 81, 59, 81, 81, 59, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 5 */
    {70, 70, 70, 70, 70, 81, 81, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 81, 70},   /* op 6 */
    {0, 61, 61, 59, 59, 81, 81, 59, 65, 65, 59, 16, 63, 67, 67, 81, 81, 81, 57},   /* op 7 */
    {0, 61, 61, 59, 59, 81, 81, 59, 65, 65, 59, 16, 63, 67, 67, 81, 81, 81, 57},   /* op 8 */
    {81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 9 */
    {81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 10 */
    {81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 11 */
    {81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 12 */
    {0, 25, 25, 25, 25, 81, 81, 25, 33, 32, 81, 74, 31, 31, 31, 81, 81, 81, 81},   /* op 13 */
    {0, 26, 26, 26, 26, 81, 81, 26, 33, 33, 81, 74, 31, 31, 31, 81, 81, 81, 81},   /* op 14 */
    {0, 81, 81, 46, 46, 81, 81, 46, 40, 40, 81, 81, 31, 31, 31, 81, 81, 81, 81},   /* op 15 */
    {0, 81, 81, 47, 47, 81, 81, 47, 41, 41, 81, 81, 31, 31, 31, 81, 81, 81, 81},   /* op 16 */
    {0, 81, 81, 47, 47, 81, 81, 47, 41, 41, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 17 */
    {0, 38, 38, 38, 38, 81, 81, 38, 42, 42, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 18 */
    {0, 38, 38, 38, 38, 81, 81, 38, 42, 42, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 19 */
    {0, 25, 25, 25, 25, 81, 81, 25, 33, 33, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 20 */
    {0, 25, 25, 25, 25, 81, 81, 25, 33, 32, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 21 */
    {0, 25, 25, 25, 25, 81, 81, 25, 33, 33, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 22 */
    {0, 53, 53, 48, 48, 81, 81, 48, 49, 49, 48, 49, 50, 52, 51, 81, 81, 81, 55},   /* op 23 */
    {0, 36, 36, 36, 36, 81, 81, 77, 10, 10, 81, 78, 30, 30, 30, 81, 81, 81, 81},   /* op 24 */
    {0, 36, 36, 36, 36, 81, 81, 77, 10, 10, 81, 78, 30, 30, 30, 81, 81, 81, 81},   /* op 25 */
    {0, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 26 */
    {0, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 27 */
    {0, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 28 */
    {0, 37, 37, 37, 37, 81, 81, 37, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 29 */
    {0, 37, 37, 37, 37, 81, 81, 37, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 30 */
    {0, 36, 36, 36, 36, 81, 81, 36, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 31 */
    {0, 36, 36, 36, 36, 81, 81, 36, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 32 */
    {0, 36, 36, 36, 36, 81, 81, 36, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 33 */
    {22, 22, 22, 22, 22, 81, 81, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 81, 22},   /* op 34 */
    {22, 22, 22, 22, 22, 81, 81, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 81, 22},   /* op 35 */
    {22, 22, 22, 22, 22, 81, 81, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 81, 22},   /* op 36 */
    {22, 22, 22, 22, 22, 81, 81, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 81, 22},   /* op 37 */
    {22, 22, 22, 22, 22, 81, 81, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 81, 22},   /* op 38 */
    {22, 22, 22, 22, 22, 81, 81, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 81, 22},   /* op 39 */
    {0, 34, 34, 34, 34, 81, 81, 34, 39, 39, 81, 81, 29, 29, 29, 81, 81, 81, 81},   /* op 40 */
    {0, 34, 34, 34, 34, 81, 81, 34, 35, 35, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 41 */
    {21, 21, 21, 21, 21, 81, 81, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 81, 21},   /* op 42 */
    {0, 61, 61, 59, 59, 81, 81, 59, 65, 65, 59, 16, 64, 68, 68, 81, 81, 81, 58},   /* op 43 */
    {0, 81, 81, 7, 7, 81, 81, 7, 6, 6, 5, 6, 81, 81, 81, 81, 81, 81, 81},   /* op 44 */
    {0, 81, 81, 79, 80, 81, 81, 79, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 45 */
    {0, 12, 12, 11, 11, 81, 81, 75, 9, 9, 81, 76, 30, 30, 30, 81, 81, 81, 81},   /* op 46 */
    {0, 12, 12, 11, 11, 81, 81, 75, 9, 9, 81, 76, 30, 30, 30, 81, 81, 81, 81},   /* op 47 */
    {0, 19, 19, 19, 19, 81, 81, 19, 19, 19, 19, 19, 20, 20, 20, 19, 81, 81, 18},   /* op 48 */
    {0, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 49 */
    {22, 22, 22, 22, 22, 81, 81, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 81, 22},   /* op 50 */
    {22, 22, 22, 22, 22, 81, 81, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 81, 22},   /* op 51 */
    {0, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 54, 81, 81},   /* op 52 */
    {1, 1, 1, 1, 1, 81, 81, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 81, 1},   /* op 53 */
    {13, 13, 13, 13, 13, 81, 81, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 81, 13},   /* op 54 */
    {23, 23, 23, 23, 23, 81, 81, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 81, 23},   /* op 55 */
    {24, 24, 24, 24, 24, 81, 81, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 81, 24},   /* op 56 */
    {81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 57 */
    {0, 81, 81, 28, 81, 81, 81, 81, 27, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 58 */
    {0, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 73, 81, 81, 81, 81, 81, 81, 81},   /* op 59 */
    {0, 71, 71, 69, 69, 81, 81, 15, 72, 72, 15, 14, 81, 81, 81, 81, 81, 81, 81},   /* op 60 */
    {81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 61 */
    {81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81, 81},   /* op 62 */
};

/* Case of gen_convert's switch, by the kind converted from and to. */
unsigned char conv_table[15][15] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 8, 8, 26, 26, 8, 12, 12, 8, 2, 15, 18, 18},
    {0, 6, 1, 9, 9, 26, 26, 9, 13, 13, 9, 2, 15, 19, 19},
    {0, 7, 7, 1, 1, 26, 26, 1, 10, 10, 1, 2, 15, 18, 18},
    {0, 7, 7, 1, 1, 26, 26, 1, 11, 11, 1, 2, 15, 19, 19},
    {0, 26, 26, 26, 26, 26, 26, 26, 26, 26, 1, 26, 26, 26, 26},
    {0, 26, 26, 26, 26, 26, 26, 26, 26, 26, 1, 26, 26, 26, 26},
    {0, 7, 7, 1, 1, 26, 26, 1, 3, 3, 1, 3, 15, 19, 19},
    {0, 14, 14, 14, 14, 26, 26, 14, 1, 1, 24, 1, 15, 20, 20},
    {0, 14, 14, 14, 14, 26, 26, 14, 5, 1, 24, 1, 15, 21, 21},
    {0, 7, 7, 1, 1, 1, 1, 1, 25, 25, 1, 25, 15, 19, 19},
    {0, 14, 14, 14, 14, 26, 26, 4, 1, 1, 24, 1, 15, 21, 21},
    {0, 16, 16, 16, 16, 26, 26, 16, 16, 16, 16, 2, 1, 17, 17},
    {0, 18, 19, 18, 19, 26, 26, 19, 22, 23, 19, 2, 17, 1, 17},
    {0, 18, 19, 18, 19, 26, 26, 19, 22, 23, 19, 2, 17, 17, 1},
};

static int near gen_convert(Node **pn, int mask);

int gen_expr_node(Node **pn, int mask)
{
    Node *src;
    Node *dst;
    Node *left;
    Node *right;
    short k;
    short insn;
    Label *end_label;
    Label *else_label;
    Node *n;
    int i;

    n = *pn;
    left = n->u.b.left;
    right = n->u.b.right;
    frame_reg_noted = 0;
    switch (expr_table[n->op][n->kind]) {
    case 1:
        return gen_convert(pn, mask);
    case 2: {
        Type *t;
        float f;

        __ld_to_float(&n->u.fval, &f);
        if (mask & 8) {
            src = n;
            n->op = OP_ICONST;
            n->kind = TK_LONG;
            n->u.ival = *(long *)&f;
        to_long:
            n = get_reg(mask, 0x8008, src->kind);
        move_long:
            gen_op_nhi_nhi(I_MOV, n, src);
            gen_op_nlo_nlo(I_MOV, n, src);
            *pn = n;
            break;
        }
        backend.select_segment3();
        k = segment_lens[SEG_STRING];
        for (i = 0; i < 4; i++)
            omf_put_data_byte(((char *)&f)[i]);
        t = basic_type(TK_FLOAT, 0);
        n = make_global_ref(t, &seg_symbol[SEG_STRING]);
        n->u.s.val = merge_string_literal(k);
        OPND_SEG(n) = 0;
        backend.begin_code_segment();
        *pn = n;
        break;
    }
    case 3: {
        Type *t;
        double d;

        backend.select_segment3();
        k = segment_lens[SEG_STRING];
        __ld_to_double(&n->u.fval, &d);
        for (i = 0; i < 8; i++)
            omf_put_data_byte(((char *)&d)[i]);
        t = basic_type(TK_DOUBLE, 0);
        n = make_global_ref(t, &seg_symbol[SEG_STRING]);
        n->u.s.val = merge_string_literal(k);
        OPND_SEG(n) = 0;
        backend.begin_code_segment();
        *pn = n;
        break;
    }
    case 4: {
        Type *t;

        backend.select_segment3();
        k = segment_lens[SEG_STRING];
        for (i = 0; i < 10; i++)
            omf_put_data_byte(n->u.fval[i]);
        t = basic_type(TK_LDOUBLE, 0);
        n = make_global_ref(t, &seg_symbol[SEG_STRING]);
        n->u.s.val = merge_string_literal(k);
        OPND_SEG(n) = 0;
        backend.begin_code_segment();
        *pn = n;
        break;
    }
    case 6:
        if (left->op == OP_CALL)
            fatal(0);
        dst = get_reg(mask, 0x8108, TK_PTR_FAR_B);
        OPND_FLAGS(dst) = 5;
        if (node_in_reg_class(dst, 0x8100)) {
            if (left->op == OP_GLOBAL) {
                k = left->u.s.val;
                gen_insn(0xd7, (Node *)I_MOV, dst, left);
                left->u.s.val = k;
            } else
                gen_insn(0xd5, (Node *)I_MOV, dst, (Node *)R_SS);
            gen_insn(0xda, (Node *)I_MOV, dst, dst);
            if (left->op == OP_GLOBAL)
            load_offset:
                gen_insn(0xce, (Node *)I_MOV, dst, left);
            else
            lea_offset:
                gen_insn(0xd1, (Node *)I_LEA, dst, left);
        } else if (left->op == OP_GLOBAL) {
            gen_insn(0xd6, (Node *)I_MOV, dst, left);
            gen_insn(0xdf, (Node *)I_MOV, dst, left);
        } else {
            gen_insn(0xdd, (Node *)I_MOV, dst, (Node *)R_SS);
            goto lea_offset;
        }
        *pn = dst;
        break;
    case 7:
        if (left->op == OP_CALL)
            fatal(0);
        left = gen_operand(left);
        release_operand(left);
        dst = get_reg(mask, 0x8013, TK_KIND7_SIZE2);
        if (left->op == OP_GLOBAL)
            goto load_offset;
        gen_op_n_n(I_LEA, dst, left);
        *pn = dst;
        break;
    case 8:
        release_operand(n);
        src = get_reg(mask, -1, n->kind);
        *pn = src;
        if (OPND_REG(n) == R_FLAGS) {
            gen_op(I_PUSHF);
            gen_op_n(I_POP, src);
            break;
        }
        switch (OPND_REG(src)) {
        case R_ESBX:
            if (OPND_REG(n) == R_BXCX) {
                gen_op_r_r(I_MOV, reg_hi_half(src), reg_hi_half(n));
                OPND_FLAGS(src) = OPND_FLAGS(n);
                break;
            }
        case R_ESDI:
        case R_ESSI:
        case R_AXDX:
        case R_BXCX:
            gen_op_r_r(I_MOV, reg_lo_half(src), reg_lo_half(n));
            gen_op_r_r(I_MOV, reg_hi_half(src), reg_hi_half(n));
        copy_flags:
            OPND_FLAGS(src) = OPND_FLAGS(n);
            break;
        default:
            if (n->kind <= TK_UCHAR)
                gen_op_nlo_nlo(0x51, src, n);
            else
                gen_op_n_n(I_MOV, src, n);
        }
        break;
    case 9:
        left = gen_operand(left);
        src = get_reg(mask, 0x8008, n->kind);
        release_operand(left);
        gen_op_r_nhi(I_MOV, reg_hi_half(src), left);
        gen_op_r_nlo(I_MOV, reg_lo_half(src), left);
        gen_insn(0x12, n, left, right);
        gen_insn(0x9b, n, left, right);
        *pn = src;
        break;
    case 10:
        right = gen_word_operand(right, 0x8008);
        left = gen_operand(left);
        gen_binary_operands(&right, 0x8008, &left, 0);
        release_operand(right);
        gen_insn(0x12, n, left, right);
        gen_insn(0x9b, n, left, right);
        *pn = left;
        break;
    case 11:
        if (left->op == 6) {
            src = gen_value(left, 0x8012);
            gen_op_n(I_PUSH, src);
            gen_arith(n, src, right);
            gen_op_n_n(I_MOV, left, src);
            gen_op_n(I_POP, src);
            *pn = src;
            break;
        }
        if (left->op == OP_BITFIELD) {
            *pn = gen_bitfield_op(n, mask);
            break;
        }
        if (!(mask & 0x8000))
            k = reg_is_free(mask);
        left = gen_operand(left);
        if (!(mask & 0x8000) && k && !reg_is_free(mask))
            mask = 0x8062;
        src = get_reg(mask, 0x8062, n->kind);
        release_operand(left);
        gen_op_n_n(I_MOV, src, left);
    arith_src:
        gen_arith(n, left, right);
        *pn = src;
        break;
    case 12:
        left = gen_operand(left);
        src = get_reg(mask, 0x8006, n->kind);
        release_operand(left);
        gen_op_nlo_nlo(I_MOV, src, left);
        gen_insn(0x52, n, left, right);
        *pn = src;
        break;
    case 13:
        *pn = gen_call(n);
        if (n->kind == TK_STRUCT && mask == 3) {
            gen_op_r_r(I_MOV, R_ES, R_DX);
            gen_op_r_r(I_MOV, R_BX, R_AX);
            release_operand(*pn);
            *pn = n = get_reg(3, 3, TK_KIND7_SIZE2);
            OPND_SEG(n) = R_ES;
        }
        break;
    case 14:
        src = get_reg(mask, 0x8108, TK_PTR_FAR_B);
        gen_op_nlo(I_POP, src);
        gen_op_nhi(I_POP, src);
        *pn = src;
        goto copy_flags;
    case 15:
        src = get_reg(mask, 0x8273, TK_KIND7_SIZE2);
        gen_op_n(I_POP, src);
        *pn = src;
        goto copy_flags;
    case 16:
        src = gen_operand(n);
        release_operand(src);
        n = get_reg(mask, 0x8108, TK_PTR_FAR_B);
        OPND_FLAGS(n) = OPND_FLAGS(src);
        if (!node_in_reg_class(n, 0x8100))
            goto move_long;
        gen_op_n_n(I_LES, n, src);
        *pn = n;
        break;
    case 17:
        src = get_reg(mask, 0x8108, TK_PTR_FAR_B);
        OPND_FLAGS(src) = OPND_FLAGS(n);
        if (node_in_reg_class(src, 0x8100)) {
            gen_insn(0xd3, (Node *)I_MOV, src, n);
            gen_insn(0xe2, (Node *)I_MOV, (Node *)R_ES, src);
        } else
            gen_op_nhi_nhi(I_MOV, src, n);
        gen_op_nlo_nlo(I_MOV, src, n);
        *pn = src;
        break;
    case 18:
        src = right->u.b.left;
        dst = right->u.b.right;
        end_label = new_label_with_buf();
        else_label = new_label_with_buf();
        spill_all_registers();
        cond_jump_false_simple(left, else_label);
        *pn = gen_cond_expr(src, dst, end_label, else_label, mask);
        code_label(end_label);
        break;
    case 19:
        src = right->u.b.left;
        dst = right->u.b.right;
        end_label = new_label_with_buf();
        else_label = new_label_with_buf();
        spill_all_registers();
        cond_jump_false_simple(left, else_label);
        if (n->kind == TK_KIND_F)
            gen_expr_discard(src);
        else
            src = gen_value(src, mask);
        code_jump(end_label);
        code_label(else_label);
        if (n->kind == TK_KIND_F) {
            gen_expr_discard(dst);
            *pn = 0;
        } else {
            release_operand(src);
            *pn = gen_value(dst, OPND_REG(src));
        }
        code_label(end_label);
        break;
    case 20:
        src = right->u.b.left;
        dst = right->u.b.right;
        end_label = new_label_with_buf();
        else_label = new_label_with_buf();
        spill_all_registers();
        cond_jump_false_simple(left, else_label);
        release_operand(gen_value(src, 0x8080));
        code_jump(end_label);
        code_label(else_label);
        *pn = gen_value(dst, 0x8080);
        code_label(end_label);
        break;
    case 21:
        src = left->u.b.left;
        right = left->u.b.right;
        i = src->kind;
        if (i <= TK_UINT && left->op == OP_NE && right->op == OP_ICONST && right->u.ival == 0) {
            if (i <= TK_UCHAR) {
                left = gen_value(src, 0x8003);
                gen_op_nlo(I_NEG, left);
                gen_op_nlo_nlo(I_SBB, left, left);
                gen_op_nlo(I_INC, left);
                if (n->kind > TK_UCHAR)
                    gen_op(I_CBW);
                left->kind = TK_SHORT;
            } else {
                left = gen_value(src, 0x8013);
                gen_op_n(I_NEG, left);
                gen_op_n_n(I_SBB, left, left);
                gen_op_n(I_INC, left);
            }
        store_left:
            *pn = left;
            break;
        }
    case 22:
        src = make_int_const(typ_short, 0L);
        dst = make_int_const(typ_short, 1L);
        src = make_node(OP_COLON, typ_short, dst, src);
        *pn = make_node(OP_COND, typ_short, n, src);
        break;
    case 23:
        if (mask == -1) {
            gen_expr_root(left);
            *pn = 0;
        } else
            *pn = gen_value(left, mask);
        gen_expr_root(right);
        break;
    case 24:
        gen_expr_root(left);
        *pn = right;
        break;
    case 25:
        k = n->kind <= TK_UCHAR ? 0x8006 : 0x8013;
        if (OPND_MODE(n) < 0) {
            src = left;
            dst = right;
        } else {
            src = right;
            dst = left;
        }
        src = gen_value(src, mask);
        dst = gen_operand_or_value(dst, k);
        gen_binary_operands(&src, mask, &dst, k);
        release_operand(dst);
        *pn = src;
        k = n->kind <= TK_UCHAR ? 0x52 : 0x49;
        gen_insn(k, n, src, dst);
        break;
    case 26:
        k = n->kind <= TK_UCHAR ? 0x8006 : 0x8013;
        if (OPND_MODE(n) < 0) {
            left = gen_value(left, mask);
            right = gen_operand_or_value(right, k);
            gen_binary_operands(&left, mask, &right, k);
        } else {
            right = gen_operand_or_value(right, k);
            if (right->op == OP_DEREF && !(mask & 2))
                right = gen_value(right, k);
            left = gen_value(left, mask);
            gen_binary_operands(&right, k, &left, mask);
        }
        release_operand(right);
        *pn = left;
        if (n->kind <= TK_UCHAR)
            gen_op_nlo_nlo(I_SUB, left, right);
        else
            gen_op_n_n(I_SUB, left, right);
        break;
    case 27:
        if (left->kind == TK_PTR_FAR_B) {
            if (OPND_MODE(n) < 0) {
                left = gen_value(left, 0x16);
                right = gen_value(right, 0x17);
                gen_binary_operands(&left, 0x16, &right, 0x17);
            } else {
                right = gen_value(right, 0x17);
                left = gen_value(left, 0x16);
                gen_binary_operands(&right, 0x17, &left, 0x16);
            }
            release_operand(left);
            release_operand(right);
            backend.emit_call("psbp@");
            *pn = get_reg(0x16, 0x16, TK_LONG);
            break;
        }
        if (OPND_MODE(n) < 0) {
            left = gen_value(left, 0x8400);
            right = gen_operand_or_value(right, 0x8013);
            gen_binary_operands(&left, 0x8400, &right, 0x8013);
        } else {
            right = gen_operand_or_value(right, 0x8013);
            left = gen_value(left, 0x8400);
            gen_binary_operands(&right, 0x8013, &left, 0x8400);
        }
        release_operand(right);
        release_operand(left);
        if (OPND_REG(left) == R_AX) {
            i = 0x16;
            k = R_DX;
        } else {
            i = 0x17;
            k = R_CX;
        }
        *pn = src = get_reg(i, i, TK_LONG);
        if (right->op != OP_REGVAR || OPND_REG(right) != k) {
            gen_op_r_r(I_XOR, k, k);
            gen_op_n_n(I_SUB, left, right);
        } else {
            gen_op_n_n(I_SUB, left, right);
            gen_op_r_i(I_MOV, k, 0);
        }
        gen_op_r_i(I_SBB, k, 0);
        break;
    case 28:
        if (OPND_MODE(n) < 0) {
            left = gen_value(left, mask);
            right = gen_operand_or_value(right, 0x8013);
            gen_binary_operands(&left, mask, &right, 0x8013);
        } else {
            right = gen_operand_or_value(right, 0x8013);
            left = gen_value(left, mask);
            gen_binary_operands(&right, 0x8013, &left, mask);
        }
        release_operand(right);
        *pn = left;
        gen_op_n_n(I_SUB, left, right);
        break;
    case 29:
        *pn = gen_value(left, 0x8080);
        gen_op(I_FCHS);
        break;
    case 30:
        *pn = gen_float_incdec(n, left);
        break;
    case 31:
        *pn = gen_float_binop(n, left, right);
        break;
    case 32:
        if (is_long_shl16(left, right)) {
            *pn = gen_long_helper_op(left, right, mask);
            break;
        }
    mode_order:
        if (OPND_MODE(n) < 0) {
        left_first:
            src = left;
            dst = right;
            goto ordered;
    case 33:
            if (n->op == OP_SUB)
                goto left_first;
            goto mode_order;
        }
        src = right;
        dst = left;
    ordered:
        src = gen_value(src, 0x8008);
        dst = gen_operand_or_value(dst, 0x8008);
        gen_binary_operands(&src, mask, &dst, 0x8008);
        gen_insn(0x12, n, src, dst);
        gen_insn(0x9b, n, src, dst);
        release_operand(dst);
        *pn = src;
        break;
    case 34:
        left = gen_value(left, mask);
        gen_insn(0x48, n, left, 0);
        goto store_left;
    case 35:
        left = gen_value(left, mask);
        gen_op_nlo(I_NOT, left);
        gen_op_nhi(I_NOT, left);
        goto store_left;
    case 36:
        if (left->op == OP_BITFIELD) {
            *pn = gen_bitfield_op(n, mask);
            break;
        }
        if (left->op == 6) {
            src = gen_value(left, 0x8012);
            gen_arith(n, src, right);
            gen_op_n_n(I_MOV, left, src);
        store_src:
            *pn = src;
            break;
        }
        k = n->kind <= TK_UCHAR ? 0x8006 : 0x8013;
        if (!is_reg_or_label(left))
            right = gen_word_operand(right, k);
        else
            right = gen_operand_or_value(right, k);
        left = gen_operand(left);
        gen_binary_operands(&right, k, &left, 0);
        k = n->kind <= TK_UCHAR ? 0x52 : 0x49;
        gen_insn(k, n, left, right);
        release_operand(right);
        goto store_left;
    case 37:
        if (opt_186 && right->op == OP_ICONST) {
            left = gen_operand(left);
            if (n->kind == TK_USHORT || n->kind == TK_UCHAR)
                insn = 0x8c;
            else
                insn = 0x4c;
            i = 1;
            if ((k = right->u.ival) == 0)
                i = 0;
        } else if (right->op == OP_ICONST && right->u.ival >= 0 && right->u.ival < 4) {
            left = gen_operand(left);
            if (n->kind == TK_USHORT || n->kind == TK_UCHAR)
                insn = 0x8c;
            else
                insn = 0x4c;
            i = right->u.ival;
            k = 1;
        } else {
            dst = gen_value(right, R_CX);
            left = gen_operand(left);
            gen_binary_operands(&dst, R_CX, &left, 0);
            if (n->kind == TK_USHORT || n->kind == TK_UCHAR)
                insn = 0x8d;
            else
                insn = 0x4d;
            release_operand(dst);
            i = 1;
            k = 0x10;
        }
        while (i-- > 0)
            gen_insn(insn, n, left, (Node *)k);
        goto store_left;
    case 38:
        if (opt_186 && right->op == OP_ICONST) {
            left = gen_value(left, mask);
            if (n->kind == TK_USHORT || n->kind == TK_UCHAR)
                insn = 0x8c;
            else
                insn = 0x4c;
            i = 1;
            if ((k = right->u.ival) == 0)
                i = 0;
        } else if (right->op == OP_ICONST && right->u.ival >= 0 && right->u.ival < 4) {
            left = gen_value(left, mask);
            if (n->kind == TK_USHORT || n->kind == TK_UCHAR)
                insn = 0x8c;
            else
                insn = 0x4c;
            i = right->u.ival;
            k = 1;
        } else {
            if (mask == R_CX)
                mask = 0x8013;
            if (OPND_MODE(n) < 0) {
                left = gen_value(left, mask);
                dst = gen_value(right, 0x10);
                gen_binary_operands(&left, mask, &dst, 0x10);
            } else {
                dst = gen_value(right, 0x10);
                left = gen_value(left, mask);
                gen_binary_operands(&dst, 0x10, &left, mask);
            }
            if (n->kind == TK_USHORT || n->kind == TK_UCHAR)
                insn = 0x8d;
            else
                insn = 0x4d;
            release_operand(dst);
            i = 1;
            k = 0x10;
        }
        if (left->kind <= TK_UCHAR)
            insn += 8;
        while (i-- > 0)
            gen_insn(insn, n, left, (Node *)k);
        goto store_left;
    case 39:
        left = gen_value(left, 0x8008);
        gen_op_nhi(I_NEG, left);
        gen_op_nlo(I_NEG, left);
        gen_insn(0xdc, (Node *)I_SBB, left, 0);
        goto store_left;
    case 40:
        if (OPND_MODE(n) < 0) {
            src = left;
            dst = right;
        } else {
            src = right;
            dst = left;
        }
        src = gen_value(src, 0x8008);
        dst = gen_value(dst, 0x8008);
        gen_binary_operands(&src, 0x8008, &dst, 0x8008);
        release_operand(src);
        release_operand(dst);
        gen_runtime_helper_call(n);
        *pn = get_reg(0x16, 0x16, n->kind);
        break;
    case 41:
        spill_all_registers();
        gen_push_arg_int(right);
        gen_push_arg_int(left);
        gen_runtime_helper_call(n);
        sp_offset += 8;
        *pn = get_reg(mask, 0x16, n->kind);
        break;
    case 42:
        if (OPND_MODE(n) < 0) {
            if (right->op == OP_ICONST && right->u.ival == 16) {
                if (n->op == OP_SHL) {
                    left = gen_value(left, 0x8008);
                    gen_insn(0xda, (Node *)I_MOV, left, left);
                    gen_op_nlo_nlo(I_XOR, left, left);
                    goto store_left;
                }
                if (n->kind == TK_ULONG) {
                    left = gen_value(left, 0x8008);
                    gen_insn(0xd3, (Node *)I_MOV, left, left);
                    gen_op_nhi_nhi(I_XOR, left, left);
                    goto store_left;
                }
                left = gen_value(left, 0x16);
                gen_op_r_r(I_MOV, R_AX, R_DX);
                gen_op(I_CWD);
                goto store_left;
            }
            if (right->op == OP_ICONST && right->u.ival == 1) {
                left = gen_value(left, 0x8008);
                if (n->op == OP_SHL) {
                    gen_insn(0xd4, (Node *)I_SHL, left, (Node *)1);
                    gen_insn(0xdc, (Node *)I_RCL, left, (Node *)1);
                    goto store_left;
                }
                if (n->kind == TK_ULONG)
                    gen_insn(0xdc, (Node *)I_SHR, left, (Node *)1);
                else
                    gen_insn(0xdc, (Node *)I_SAR, left, (Node *)1);
                gen_insn(0xd4, (Node *)I_RCR, left, (Node *)1);
                goto store_left;
            }
            left = gen_value(left, 0x16);
            right = gen_value(right, R_CX);
            gen_binary_operands(&left, 0x16, &right, R_CX);
        } else {
            right = gen_value(right, R_CX);
            left = gen_value(left, 0x16);
            gen_binary_operands(&right, R_CX, &left, 0x16);
        }
        release_operand(get_reg(R_BX, R_BX, TK_INT));
        gen_runtime_helper_call(n);
        release_operand(right);
        goto store_left;
    case 43:
        *pn = get_reg(mask, 0x8066, n->kind);
        gen_op_nlo_nlo(0x51, *pn, n);
        break;
    case 44:
        *pn = get_reg(mask, 0x8273, n->kind);
        gen_op_n_n(I_MOV, *pn, n);
        break;
    case 45:
        src = n;
        goto to_long;
    case 46:
        if (OPND_MODE(n) < 0) {
            src = left;
            dst = right;
        } else {
            src = right;
            dst = left;
        }
        src = gen_value(src, 1);
        if (!opt_186 || dst->op != OP_ICONST) {
            dst = gen_simple_operand(dst, 0x8020);
            gen_binary_operands(&src, 1, &dst, 0x8020);
        }
        release_operand(src);
        release_operand(dst);
        release_operand(get_reg(mask, 0x16, TK_SHORT));
        gen_op_n(I_MUL, dst);
        *pn = get_reg(mask, R_AX, TK_USHORT);
        break;
    case 47:
        src = gen_value(left, 1);
        dst = gen_simple_operand(right, 0x8040);
        gen_binary_operands(&src, 1, &dst, 0x8040);
        release_operand(src);
        release_operand(dst);
        release_operand(get_reg(R_DX, R_DX, TK_SHORT));
        if (n->op != OP_MOD)
            *pn = get_reg(mask, R_AX, n->kind);
        else
            *pn = get_reg(mask, R_DX, n->kind);
        if (left->kind != TK_SHORT) {
            gen_op_r_r(I_XOR, R_DX, R_DX);
            k = I_DIV;
        } else {
            gen_op(I_CWD);
            k = I_IDIV;
        }
        gen_op_n(k, dst);
        break;
    case 48:
        if (left->op == OP_BITFIELD) {
            *pn = gen_bitfield_assign(left, right, mask);
            break;
        }
        if (left->op == 6) {
            if (right->op == 6 && !opt_speed) {
                gen_op_n(I_PUSH, right);
                gen_op_n(I_POP, left);
            } else {
                right = gen_simple_operand(right, 0x8012);
                gen_op_n_n(I_MOV, left, right);
            }
            *pn = right;
            break;
        }
        if (left->op == OP_LABEL) {
            if (is_simple_operand(right)) {
                right = gen_operand(right);
                release_operand(right);
                gen_op_n_n(I_MOV, left, right);
                goto store_left;
            }
            if (!tree_uses_value(right, OPND_REG(left))) {
                free_reg(OPND_REG(left));
                n = gen_value(right, OPND_REG(left));
                reg_reset(OPND_REG(left));
                n->op = OP_LABEL;
                *pn = n;
                break;
            }
        }
        if (mask != -1)
            right = gen_value(right, mask);
        else if (node_in_reg_class(left, 0x8200) && !tree_uses_value(right, OPND_REG(left))) {
            right = gen_value(right, OPND_REG(left));
            *pn = right;
            break;
        } else if (!node_in_reg_class(right, 0x8200))
            right = gen_word_operand(right, 0x8013);
        if (left->op == OP_REGVAR && OPND_REG(left) == R_FLAGS) {
            right = gen_simple_operand(right, 0x8013);
            gen_op_n(I_PUSH, right);
            gen_op(I_POPF);
            *pn = right;
            break;
        }
        left = gen_operand(left);
        gen_binary_operands(&right, mask, &left, 0);
        gen_op_n_n(I_MOV, left, right);
        release_operand(left);
        *pn = right;
        break;
    case 49:
        if (mask != -1) {
            right = gen_value(right, 0x8008);
            left = gen_operand(left);
            gen_binary_operands(&right, 0x8008, &left, 0);
        } else {
            if (left->op == OP_DEREF || symbol_is_near(left))
                mask = 0x8008;
            right = gen_word_operand(right, mask);
            left = gen_operand(left);
            gen_binary_operands(&right, mask, &left, 0);
        }
        gen_op_nhi_nhi(I_MOV, left, right);
        gen_op_nlo_nlo(I_MOV, left, right);
        release_operand(left);
        *pn = right;
        break;
    case 50:
        if ((mask & 8) && (right->op == OP_FCONST || is_simple_operand(right))) {
            n->kind = TK_LONG;
            left->kind = TK_LONG;
            break;
        }
        right = gen_value(right, 0x8080);
        left = gen_operand(left);
        release_operand(left);
        if (right->op != OP_REGVAR) {
            gen_fpu_load_ldouble();
            right = get_reg(0x8080, 0x8080, TK_DOUBLE);
        }
        if (mask == -1)
            gen_op_n(I_FSTP_17, left);
        else
            gen_op_n(I_FST_18, left);
    fwait:
        gen_op(I_FWAIT);
        *pn = right;
        break;
    case 51:
        right = gen_value(right, 0x8080);
        left = gen_operand(left);
        if (right->op != OP_REGVAR)
            gen_fpu_load_ldouble();
        else
            release_operand(right);
        gen_op_n(I_FSTP_1A, left);
        gen_op(I_FWAIT);
        goto store_left;
    case 52:
        if (mask == -1 && left->op >= OP_GLOBAL && left->op <= OP_VARARGS && right->op >= OP_GLOBAL
            && right->op <= OP_VARARGS && (!symbol_is_near(left) || !symbol_is_near(right))) {
            gen_store_float_const(left, right);
            *pn = right;
            break;
        }
        right = gen_value(right, 0x8080);
        left = gen_operand(left);
        release_operand(left);
        if (right->op != OP_REGVAR) {
            gen_fpu_load_ldouble();
            right = get_reg(0x8080, 0x8080, TK_DOUBLE);
        }
        if (mask == -1)
            gen_op_n(I_FSTP, left);
        else
            gen_op_n(I_FST, left);
        goto fwait;
    case 53:
        if (mask != -1)
            right = gen_value(right, mask);
        else if (node_in_reg_class(left, 0x8004)) {
            right = gen_value(right, OPND_REG(left));
            *pn = right;
            break;
        } else if (!node_in_reg_class(right, 0x8004))
            right = gen_word_operand(right, 0x8002);
        left = gen_operand(left);
        gen_binary_operands(&right, 0x8002, &left, 0);
        gen_op_nlo_nlo(0x51, left, right);
        release_operand(left);
        *pn = right;
        break;
    case 54:
        if (left->op == OP_ASSIGN) {
            gen_op_r(I_PUSH, R_SS);
            gen_op_r_n(I_LEA, R_AX, left->u.b.left);
            gen_op_r(I_PUSH, R_AX);
            src = left->u.b.right;
            gen_op_r(I_PUSH, R_DS);
            gen_insn(0xe6, (Node *)I_MOV, (Node *)R_AX, src);
            gen_op_r(I_PUSH, R_AX);
            gen_op_r_n(I_MOV, R_CX, right);
            backend.emit_call("scopy@");
            sp_offset += 8;
        }
        *pn = 0;
        break;
    case 55:
        *pn = gen_push_struct(n, mask);
        break;
    case 56:
        n = gen_operand(n);
        *pn = get_reg(mask, 0x8011, TK_KIND7_SIZE2);
        gen_insn(0xce, (Node *)I_MOV, *pn, n);
        OPND_SEG(*pn) = OPND_SEG(n);
        break;
    case 57:
        *pn = get_reg(mask, 0x8011, TK_KIND7_SIZE2);
        gen_op_n_n(I_LEA, *pn, n);
        OPND_SEG(*pn) = R_SS;
        break;
    case 58:
        if (left->kind == TK_PTR_FAR_B) {
            *pn = take_lo_half(gen_value(left, 0x8100));
            (*pn)->kind = TK_INT;
            OPND_SEG(*pn) = R_ES;
            break;
        }
        k = segreg_for_modifier(OPND_FLAGS(left));
        *pn = gen_value(left, 0x8011);
        OPND_SEG(*pn) = k;
        break;
    case 59:
        n = gen_operand(n);
        release_operand(n);
        *pn = get_reg(mask, 0x8a73, n->kind);
        gen_op_n_n(I_MOV, *pn, n);
        break;
    case 60:
        k = n->kind;
        *pn = get_reg(mask, 0x8002, TK_SHORT);
        n->kind = TK_SHORT;
        gen_op_n_n(I_MOV, *pn, n);
        (*pn)->kind = k;
        break;
    case 61:
        n = gen_operand(n);
        release_operand(n);
        *pn = get_reg(mask, 0x8006, n->kind);
        gen_insn(0xd1, (Node *)0x51, *pn, n);
        break;
    case 62:
    case 63:
        if (mask & 8)
            goto set_long;
        goto fload;
    case 64:
        if (mask & 8) {
        set_long:
            n->kind = TK_LONG;
            break;
        }
    fload:
        n = gen_operand(n);
        release_operand(n);
        *pn = get_reg(0x8080, 0x8080, TK_DOUBLE);
        gen_op_n(I_FLD_16, n);
        break;
    case 65:
        n = gen_operand(n);
        release_operand(n);
        *pn = get_reg(mask, 0x8008, n->kind);
        gen_op_nhi_nhi(I_MOV, *pn, n);
        gen_op_nlo_nlo(I_MOV, *pn, n);
        break;
    case 66:
    case 67:
    case 68:
        n = gen_operand(n);
        release_operand(n);
        *pn = get_reg(0x8080, 0x8080, TK_DOUBLE);
        gen_op_n(n->kind == TK_LDOUBLE ? I_FLD_19 : I_FLD, n);
        break;
    case 69:
        n = get_reg(mask, 0x8273, n->kind);
        gen_op_n(I_POP, n);
        *pn = n;
        break;
    case 70:
        src = get_reg(mask, 0x8013, TK_USHORT);
        gen_op_n_n(I_MOV, src, n);
        goto store_src;
    case 71:
        n = get_reg(mask, 0x8002, n->kind);
        gen_op_n(I_POP, n);
        *pn = n;
        break;
    case 72:
        n = get_reg(mask, 0x8008, n->kind);
        gen_op_nlo(I_POP, n);
        gen_op_nhi(I_POP, n);
        *pn = n;
        break;
    case 74:
        if ((OPND_FLAGS(n) & 0xf) == 6) {
            int lmask;
            int rmask;

            if (type_kind_flags[left->kind - 1] & 0x14) {
                lmask = 0x16;
                rmask = 0x17;
            } else {
                lmask = 0x17;
                rmask = 0x16;
            }
            if (OPND_MODE(n) < 0) {
                left = gen_value(left, lmask);
                right = gen_value(right, rmask);
                gen_binary_operands(&left, lmask, &right, rmask);
            } else {
                right = gen_value(right, rmask);
                left = gen_value(left, lmask);
                gen_binary_operands(&right, rmask, &left, lmask);
            }
            if (n->op == OP_ADD)
                backend.emit_call("padd@");
            else
                backend.emit_call("psub@");
            release_operand(right);
            *pn = left;
            OPND_FLAGS(*pn) = 6;
            break;
        }
        if (n->op == OP_SUB || OPND_MODE(n) < 0 || const_operand_class(right)) {
            dst = left;
            src = right;
        } else {
            src = left;
            dst = right;
        }
        if (dst->kind == TK_PTR_FAR_B) {
            left = gen_value(dst, mask);
            if (src->op != OP_ICONST) {
                src = gen_simple_operand(src, 0x8012);
                gen_binary_operands(&left, mask, &src, 0x8012);
            }
            gen_insn(0x51, n, left, src);
            release_operand(src);
            *pn = left;
        } else {
            if (dst->op != OP_ICONST) {
                if (dst->op == OP_DEREF || symbol_is_near(dst))
                    dst = gen_value(dst, 0x8012);
                else
                    dst = gen_simple_operand(dst, 0x8012);
            }
            left = gen_value(src, mask);
            gen_binary_operands(&dst, 0x8012, &left, mask);
            gen_insn(0x51, n, left, dst);
            release_operand(dst);
        }
        goto store_left;
    case 75:
        left = gen_operand(left);
        if (left->op == OP_DEREF || OPND_SEG(left) == R_ES)
            k = 0x8002;
        else
            k = 0x8013;
        src = get_reg(mask, k, n->kind);
        gen_op_n_n(I_MOV, src, left);
        gen_arith(n, left, right);
        release_operand(left);
        goto store_src;
    case 76:
        if ((OPND_FLAGS(n) & 0xf) == 6) {
            if (left->op != OP_DEREF) {
                left = make_node(OP_ADDR, 0, left, 0);
                left->kind = TK_PTR_FAR_B;
                OPND_FLAGS(left) = 5;
            } else
                left = left->u.b.left;
            right->kind = TK_SHORT;
            release_operand(get_reg(0x16, 0x16, TK_PTR_FAR_B));
            release_operand(get_reg(0x10, 0x10, TK_INT));
            release_operand(gen_value(left, 7));
            release_operand(gen_value(right, R_AX));
            if (n->op == OP_POSTDEC)
                backend.emit_call("pdea@");
            else
                backend.emit_call("pina@");
            *pn = get_reg(0x16, 0x16, TK_PTR_FAR_B);
            OPND_FLAGS(*pn) = 5;
            break;
        }
        left = gen_operand(left);
        if (OPND_SEG(left) == R_ES || left->op == OP_DEREF)
            k = 0x8008;
        else
            k = 0x8108;
        src = get_reg(mask, k, TK_PTR_FAR_B);
        OPND_FLAGS(src) = OPND_FLAGS(n);
        release_operand(left);
        if (node_in_reg_class(src, 0x8100))
            gen_op_n_n(I_LES, src, left);
        else {
            gen_op_nhi_nhi(I_MOV, src, left);
            gen_op_nlo_nlo(I_MOV, src, left);
        }
        goto arith_src;
    case 77:
        if (!is_reg_or_label(left))
            right = gen_word_operand(right, 0x8013);
        else
            right = gen_operand_or_value(right, 0x8013);
        left = gen_operand(left);
        gen_binary_operands(&right, 0x8013, &left, 0);
        gen_arith(n, left, right);
        release_operand(right);
        goto store_left;
    case 78:
        if ((OPND_FLAGS(n) & 0xf) == 6) {
            if (left->op != OP_DEREF) {
                left = make_node(OP_ADDR, 0, left, 0);
                left->kind = TK_PTR_FAR_B;
                OPND_FLAGS(left) = 5;
            } else
                left = left->u.b.left;
            release_operand(get_reg(R_ES, R_ES, 3));
            if (left->kind != TK_PTR_FAR_B)
                k = R_AX;
            else
                k = 0x16;
            if (OPND_MODE(n) < 0) {
                left = gen_value(left, k);
                right = gen_value(right, 0x17);
                gen_binary_operands(&left, k, &right, 0x17);
            } else {
                right = gen_value(right, 0x17);
                left = gen_value(left, k);
                gen_binary_operands(&right, 0x17, &left, k);
            }
            if (k == R_AX) {
                release_operand(get_reg(R_DX, R_DX, TK_INT));
                if ((k = OPND_FLAGS(left)) == 0)
                    k = 4;
                gen_op_r_r(I_MOV, R_DX, segreg_for_modifier(k));
                release_operand(left);
                left = get_reg(0x16, 0x16, TK_PTR_FAR_B);
                OPND_FLAGS(left) = 5;
            }
            if (n->op == OP_SUB_ASG)
                backend.emit_call("psba@");
            else
                backend.emit_call("pada@");
            release_operand(right);
            *pn = left;
            OPND_FLAGS(*pn) = 5;
            break;
        }
        right = gen_word_operand(right, 0x8013);
        left = gen_operand(left);
        gen_binary_operands(&right, 0x8013, &left, 0);
        gen_arith(n, left, right);
        release_operand(right);
        goto store_left;
    case 79:
        left = n->u.bf.obj;
        k = 16 - (n->u.bf.pos + n->u.bf.width);
        left->kind = TK_SHORT;
        left = gen_value(left, mask);
        if (k != 0)
            gen_shift_const(left, I_SHL, k);
        if ((k = 16 - n->u.bf.width) != 0)
            gen_shift_const(left, I_SAR, k);
        goto store_left;
    case 80:
        left = n->u.bf.obj;
        k = (1 << n->u.bf.width) - 1;
        left->kind = TK_USHORT;
        left = gen_value(left, mask);
        if (n->u.bf.pos != 0)
            gen_shift_const(left, I_SHR, n->u.bf.pos);
        gen_op_n_i(I_AND, left, k);
        goto store_left;
    case 5:
    case 73:
    case 81:
        fatal(0);
    }
    return 1;
}

static int near gen_convert(Node **pn, int mask)
{
    int from;
    int to;
    int a;
    int b;
    Node *tmp;
    Node *left;
    Node *n;
    n = *pn;
    left = n->u.b.left;
    to = n->kind;
    from = n->u.b.left->kind;
    switch (conv_table[from][to]) {
    case 1:
        left = gen_simple_operand(left, mask);
        left->kind = n->kind;
        *pn = left;
        break;
    case 2:
        a = OPND_FLAGS(n);
        b = n->kind;
        n->kind = TK_ULONG;
        n = gen_value(n, mask);
        n->kind = b;
        OPND_FLAGS(n) = a;
        *pn = n;
        break;
    case 3:
        a = segreg_for_modifier(OPND_FLAGS(left));
        if ((mask & 0x100) || mask == 7) {
            left = gen_value(left, 3);
            release_operand(left);
            if (a != R_ES) {
                release_operand(get_reg(1, 1, 3));
                gen_move_reg(a, R_ES, 1);
            }
            left = get_reg(mask, 7, 9);
        } else {
            left = gen_value(left, 1);
            release_operand(left);
            gen_op_r_r(I_MOV, R_DX, a);
            left = get_reg(mask, 0x16, 9);
        }
        *pn = left;
        left->kind = n->kind;
        OPND_FLAGS(left) = OPND_FLAGS(n);
        break;
    case 4:
        if (!is_simple_operand(left))
            left = take_lo_half(gen_value(left, 0x8008));
        *pn = left;
        left->kind = n->kind;
        OPND_FLAGS(left) = OPND_FLAGS(n);
        break;
    case 5:
        left = gen_value(left, 0x8008);
        left->kind = TK_LONG;
        *pn = left;
        break;
    case 6:
        left = gen_value(left, 0x8002);
        left->kind = TK_CHAR;
        *pn = left;
        break;
    case 7:
        if (left->op == OP_LABEL)
            left = gen_value(left, 0x8002);
        else
            left = gen_simple_operand(left, 0x8002);
        left->kind = n->kind;
        *pn = left;
        break;
    case 8:
        left = gen_value(left, 1);
        gen_op(I_CBW);
        left->kind = n->kind;
        *pn = left;
        break;
    case 9:
        left = gen_value(left, 0x8002);
        gen_insn(0xdc, (Node *)0x51, left, 0);
    set_kind:
        left->kind = n->kind;
        *pn = left;
        break;
    case 10:
        release_operand(gen_value(left, 1));
        *pn = get_reg(mask, 0x16, n->kind);
        gen_op(I_CWD);
        break;
    case 11:
        if (mask == 0x17)
            a = 3;
        else if (mask == 0x16)
            a = 1;
        else
            a = 0x8400;
        left = gen_value(left, a);
        release_operand(left);
        if (OPND_REG(left) == R_AX) {
            a = 0x16;
            b = R_DX;
        } else {
            a = 0x17;
            b = R_CX;
        }
        release_operand(get_reg(a, a, 0));
        gen_op_r_r(I_XOR, b, b);
        *pn = get_reg(mask, a, n->kind);
        break;
    case 12:
        release_operand(gen_value(left, 1));
        *pn = get_reg(mask, 0x16, n->kind);
        gen_op(I_CBW);
        gen_op(I_CWD);
        break;
    case 13:
        release_operand(gen_value(left, 1));
        *pn = get_reg(mask, 0x16, n->kind);
        gen_op_r_r(0x52, R_AH, R_AH);
        gen_op_r_r(I_XOR, R_DX, R_DX);
        break;
    case 14:
        if (is_long_shr16(left)) {
            *pn = gen_long_to_int(n, mask);
            break;
        }
        left = gen_simple_operand(left, 0x8008);
        if (left->op == OP_REGVAR) {
            left = take_lo_half(left);
            goto set_kind;
        }
        release_operand(left);
        tmp = get_reg(mask, 0x8073, n->kind);
        gen_op_n_n(I_MOV, tmp, left);
        left = tmp;
        *pn = left;
        break;
    case 15:
        n->kind = TK_DOUBLE;
        n = gen_value(n, 0x8080);
        n->kind = TK_FLOAT;
        *pn = n;
        break;
    case 16:
        n->u.b.left = gen_value(left, 0x8080);
        n->u.b.left->kind = TK_DOUBLE;
        break;
    case 17:
        *pn = gen_value(left, 0x8080);
        (*pn)->kind = n->kind;
        break;
    case 18:
        n->u.b.left = make_node(OP_35, basic_type(TK_LONG, 0), left, 0);
        break;
    case 19:
        n->u.b.left = make_node(OP_35, basic_type(TK_ULONG, 0), left, 0);
        break;
    case 20:
        release_operand(get_reg(0x8080, 0x8080, TK_DOUBLE));
        release_operand(gen_value(left, 0x16));
        gen_op_r(I_PUSH, R_DX);
        gen_op_r(I_PUSH, R_AX);
        gen_fpu_stack_transfer(0x10, 8, 4);
        *pn = get_reg(0x8080, 0x8080, TK_DOUBLE);
        break;
    case 21:
        release_operand(get_reg(0x8080, 0x8080, TK_DOUBLE));
        release_operand(gen_value(left, 0x16));
        *pn = get_reg(0x8080, 0x8080, TK_DOUBLE);
        release_operand(get_reg(R_CX, R_CX, 3));
        gen_op_r_r(I_XOR, R_CX, R_CX);
        gen_op_r(I_PUSH, R_CX);
        gen_op_r(I_PUSH, R_CX);
        gen_op_r(I_PUSH, R_DX);
        gen_op_r(I_PUSH, R_AX);
        gen_fpu_stack_transfer(0x14, 0xd, 8);
        break;
    case 22:
        release_operand(gen_value(left, 0x8080));
        *pn = get_reg(0x16, 0x16, TK_LONG);
        backend.emit_call("ftol@");
        break;
    case 23:
        release_operand(gen_value(left, 0x8080));
        *pn = get_reg(mask, 0x16, TK_ULONG);
        backend.emit_call("ftol@");
        break;
    case 24:
    case 25:
    case 26:
        fatal(0);
    }
    return 1;
}
