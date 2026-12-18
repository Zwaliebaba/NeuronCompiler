/* compiler.h — the one place compiler-specific spellings live (AGENTS.md R12, Design/13 §1, Q-35). */
#ifndef NC_COMPILER_H
#define NC_COMPILER_H

/* MSVC 19.52 has no C23 `nullptr` in C mode (Q-35). `ncc` and Clang have the keyword, so the shim is
 * MSVC's alone; `ncc` defines __NCC__ because it may also define _MSC_VER for the SDK headers. */
#if defined(_MSC_VER) && !defined(__clang__) && !defined(__NCC__)
#   define nullptr ((void*)0)
#endif

#endif
