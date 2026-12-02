#!/bin/sh
# Rebuild reconstructed modules with the original TCC.EXE and compare them with TCC.EXE.
# usage: sh verify.sh [module ...]        (default: every module that has a source file in SRCDIR)
# Writes <build>/<module>.fix.json for the Ghidra-side relocation check (tcc_fixcheck.py).
# Takes DOSDIR, SRCDIR and HDRDIR like tccbuild.sh. For another program than TCC.EXE also set
#   MODULES (module table), FLAGS (tcc flags), EXE (the original .EXE) and DGROUP (its DGROUP segment in Ghidra).
R=$(cd "$(dirname "$0")/.." && pwd)
DOS=${DOSDIR:-"$R/dos"}
SRC=${SRCDIR:-"$R/src"}
FLAGS=${FLAGS:-"-ml -p -O -Z -G -d"}
MODULES=${MODULES:-"$R/modules.txt"}
EXE=${EXE:-"$R/../TCC.EXE"}
DGROUP=${DGROUP:-3420}
if [ $# -eq 0 ]; then set -- $(ls "$SRC" | sed -n 's/\.c$//p'); fi
sh "$R/tools/tccbuild.sh" "$FLAGS" "$@" | grep -E "^(Error|Warning|\*\*\*)" | grep -v " messages: "
fail=0
for m in "$@"; do
  line=$(awk -v m="$m" '$1==m' "$MODULES")
  [ -z "$line" ] && { echo "$m: not in $MODULES"; fail=1; continue; }
  start=$(echo "$line" | awk '{print $2}'); data=$(echo "$line" | awk '{print $5}')
  [ "$start" = "-" ] && start=1000:0000           # data-only module: no code to compare
  M=$(echo "$m" | tr 'a-z' 'A-Z')
  extra=""; [ "$data" != "-" ] && extra="--data=$data"
  python "$R/tools/objcmp.py" "$DOS/$M.OBJ" "$start" $extra --exe="$EXE" --dgroup=$DGROUP --fixups="$DOS/$m.fix.json" --quiet || fail=1
done
exit $fail
