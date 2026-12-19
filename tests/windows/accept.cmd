@echo off
rem accept.cmd -- Windows ARM64 acceptance with cl.exe, LINK.EXE and native runs (compiler_prompt.md,
rem AGENTS.md section 3). Run from an ARM64 Native Tools Command Prompt after build.cmd; BUILD selects
rem the ncc under test (default: build).
rem
rem 1. The first test of compiler_prompt.md, verbatim, in a clean directory holding mix.c and driver.c.
rem 2. Every tests\accept\X.c with its tests\accept\X_driver.c: X compiled by ncc at /Od and /O2, the
rem    driver by cl.exe, linked by LINK.EXE and run; the driver checks X against reference copies.
rem    Before linking, ncc-uwcheck runs every function of X against RtlVirtualUnwind (Design/09 section 5).
setlocal EnableExtensions EnableDelayedExpansion
cd /d "%~dp0..\.."
if not defined BUILD set "BUILD=build"
set "NCC_DIR=%CD%\%BUILD%"
if not exist "%NCC_DIR%\ncc.exe" (
  echo accept.cmd: %NCC_DIR%\ncc.exe not found: run build.cmd first 1>&2
  exit /b 1
)
set "PATH=%NCC_DIR%;%PATH%"
rem UWCHECK: the unwind checker, which is ARM64-only; an x64-hosted ncc (Q-31) borrows the ARM64 build's.
if not defined UWCHECK set "UWCHECK=%NCC_DIR%\ncc-uwcheck.exe"
if not exist "%UWCHECK%" (
  echo accept.cmd: %UWCHECK% not found 1>&2
  exit /b 1
)
set "OUT=%CD%\%BUILD%\accept"
if exist "%OUT%" rmdir /s /q "%OUT%"
mkdir "%OUT%\first" || exit /b 1
ncc.exe --version || exit /b 1

copy /y tests\accept\mix.c "%OUT%\first\mix.c" >nul || exit /b 1
copy /y tests\accept\mix_driver.c "%OUT%\first\driver.c" >nul || exit /b 1
pushd "%OUT%\first"
call :first
set "FIRST=%ERRORLEVEL%"
popd
if not "%FIRST%"=="0" (
  echo accept.cmd: the first test FAILED 1>&2
  exit /b 1
)
echo accept.cmd: the first test passed

for %%d in (tests\accept\*_driver.c) do (
  set "DRIVER=%%~nd"
  set "SUBJECT=!DRIVER:~0,-7!"
  cl.exe /nologo /TC /MT /c /Fo"%OUT%\!DRIVER!.obj" "%%d" || exit /b 1
  for %%o in (Od O2) do (
    set "NAME=!SUBJECT!_%%o"
    ncc.exe /c /std:c2y /%%o /MT /FA /Fa"%OUT%\!NAME!.asm" /Fo"%OUT%\!NAME!.obj" "tests\accept\!SUBJECT!.c" || exit /b 1
    dumpbin /nologo /headers "%OUT%\!NAME!.obj" > "%OUT%\!NAME!.headers" || exit /b 1
    findstr /c:"AA64 machine (ARM64)" "%OUT%\!NAME!.headers" >nul || (
      echo accept.cmd: !NAME!.obj is not an ARM64 object 1>&2
      exit /b 1
    )
    "%UWCHECK%" "%OUT%\!NAME!.obj" || (
      echo accept.cmd: !NAME!.obj FAILED the unwind check 1>&2
      exit /b 1
    )
    link.exe /nologo /machine:arm64 /subsystem:console /out:"%OUT%\!NAME!.exe" "%OUT%\!DRIVER!.obj" "%OUT%\!NAME!.obj" || exit /b 1
    "%OUT%\!NAME!.exe" || (
      echo accept.cmd: !NAME!.exe FAILED 1>&2
      exit /b 1
    )
    echo accept.cmd: !NAME! passed
  )
)
echo accept.cmd: all acceptance tests passed
exit /b 0

rem The commands of compiler_prompt.md, unchanged.
:first
ncc.exe /c /std:c2y /Od /MT /Fomix.obj mix.c || exit /b 1
cl.exe /nologo /TC /MT /c /Fodriver.obj driver.c || exit /b 1
link.exe /nologo /machine:arm64 /subsystem:console /out:mix.exe driver.obj mix.obj || exit /b 1
mix.exe || exit /b 1
exit /b 0
