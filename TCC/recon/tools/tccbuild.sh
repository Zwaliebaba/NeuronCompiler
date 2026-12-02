#!/bin/sh
# Compile reconstructed modules with the original TCC.EXE under DOSBox.
# usage: sh tccbuild.sh "<tcc flags>" module [module ...]     e.g.  sh tccbuild.sh "-ml -p -O -Z -G" tree
# Each <module>.c is copied (CRLF, upper case) into the build directory with the headers, TCC.EXE and TASM.EXE,
# compiled with "tcc -c <flags>", and the compiler's messages are printed. Objects land in <build>/<MODULE>.OBJ.
# Environment (all optional; for running several builds side by side):
#   DOSDIR  build directory            (default recon/dos)
#   SRCDIR  where <module>.c is read   (default recon/src)
#   HDRDIR  where the *.h are read     (default SRCDIR)
R=$(cd "$(dirname "$0")/.." && pwd)
DOS=${DOSDIR:-"$R/dos"}
SRC=${SRCDIR:-"$R/src"}
HDR=${HDRDIR:-"$SRC"}
DOSBOX=${DOSBOX:-"/c/Program Files (x86)/DOSBox-0.74-3/DOSBox.exe"}
FLAGS=$1; shift
mkdir -p "$DOS"
cp "$R/../TCC.EXE" "$DOS/TCC.EXE"
cp "$R/../TASM.EXE" "$DOS/TASM.EXE"        # tcc runs TASM for modules with inline asm
for h in "$HDR"/*.h; do                    # shared headers (tcc.h, tccgen.h), CRLF, upper case
  [ -f "$h" ] || continue
  H=$(basename "$h" | tr 'a-z' 'A-Z')
  sed 's/\r$//' "$h" | sed 's/$/\r/' > "$DOS/$H"
done
printf '%s\r\n' "@echo off" > "$DOS/RUN.BAT"
for m in "$@"; do
  M=$(echo "$m" | tr 'a-z' 'A-Z')
  sed 's/\r$//' "$SRC/$m.c" | sed 's/$/\r/' > "$DOS/$M.C"
  rm -f "$DOS/$M.OBJ"
  printf '%s\r\n' "echo ==== $M >> OUT.TXT" "tcc -c $FLAGS $M.C >> OUT.TXT" >> "$DOS/RUN.BAT"
done
printf '%s\r\n' "exit" >> "$DOS/RUN.BAT"
rm -f "$DOS/OUT.TXT"
"$DOSBOX" -conf "$(cygpath -w "$R/../experiments/run.conf")" -noconsole -c "mount c \"$(cygpath -w "$DOS")\"" -c "c:" -c "RUN.BAT" >/dev/null 2>&1
tr -d '\r' < "$DOS/OUT.TXT"
