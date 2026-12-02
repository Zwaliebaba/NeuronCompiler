# 07 — Driver, runtime and headers

## 1. Command line

`ncc` takes GCC-style options (Q-05):

| Option | Effect |
|--------|--------|
| `-c` | compile and assemble, do not link |
| `-S` | compile only, write `.s` |
| `-E` | preprocess only, write to standard output |
| `-o file` | output file |
| `-I dir`, `-D name[=value]`, `-U name` | preprocessor |
| `-std=c17`, `-std=c23` | language mode; C17 is the default until C23 is complete |
| `-O0`, `-O1` | `-O1` (default): jump optimizer, register variables, value tracking, peepholes. `-O0`: none of these |
| `-g` | line tables (06 §7) |
| `-W…`, `-Werror` | warnings |
| `-Zl` | no default-library directives |
| `-v` | print the assembler and linker commands it runs |

With no `-c`, `-S` or `-E`, `ncc` compiles every `.c` file, assembles each `.s`, and links the objects into an executable named after the first source file.

## 2. Assembling and linking

For each source file, `ncc` writes the `.s` next to the output (or to a temporary file whose name is derived from the output name, not from a counter or the clock) and runs the assembler (06 §1). It looks for `clang` and `llvm-mc` on `PATH`, or uses `NCC_AS`.

Linking runs `link.exe` (or `lld-link`, from `NCC_LD`) with the objects, `/subsystem:console`, and the libraries named by the objects' default-library directives. The C runtime is the UCRT with the dynamic CRT (`msvcrt.lib`, `vcruntime.lib`, `ucrt.lib`), which `link.exe` finds through the `LIB` variable that a Visual Studio developer command prompt sets (Q-02). Program startup is the CRT's `mainCRTStartup`, which calls `main`.

Turbo C ran TLINK the same way, through a generated response file. `ncc` uses a response file only when the command line would be too long.

## 3. Running on any host

The compiler itself is portable C and runs on Linux, macOS and Windows; its output does not depend on the host (02 §4). Assembling needs only the LLVM assembler, which runs anywhere. Linking needs the Windows SDK and MSVC libraries: on Windows they come from Visual Studio, and on other hosts linking with `lld-link` needs a copy of them. Running the result needs Windows on ARM64.

## 4. Headers

`ncc` ships its own C standard headers in `include/` (Q-04):

- **Freestanding headers**, which describe the compiler: `<stddef.h>`, `<stdarg.h>`, `<stdint.h>`, `<stdbool.h>`, `<limits.h>`, `<float.h>`, `<stdalign.h>`, `<stdnoreturn.h>`, `<iso646.h>`, and later `<stdbit.h>`.
- **Hosted headers**: `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<math.h>`, `<time.h>`, `<ctype.h>`, `<errno.h>`, `<locale.h>`, `<setjmp.h>`, `<signal.h>`, `<assert.h>`, `<wchar.h>`, `<wctype.h>`, `<inttypes.h>`, `<fenv.h>`, `<uchar.h>`. They declare the C17 library functions in plain C, with the names and types the UCRT exports.

The headers from the Windows SDK are not used, because they are written for MSVC: SAL annotations, `__declspec` in many forms, `__int64`, `_CRT_*` configuration macros, and functions defined inline in the headers. The last is the decisive one: in the UCRT, `printf` and the rest of the `printf`/`scanf` family are inline functions in `<stdio.h>` that call `__stdio_common_vfprintf` and friends. `ncc`'s headers declare them as ordinary functions, and `libncrt` provides them.

Declaring Win32 functions is left to the program (as `ncc`'s own OS layer does); `windows.h` is out of scope for v1.

## 5. `libncrt`

A small static library, written in C and compiled by `ncc` itself:

- the `printf` and `scanf` families as out-of-line functions over the UCRT's `__stdio_common_*` entry points, and the few other functions that the UCRT provides only inline;
- `__chkstk` only if the CRT libraries in use do not provide it (they do today);
- later, the helpers C23 features need (`<stdbit.h>`, `<stdckdint.h>` fallbacks).

It is named in every object's default-library directives (06 §8), so linking needs no extra arguments.

## 6. Transitional reconstructed compiler

`NCC/NCC.slnx` builds the reconstructed compiler as a native Windows console
program (Q-11). Its compiler code uses standard C headers rather than declaring
library functions itself. `os.c` contains the host-specific file enumeration,
file descriptors, process execution and signal handling. Host-side 16-bit
assembly and DOS heap management are replaced with C implementations.

The reconstructed code generator still targets 16-bit x86. Building this
solution is a host-port validation, not Windows ARM64 target acceptance.
