# 12 — Driver

`ncc.exe` takes `cl.exe`-style options. Options start with `/` or `-`, are case-sensitive and may appear in any order. Source files are the arguments that are not options.

| Option | Meaning |
|---|---|
| `/c` | Compile only. Required in the first slice: `ncc` does not yet run the linker (NC1003 without it). |
| `/std:c23`, `/std:c2y` | Language mode. `/std:c2y` is the N3998 draft (D-02). The default is `c23`. |
| `/Od`, `/O2` | Optimization level. Both are accepted; the first slice has no optimizer, so they generate the same code. |
| `/MT`, `/MTd`, `/MD`, `/MDd` | CRT selection, recorded as `.drectve` default-library directives ([08](08-coff-object-writer.md)). Default `/MT`, as `cl.exe`. |
| `/Fo<file>` | Object file name. Default: the source name with `.obj`. |
| `/FA`, `/Fa<file>` | Also write the listing. Default name: the source name with `.asm`. |
| `-S` | Write only the listing, to the source name with `.s` (or `/Fa<file>`), and no object. |
| `/nologo` | Accepted. `ncc` prints no banner unless asked. |
| `/W0`–`/W4`, `/WX` | Accepted; the first slice has no warnings. |
| `/Z7` | Debug information: NC1005 until CodeView is implemented. |
| `/?`, `--version` | Print the version, the target and the pinned draft (N3998). |

An unknown option is NC1002. One source file per invocation in the first slice.

## Diagnostics

Every diagnostic has a stable id from `core/diag.def` and is printed as `file(line,col): error NCnnnn: text`, or `ncc: error NCnnnn: text` without a location. Ids 1000–1999 are driver and file errors, 2000–2999 are source errors, and 4000–4999 are warnings. The exit status is 0 on success and 2 on any error, and no output file is left behind on error: the object is written to `<name>.ncc-tmp` and renamed into place, and an existing object of that name is deleted first.
