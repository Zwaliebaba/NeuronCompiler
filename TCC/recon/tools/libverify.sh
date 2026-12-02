#!/bin/sh
# Rebuild the reconstructed startup and run-time library of TCC.EXE (recon/lib) and compare it with TCC.EXE.
# usage: sh libverify.sh [module ...]     (default: every module in recon/libmodules.txt)
# Writes <build>/<module>.fix.json for tcc_fixcheck.py. DOSDIR defaults to recon/libdos.
R=$(cd "$(dirname "$0")/.." && pwd)
DOS=${DOSDIR:-"$R/libdos"}
SRC=${SRCDIR:-"$R/lib"}
TAB="$R/libmodules.txt"
CFLAGS=${CFLAGS:-"-ml -p -O -Z -G -d"}
AFLAGS=${AFLAGS:-"/mx"}
if [ $# -eq 0 ]; then set -- $(grep -v '^#' "$TAB" | awk 'NF{print $1}'); fi
cm=""; nm=""; am=""
for m in "$@"; do
  case $(awk -v m="$m" '$1==m{print $2}' "$TAB") in
    c) cm="$cm $m";; cnz) nm="$nm $m";; asm) am="$am $m";; *) echo "$m: not in $TAB"; exit 1;;
  esac
done
[ -n "$cm" ] && SRCDIR="$SRC" DOSDIR="$DOS" sh "$R/tools/tccbuild.sh" "$CFLAGS" $cm | grep -E "^(Error|Warning|\*\*\*)" | grep -v " messages: "
[ -n "$nm" ] && SRCDIR="$SRC" DOSDIR="$DOS" sh "$R/tools/tccbuild.sh" "$(echo "$CFLAGS" | sed 's/ -Z//')" $nm | grep -E "^(Error|Warning|\*\*\*)" | grep -v " messages: "
[ -n "$am" ] && SRCDIR="$SRC" DOSDIR="$DOS" sh "$R/tools/asmbuild.sh" "$AFLAGS" $am | grep -E "^\*\*(Error|Warning)"
fail=0
for m in "$@"; do
  set -- $(awk -v m="$m" '$1==m{print $3, $4}' "$TAB"); start=$1; data=$2
  [ "$start" = "-" ] && start=1000:0000; M=$(echo "$m" | tr 'a-z' 'A-Z'); extra=""; [ "$data" != "-" ] && extra="--data=$data"
  python "$R/tools/objcmp.py" "$DOS/$M.OBJ" "$start" $extra --fixups="$DOS/$m.fix.json" --quiet || fail=1
done
exit $fail
