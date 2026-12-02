/* predef.c - per-file setup of the predefined names (TCC.EXE code segment 1e2b).
 * Reconstructed from the binary; compiles with TCC 2.0 to the same code and data bytes. */

#include "tcc.h"

/* _BSS 3420:4F2E-4FB5, laid out by TCC in identifier-hash order */
Backend backend;                         /* 4F2E */
char *code_grp;                          /* 4F9A */
char *data_grp;                          /* 4F9E */
char *bss_class;                         /* 4FA2 */
unsigned bss_split;                      /* 4FA6 */
struct Type *typ_short;                  /* 4FA8 */
char *code_class;                        /* 4FAC */
char *data_class;                        /* 4FB0 */
unsigned ds_not_dgroup;                  /* 4FB4 */

int asm_seen = 0;                       /* 2266: set by the first asm statement */

ModelEntry model_table[6] = {
    { "__TINY__",    0, 0 },
    { "__SMALL__",   0, 0 },
    { "__MEDIUM__",  0, 1 },
    { "__COMPACT__", 1, 0 },
    { "__LARGE__",   1, 1 },
    { "__HUGE__",    1, 1 },
};

PseudoReg pseudo_regs[26] = {
    { "_AX",    TK_UINT,  0x00 },
    { "_DX",    TK_UINT,  0x06 },
    { "_BX",    TK_UINT,  0x02 },
    { "_CX",    TK_UINT,  0x04 },
    { "_SI",    TK_UINT,  0x0A },
    { "_DI",    TK_UINT,  0x0C },
    { 0,        TK_INT,   0x00 },
    { 0,        TK_INT,   0x00 },
    { 0,        TK_INT,   0x00 },
    { "_ES",    TK_UINT,  0x10 },
    { "_DS",    TK_UINT,  0x0E },
    { "_CS",    TK_UINT,  0x14 },
    { "_SS",    TK_UINT,  0x1A },
    { "_AL",    TK_UCHAR, 0x00 },
    { "_BL",    TK_UCHAR, 0x02 },
    { "_CL",    TK_UCHAR, 0x04 },
    { "_DL",    TK_UCHAR, 0x06 },
    { "_AH",    TK_UCHAR, 0x01 },
    { "_BH",    TK_UCHAR, 0x03 },
    { "_CH",    TK_UCHAR, 0x05 },
    { "_DH",    TK_UCHAR, 0x07 },
    { 0,        TK_INT,   0x00 },
    { 0,        TK_INT,   0x00 },
    { "_BP",    TK_UINT,  0x08 },
    { "_SP",    TK_UINT,  0x18 },
    { "_FLAGS", TK_UINT,  0x16 },
};

void init_predefined_symbols(char *src_name, char *obj_name)
{
    char *reg_name;
    char *stk_name;
    Intrinsic *ip;
    PseudoReg near *p;

    typ_short = basic_type(TK_SHORT, 0);
    code_seg_name = "_text";
    code_class = "code";
    code_grp = 0;
    data_seg_name = "_data";
    data_grp = "dgroup";
    data_class = "data";
    bss_group_name = "dgroup";
    bss_seg_name = "_bss";
    bss_class = "bss";
    bss_split = 1;
    switch (opt_model) {
    case 5:
        data_seg_name = xalloc(strlen(src_name) + 6);
        strcpy(data_seg_name, src_name);
        strcat(data_seg_name, "_data");
        bss_split = 0;
        bss_group_name = 0;
        bss_class = "";
        data_grp = 0;
    case 2:
    case 4:
        code_seg_name = xalloc(strlen(src_name) + 6);
        strcpy(code_seg_name, src_name);
        strcat(code_seg_name, "_text");
    }
    define_macro(model_table[opt_model].macro, "1 ", -1);
    is_far_data = model_table[opt_model].far_data;
    large_code = model_table[opt_model].far_code;
    ty_int_func = make_function_type(type_int, 0, 0);
    define_macro("__TURBOC__", "0x0200 ", -1);
    define_macro("__MSDOS__", "1 ", -1);
    define_macro(opt_pascal ? "__PASCAL__" : "__CDECL__", "1 ", -1);
    if (*opt_zC_code_seg != '*')
        code_seg_name = opt_zC_code_seg;
    if (*opt_zP_code_group != '*') {
        if (*opt_zP_code_group == 0)
            code_grp = 0;
        else
            code_grp = opt_zP_code_group;
    }
    if (*opt_zA_code_class != '*')
        code_class = opt_zA_code_class;
    if (*opt_zD_bss_seg != '*')
        bss_seg_name = opt_zD_bss_seg;
    if (*opt_zG_bss_group != '*') {
        if (*opt_zG_bss_group == 0)
            bss_group_name = 0;
        else
            bss_group_name = opt_zG_bss_group;
    }
    if (*opt_zB_bss_class != '*')
        bss_class = opt_zB_bss_class;
    if (*opt_zR_data_seg != '*')
        data_seg_name = opt_zR_data_seg;
    if (*opt_zS_data_group != '*') {
        if (*opt_zS_data_group == 0)
            data_grp = 0;
        else
            data_grp = opt_zS_data_group;
    }
    if (*opt_zT_data_class != '*')
        data_class = opt_zT_data_class;
    if (*bss_class)
        bss_split = 1;
    ds_not_dgroup = data_grp == 0 || bss_group_name == 0 || stricmp(data_grp, bss_group_name) != 0;
    if (opt_stack_check) {
        stk_name = &intern_name(is_far_data ? "_stklen" : "__brklvl", 0)->name;
        stklen_sym = check_redeclaration(stk_name, 2, basic_type(TK_UINT, 0), ds_not_dgroup ? 0x100 : 0);
    }
    out_file_name = xalloc(strlen(opt_output_dir) + strlen(src_name) + 6);
    strcpy(out_file_name, opt_output_dir);
    path_add_backslash(out_file_name);
    strcat(out_file_name, src_name);
    strupr(code_seg_name);
    strupr(code_class);
    strupr(code_grp);
    strupr(data_seg_name);
    strupr(data_class);
    strupr(data_grp);
    strupr(bss_seg_name);
    strupr(bss_class);
    strupr(bss_group_name);
    code_ptr = (char near *)work_buf;
    if (opt_asm_output)
        asm_begin_file(src_name);
    else
        obj_begin_file(obj_name);
    lbl_number = 1;
    if (!opt_keywords) {
        for (p = (PseudoReg near *)pseudo_regs; p < pseudo_regs + 26; p++) {
            reg_name = 0;
            if (p->name)
                reg_name = &intern_name(p->name, 0)->name;
            check_redeclaration(reg_name, 11, basic_type(p->kind, 0), 0);
        }
    }
    code_flush_all();
    for (ip = intrinsics; ip->name; ip++) {
        check_redeclaration(&intern_name(ip->name, 0)->name, 13, 0, 0);
        if (type_kind_flags[ip->ret_kind - 1] & 0x14)
            ip->ret_kind = is_far_data ? TK_PTR_FAR_B : TK_KIND7_SIZE2;
    }
}
