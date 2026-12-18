# 13 — Self-hosting bootstrap

## §1 NC-Boot

The compiler's own sources are written in NC-Boot: the subset of C23 that Visual Studio 2026's MSVC C compiler (`/std:clatest`), Clang 18.1.3 (Q-34) and `ncc` itself accept. The baseline is portable C17. The C23 additions that NC-Boot allows are the ones `tests/nc_boot/` proves on every CI run, by compiling one probe per feature with each compiler and warnings as errors (`tests/windows/nc_boot.cmd`). A feature becomes part of NC-Boot only when its probe passes on every compiler; a probe marked *informational* records a feature that is not part of NC-Boot.

The probe results and the resulting subset are recorded in Q-35. Compiler extensions are confined to the shims in `core/compiler.h`. `AGENTS.md` R12 lists what is excluded regardless of support: `_BitInt`, `auto` inference, VLAs, `alloca`, `#embed`, `_Complex`, `_Float16`, `[[unsequenced]]`, `[[reproducible]]`, `constexpr` objects and `long`.

## §2 Stages

| Stage | Built by | Built with |
|---|---|---|
| 1 | Visual Studio 2026 MSVC | `cl.exe /TC /std:clatest` and the warning policy in `build.cmd`, linked with `LINK.EXE` |
| 2 | Stage 1 `ncc.exe` | `ncc` with the same sources and headers, linked with `LINK.EXE` |
| 3 | Stage 2 `ncc.exe` | as Stage 2; then compiles the regression suite |

Each stage builds into a clean output directory. Acceptance is behavioral: the same regression suite runs with all three compilers, and object bytes may differ between stages. Self-hosting is established at `/Od` first, then at `/O2`, each with and without `/Z7`. Stages 2 and 3 are not yet possible: `ncc` does not yet compile its own sources ([15](15-roadmap.md)).

Clang 18.1.3 is an independent check, not a stage (Q-34).

## §5 The OS layer

The OS layer is `src/core/os.c`, Windows only (Q-32). It is the one place allowed to declare Win32 functions, and it declares them by hand rather than including `windows.h`. Today it needs none: file input and output use the C library, and an object is written to a temporary file and renamed into place so that a failed compilation leaves no partial object.
