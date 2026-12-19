/* ast.h — the abstract syntax tree (Design/03 §3). Nodes live in the translation-unit arena and are
 * immutable after semantic analysis, which is why they may be pointers (R16). */
#ifndef NC_AST_H
#define NC_AST_H

#include "../core/core.h"
#include "type.h"

typedef enum AstExprKind
{
  AstExprKindConst,
  AstExprKindName,
  AstExprKindUnary,
  AstExprKindBinary,
  AstExprKindAssign,
  AstExprKindIncDec,
  AstExprKindCond,
  AstExprKindCast,
  AstExprKindComma,
  AstExprKindCall
} AstExprKind;

typedef enum AstOp
{
  AstOpNone,
  AstOpAdd,
  AstOpSub,
  AstOpMul,
  AstOpDiv,
  AstOpMod,
  AstOpShl,
  AstOpShr,
  AstOpLt,
  AstOpGt,
  AstOpLe,
  AstOpGe,
  AstOpEq,
  AstOpNe,
  AstOpBitAnd,
  AstOpBitXor,
  AstOpBitOr,
  AstOpLogAnd,
  AstOpLogOr,
  AstOpPlus,
  AstOpNeg,
  AstOpBitNot,
  AstOpLogNot,
  AstOpPreInc,
  AstOpPreDec,
  AstOpPostInc,
  AstOpPostDec
} AstOp;

typedef struct AstDecl AstDecl;
typedef struct AstExpr AstExpr;
typedef struct AstStmt AstStmt;

struct AstExpr
{
  u8 kind; /* AstExprKind */
  u8 op;   /* AstOp; for Assign, the operator of a compound assignment or AstOpNone */
  u8 hasSideEffects;
  u8 isConstOperand;  /* Name: the declaration is const-qualified */
  u32 offset;         /* byte offset of the operator or first token, for diagnostics */
  const Type* type;   /* set by sema */
  const Type* opType; /* set by sema: the type an operation is performed in (common or promoted type) */
  AstExpr* lhs;       /* the operand of a unary expression */
  AstExpr* rhs;
  AstExpr* third;     /* Cond: the false arm */
  u64 value;          /* Const */
  const char* name;   /* Name */
  AstDecl* decl;      /* Name, Call: the declaration, set by sema */
  const Type* toType; /* Cast */
  AstExpr** args;     /* Call */
  u32 argCount;       /* Call */
};

typedef enum AstStmtKind
{
  AstStmtKindCompound,
  AstStmtKindExpr,
  AstStmtKindReturn,
  AstStmtKindDecl,
  AstStmtKindEmpty,
  AstStmtKindIf,
  AstStmtKindWhile,
  AstStmtKindDo,
  AstStmtKindFor,
  AstStmtKindBreak,
  AstStmtKindContinue,
  AstStmtKindSwitch,
  AstStmtKindCase,
  AstStmtKindDefault,
  AstStmtKindGoto,
  AstStmtKindLabel
} AstStmtKind;

struct AstStmt
{
  u8 kind; /* AstStmtKind */
  u32 offset;
  AstStmt* next;
  AstStmt* body;      /* Compound: the first statement; If: the then-branch; loops, Switch, Case, Default, Label: the body */
  AstStmt* elseStmt;  /* If: the else-branch, or nullptr */
  AstStmt* init;      /* For: the first clause, a declaration or an expression statement, or nullptr */
  AstExpr* expr;      /* Expr, Return (or nullptr), the condition of If, While, Do and For (or nullptr), Switch, Case */
  AstExpr* step;      /* For: the third clause, or nullptr */
  AstDecl* decl;      /* Decl: the first declarator */
  const char* label;  /* Goto, Label: the label's name */
  AstStmt* target;    /* set by sema: Goto: its Label; Break, Continue: the loop or Switch; Case, Default: the Switch */
  AstStmt* firstCase; /* Switch, set by sema: its first Case or Default, in source order */
  AstStmt* nextCase;  /* Case, Default, set by sema: the next one of the same Switch */
  u32 caseCount;      /* Switch, set by sema */
  u32 index;          /* set by sema: Label: its number in the function; Case, Default: its position among the cases */
  u64 caseValue;      /* Case, set by sema: the label's value converted to the promoted controlling type */
  bool hasDefault;    /* Switch, set by sema */
  bool hasBreak;      /* loops and Switch, set by sema: some break leaves this statement */
};

typedef enum AstDeclKind
{
  AstDeclKindFunc,
  AstDeclKindParam,
  AstDeclKindVar
} AstDeclKind;

struct AstDecl
{
  u8 kind; /* AstDeclKind */
  u8 isStatic;
  u8 isConst;
  u8 isDefinition;
  u8 isUsed; /* Func: called somewhere in the unit, set by sema */
  u32 offset;
  const char* name; /* nullptr for an unnamed parameter */
  const Type* type;
  AstDecl* next;     /* the next parameter, declarator or external declaration */
  AstDecl* params;   /* Func: the parameter declarations */
  AstStmt* body;     /* Func definition */
  AstExpr* init;     /* Var */
  u32 slot;          /* Param: its index; Var: paramCount + its index among the function's locals */
  u32 slotCount;     /* Func definition: parameters plus locals, set by sema */
  u32 labelCount;    /* Func definition: its labels, set by sema */
  AstDecl* previous; /* Func: the earlier declaration of the same function, set by sema */
};

typedef struct AstUnit
{
  AstDecl* decls;
} AstUnit;

#endif
