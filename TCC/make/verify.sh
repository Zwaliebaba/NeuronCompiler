#!/bin/sh
# Rebuild reconstructed MAKE.EXE modules with the original TCC.EXE and compare them with MAKE.EXE.
# usage: sh make/verify.sh [module ...]     (default: every module with a source file in make/src)
M=$(cd "$(dirname "$0")" && pwd)
export MODULES="$M/modules.txt" EXE="$M/../MAKE.EXE" DGROUP=15b4
export SRCDIR=${SRCDIR:-"$M/src"} DOSDIR=${DOSDIR:-"$M/dos"}
export FLAGS=${FLAGS:-"-mc -p -O -Z -d -a"}
exec sh "$M/../recon/tools/verify.sh" "$@"
