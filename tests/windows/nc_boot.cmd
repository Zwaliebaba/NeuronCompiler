@echo off
rem nc_boot.cmd -- compile each NC-Boot feature probe in tests\nc_boot (AGENTS.md R12).
rem
rem   tests\windows\nc_boot.cmd msvc     with cl.exe from an ARM64 Native Tools prompt
rem   tests\windows\nc_boot.cmd clang    with %CC% (default clang.exe), Clang 18.1.3 (Q-34)
rem
rem Every probe is compiled with warnings as errors. A probe whose first line says
rem "informational" is reported but does not fail the run.
setlocal enabledelayedexpansion
set "KIND=%~1"
if "%KIND%"=="" set "KIND=msvc"
set "OUT=%TEMP%\nc_boot"
if not exist "%OUT%" mkdir "%OUT%"

if /i "%KIND%"=="msvc" (
  echo __STDC_VERSION__ _MSC_FULL_VER> "%OUT%\version.c"
  cl.exe /nologo /TC /std:clatest /EP "%OUT%\version.c" 2>nul
) else (
  if not defined CC set "CC=clang.exe"
  "!CC!" --version
)

set /a FAILED=0
for %%f in ("%~dp0..\nc_boot\*.c") do (
  set "INFO="
  findstr /m /c:"(informational)" "%%f" >nul && set "INFO=1"
  if /i "%KIND%"=="msvc" (
    cl.exe /nologo /TC /std:clatest /W4 /WX /c /Fo"%OUT%\%%~nf.obj" "%%f" > "%OUT%\%%~nf.log" 2>&1
  ) else (
    "!CC!" --target=aarch64-pc-windows-msvc -std=c2x -Wall -Wextra -Werror -Wshadow -Wno-unused-parameter -c -o "%OUT%\%%~nf.obj" "%%f" > "%OUT%\%%~nf.log" 2>&1
  )
  if errorlevel 1 (
    if defined INFO (
      echo INFO-FAIL %%~nf
    ) else (
      echo FAIL %%~nf
      set /a FAILED+=1
    )
    type "%OUT%\%%~nf.log"
  ) else (
    echo PASS %%~nf
  )
)
echo %FAILED% NC-Boot probe^(s^) failed with %KIND%.
if %FAILED% neq 0 exit /b 1
exit /b 0
