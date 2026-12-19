@echo off
rem build.cmd -- the build registry and entry point (AGENTS.md sections 2, 3 and 6).
rem
rem   build.cmd [build ^| test ^| test-link ^| check-tree ^| check-format ^| tidy ^| clean]
rem
rem   CC     the C compiler: cl (the default, Stage 1) or the path of clang.exe (Q-34)
rem   BUILD  the output directory, one per compiler and configuration (default: build)
rem   OPT    extra compiler flags, such as -fsanitize=undefined -fsanitize-trap=undefined
rem   HOST   the machine ncc itself runs on: arm64 (the default) or x64, with cl only, for the
rem          AddressSanitizer build (Q-31). Its output is ARM64 either way. ncc-uwcheck is ARM64-only
rem          and is not built for x64.
rem
rem Run from an ARM64 Native Tools Command Prompt for Visual Studio 2026. Every source directory is
rem listed below and globbed for *.c: a new directory must be added here (AGENTS.md section 2).
setlocal EnableExtensions EnableDelayedExpansion
cd /d "%~dp0"

set "NCC_DIRS=src\core src\front src\ir src\target\arm64 src\obj\coff src\driver"
set "TEST_DIRS=tests\unit"
set "TOOL_DIRS=src\tools"
set "LLVM_PIN=18.1.3"

if not defined CC set "CC=cl"
if not defined HOST set "HOST=arm64"
if /i not "%HOST%"=="arm64" if /i not "%HOST%"=="x64" (
  echo build.cmd: HOST must be arm64 or x64, not "%HOST%" 1>&2
  exit /b 2
)
if not defined BUILD set "BUILD=build"
set "TARGET=%~1"
if not defined TARGET set "TARGET=build"

set "IS_CLANG=0"
echo "%CC%" | findstr /i "clang" >nul && set "IS_CLANG=1"
if "%IS_CLANG%"=="1" if /i not "%HOST%"=="arm64" (
  echo build.cmd: the Clang build runs on ARM64 only 1>&2
  exit /b 2
)
if "%IS_CLANG%"=="1" (
  set "CFLAGS=--target=aarch64-pc-windows-msvc -std=c2x -Wall -Wextra -Werror -Wshadow -Wno-unused-parameter -fms-runtime-lib=static -D_CRT_SECURE_NO_WARNINGS -O1 %OPT%"
) else (
  set "CFLAGS=/nologo /TC /std:clatest /W4 /WX /D_CRT_SECURE_NO_WARNINGS /O2 %OPT%"
)

if /i "%TARGET%"=="build" goto :target_build
if /i "%TARGET%"=="test" goto :target_test
if /i "%TARGET%"=="test-link" goto :target_test_link
if /i "%TARGET%"=="check-tree" goto :target_check_tree
if /i "%TARGET%"=="check-format" goto :target_check_format
if /i "%TARGET%"=="tidy" goto :target_tidy
if /i "%TARGET%"=="clean" goto :target_clean
echo build.cmd: unknown target "%TARGET%" 1>&2
exit /b 2

:target_build
call :build_all || exit /b 1
echo build.cmd: built %BUILD%\ncc.exe, %BUILD%\ncc-test.exe and the tools with %CC%
exit /b 0

:target_test
call :build_all || exit /b 1
"%BUILD%\ncc-test.exe" || (
  echo build.cmd: %BUILD%\ncc-test.exe exited with !errorlevel! 1>&2
  exit /b 1
)
exit /b 0

rem The LLVM cross-checks: llvm-readobj for the machine type, llvm-objdump against the listing,
rem and lld-link for an independent link. Windows acceptance with LINK.EXE is tests\windows\accept.cmd.
:target_test_link
call :build_all || exit /b 1
set "OUT=%BUILD%\link"
if exist "%OUT%" rmdir /s /q "%OUT%"
mkdir "%OUT%" || exit /b 1
for %%t in (llvm-readobj llvm-objdump lld-link) do (
  where %%t >nul 2>&1 || (
    echo build.cmd: %%t not found: link test SKIPPED
    exit /b 0
  )
)
for %%d in (tests\accept\*_driver.c) do (
  set "DRIVER=%%~nd"
  set "SUBJECT=!DRIVER:~0,-7!"
  "%BUILD%\ncc.exe" /c /std:c2y /O2 /FA /Fo"%OUT%\!SUBJECT!.obj" /Fa"%OUT%\!SUBJECT!.asm" "tests\accept\!SUBJECT!.c" || exit /b 1
  llvm-readobj --file-headers "%OUT%\!SUBJECT!.obj" > "%OUT%\!SUBJECT!.hdr" || exit /b 1
  findstr /c:"Machine: IMAGE_FILE_MACHINE_ARM64 (0xAA64)" "%OUT%\!SUBJECT!.hdr" >nul || (
    echo build.cmd: !SUBJECT!.obj is not an ARM64 object 1>&2
    exit /b 1
  )
  llvm-objdump -d "%OUT%\!SUBJECT!.obj" > "%OUT%\!SUBJECT!.dis" || exit /b 1
  "%BUILD%\ncc-listing-diff.exe" "%OUT%\!SUBJECT!.asm" "%OUT%\!SUBJECT!.dis" || exit /b 1
  "%BUILD%\ncc-uwcheck.exe" "%OUT%\!SUBJECT!.obj" || exit /b 1
  rem The calls input has frames of both unwind forms: prove on it that the check can fail (Q-40).
  if /i "!SUBJECT!"=="calls" (
    "%BUILD%\ncc-uwcheck.exe" --self-test "%OUT%\!SUBJECT!.obj" || exit /b 1
  )
  cl /nologo /TC /MT /c /Fo"%OUT%\!DRIVER!.obj" "%%d" || exit /b 1
  lld-link /nologo /machine:arm64 /subsystem:console /out:"%OUT%\!SUBJECT!.exe" "%OUT%\!DRIVER!.obj" "%OUT%\!SUBJECT!.obj" || exit /b 1
  "%OUT%\!SUBJECT!.exe" || (
    echo build.cmd: !SUBJECT!.exe linked by lld-link FAILED 1>&2
    exit /b 1
  )
)
echo build.cmd: link test passed: machine type, listing against llvm-objdump, unwind against RtlVirtualUnwind, lld-link and runs
exit /b 0

:target_check_tree
call :build_tools || exit /b 1
git ls-files > "%BUILD%\files.txt" || exit /b 1
"%BUILD%\ncc-check-tree.exe" "%BUILD%\files.txt" || exit /b 1
rem Self-test: a scratch tree with one defect per rule must fail with every rule's code.
set "CHECKER=%CD%\%BUILD%\ncc-check-tree.exe"
set "MUTANT=%CD%\%BUILD%\tree-mutant"
if exist "%MUTANT%" rmdir /s /q "%MUTANT%"
mkdir "%MUTANT%\src\New-Dir" "%MUTANT%\tests\unit" || exit /b 1
copy /y build.cmd "%MUTANT%\build.cmd" >nul || exit /b 1
copy /y tests\unit\test.h "%MUTANT%\tests\unit\test.h" >nul || exit /b 1
copy /y tests\unit\test_main.c "%MUTANT%\tests\unit\test_main.c" >nul || exit /b 1
copy /y tests\tree\mutant_source.txt "%MUTANT%\src\New-Dir\Bad-Name.c" >nul || exit /b 1
copy /y tests\tree\mutant_suite.txt "%MUTANT%\tests\unit\test_mutant.c" >nul || exit /b 1
(echo src/New-Dir/Bad-Name.c& echo tests/unit/test_mutant.c) > "%MUTANT%\files.txt"
pushd "%MUTANT%"
"%CHECKER%" files.txt > report.txt
set "MUTANT_STATUS=!errorlevel!"
popd
type "%MUTANT%\report.txt"
if not "!MUTANT_STATUS!"=="1" (
  echo build.cmd: the tree checker's self-test exited with !MUTANT_STATUS!, expected 1 1>&2
  exit /b 1
)
for %%c in (CT001 CT002 CT003 CT004 CT005 CT006 CT007) do (
  findstr /c:"%%c" "%MUTANT%\report.txt" >nul || (
    echo build.cmd: the tree checker's self-test found no %%c finding 1>&2
    exit /b 1
  )
)
echo build.cmd: tree check passed, and its self-test caught every rule
exit /b 0

:target_check_format
call :require_llvm clang-format || exit /b 1
if not exist "%BUILD%" mkdir "%BUILD%" || exit /b 1
git ls-files -- "*.c" "*.h" > "%BUILD%\format.txt" || exit /b 1
clang-format --dry-run --Werror --files="%BUILD%\format.txt" || exit /b 1
echo build.cmd: format check passed
exit /b 0

rem clang-tidy parses for Windows ARM64 against the SDK and UCRT headers that the Native Tools prompt
rem puts in INCLUDE (Q-33). The compiler and its tests are linted; the NC-Boot probes (some are expected
rem not to compile, Q-35) and the acceptance inputs (user code, not compiler code) are not.
:target_tidy
call :require_llvm clang-tidy || exit /b 1
set "TIDY_FAILED=0"
for /f "usebackq delims=" %%f in (`git ls-files -- "src/*.c" "tests/unit/*.c"`) do (
  clang-tidy --quiet "%%f" -- --target=aarch64-pc-windows-msvc -std=c2x -D_CRT_SECURE_NO_WARNINGS || set "TIDY_FAILED=1"
)
if "%TIDY_FAILED%"=="1" (
  echo build.cmd: clang-tidy reported findings 1>&2
  exit /b 1
)
echo build.cmd: clang-tidy passed
exit /b 0

:target_clean
if exist "%BUILD%" rmdir /s /q "%BUILD%"
exit /b 0

rem ---- Subroutines ----

:build_all
if not exist "%BUILD%\obj" mkdir "%BUILD%\obj" || exit /b 1
type nul > "%BUILD%\ncc.rsp"
type nul > "%BUILD%\ncc-test.rsp"
for %%d in (%NCC_DIRS%) do (
  call :compile_dir %%d ncc || exit /b 1
)
for %%d in (%TEST_DIRS%) do (
  call :compile_dir %%d test || exit /b 1
)
call :link "%BUILD%\ncc.exe" "%BUILD%\ncc.rsp" || exit /b 1
call :link "%BUILD%\ncc-test.exe" "%BUILD%\ncc-test.rsp" || exit /b 1
call :build_tools || exit /b 1
exit /b 0

rem Each tool is one source file and one executable: src\tools\check_tree.c is ncc-check-tree.exe.
:build_tools
if not exist "%BUILD%\obj" mkdir "%BUILD%\obj" || exit /b 1
for %%d in (%TOOL_DIRS%) do (
  for %%f in (%%d\*.c) do (
    set "TOOL=%%~nf"
    set "TOOL=ncc-!TOOL:_=-!"
    set "SKIP=0"
    if /i "%HOST%"=="x64" if /i "%%~nf"=="uwcheck" set "SKIP=1"
    if "!SKIP!"=="1" (
      echo build.cmd: !TOOL! emulates ARM64 under RtlVirtualUnwind and is not built for HOST=x64
    ) else (
      call :compile_one "%%f" "%BUILD%\obj\tool_%%~nf.obj" || exit /b 1
      call :link_objects "%BUILD%\!TOOL!.exe" "%BUILD%\obj\tool_%%~nf.obj" || exit /b 1
    )
  )
)
exit /b 0

rem :compile_dir <directory> <ncc|test>: compiles every *.c and lists the objects in the response files.
rem The compiler's objects go into both executables except main.c, which only ncc.exe has.
:compile_dir
set "PREFIX=%~1"
set "PREFIX=!PREFIX:\=_!"
for %%f in (%~1\*.c) do (
  set "OBJ=%BUILD%\obj\!PREFIX!_%%~nf.obj"
  call :compile_one "%%f" "!OBJ!" || exit /b 1
  if /i "%~2"=="ncc" (
    echo "!OBJ!">> "%BUILD%\ncc.rsp"
    if /i not "%%~nxf"=="main.c" echo "!OBJ!">> "%BUILD%\ncc-test.rsp"
  ) else (
    echo "!OBJ!">> "%BUILD%\ncc-test.rsp"
  )
)
exit /b 0

:compile_one
if "%IS_CLANG%"=="1" (
  "%CC%" %CFLAGS% -c "%~1" -o "%~2" || exit /b 1
) else (
  "%CC%" %CFLAGS% /c "%~1" /Fo"%~2" || exit /b 1
)
exit /b 0

:link
link /nologo /machine:%HOST% /subsystem:console /out:"%~1" @"%~2" || exit /b 1
exit /b 0

:link_objects
link /nologo /machine:%HOST% /subsystem:console /out:"%~1" "%~2" || exit /b 1
exit /b 0

:require_llvm
where %1 >nul 2>&1 || (
  echo build.cmd: %1 not found 1>&2
  exit /b 1
)
%1 --version | findstr /c:"version %LLVM_PIN%" >nul || (
  echo build.cmd: %1 must be LLVM %LLVM_PIN% 1>&2
  exit /b 1
)
exit /b 0
