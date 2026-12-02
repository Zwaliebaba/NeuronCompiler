#!/bin/sh
# Assemble reconstructed .asm modules with the original TASM.EXE under DOSBox.
# usage: sh asmbuild.sh "<tasm options>" module [module ...]      e.g.  sh asmbuild.sh "/mx" ldiv
# Each <module>.asm (and any *.inc next to it) is copied (CRLF, upper case) into the build directory and
# assembled with "tasm <options> MODULE.ASM"; TASM's messages are printed. Objects land in <build>/<MODULE>.OBJ.
# Environment: DOSDIR (build dir, default recon/dos), SRCDIR (where <module>.asm is, default recon/lib).
R=$(cd "$(dirname "$0")/.." && pwd)
DOS=${DOSDIR:-"$R/dos"}
SRC=${SRCDIR:-"$R/lib"}
DOSBOX=${DOSBOX:-"/c/Program Files (x86)/DOSBox-0.74-3/DOSBox.exe"}
FLAGS=$1; shift
mkdir -p "$DOS"
cp "$R/../TASM.EXE" "$DOS/TASM.EXE"
for h in "$SRC"/*.inc; do [ -f "$h" ] && sed 's/\r$//' "$h" | sed 's/$/\r/' > "$DOS/$(basename "$h" | tr 'a-z' 'A-Z')"; done
printf '%s\r\n' "@echo off" > "$DOS/RUN.BAT"
for m in "$@"; do
  M=$(echo "$m" | tr 'a-z' 'A-Z')
  sed 's/\r$//' "$SRC/$m.asm" | sed 's/$/\r/' > "$DOS/$M.ASM"
  rm -f "$DOS/$M.OBJ"
  printf '%s\r\n' "echo ==== $M >> OUT.TXT" "tasm $FLAGS $M.ASM >> OUT.TXT" >> "$DOS/RUN.BAT"
done
printf '%s\r\n' "exit" >> "$DOS/RUN.BAT"
rm -f "$DOS/OUT.TXT"
"$DOSBOX" -conf "$(cygpath -w "$R/../experiments/run.conf")" -noconsole -c "mount c \"$(cygpath -w "$DOS")\"" -c "c:" -c "RUN.BAT" >/dev/null 2>&1
tr -d '\r' < "$DOS/OUT.TXT"
