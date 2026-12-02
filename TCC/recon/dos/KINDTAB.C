/* kindtab.c - per-TypeKind tables (TCC 2.0), reconstructed.
 * A data-only module: no code, _DATA 3420:0232-02FB, linked between frame and asmstmt.
 * The tables are indexed by TypeKind (TK_*). */
#include "tcc.h"

/* 0232: size class for the usual arithmetic conversions: 1 char, 3 short/int, 8 long/far pointer */
char kind_size_class[12] = { 0, 1, 1, 3, 3, 3, 3, 3, 8, 8, 3, 8 };

/* 023E: the TypeKind the code generator sees (int -> short, enum and bit fields -> short) */
int machine_kind[21] = {
    TK_NONE, TK_CHAR, TK_UCHAR, TK_SHORT, TK_USHORT, TK_SHORT, TK_USHORT, TK_KIND7_SIZE2,
    TK_LONG, TK_ULONG, TK_PTR_NEAR_A, TK_PTR_FAR_B, TK_FLOAT, TK_DOUBLE, TK_LDOUBLE, TK_SHORT,
    TK_ARRAY, TK_KIND_11, TK_STRUCT, TK_SHORT, TK_SHORT
};

/* 0268: the TypeKind after the default argument promotions, 0 = unchanged */
int promoted_kind[21] = {
    0, TK_INT, TK_INT, TK_INT, TK_UINT, 0, 0, 0,
    0, 0, 0, 0, TK_DOUBLE, 0, 0, TK_INT,
    0, 0, 0, TK_INT, 0
};

/* 0292: 1 for float */
char kind_is_float[22] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 };

/* 02A8: size in bytes */
int type_size[21] = { 0, 1, 1, 2, 2, 2, 2, 2, 4, 4, 2, 4, 4, 8, 10, 0, 0, 0, 0, 2, 0 };

/* 02D2: alignment in bytes */
int type_align[21] = { 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 2, 2, 1 };
