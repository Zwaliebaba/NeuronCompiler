#!/bin/sh
# Rebuild all of TCC.EXE from source (application modules in recon/src, startup and run-time library in
# recon/lib), link with the original TLINK 2.0 and compare with TCC.EXE.
# usage: sh tools/relink.sh [--nobuild] [tlink options]
# Link order: c0, the long helpers (they fill c0's _TEXT), the modules of modules.txt, then libmodules.txt.
R=$(cd "$(dirname "$0")/.." && pwd)
DOSBOX=${DOSBOX:-"/c/Program Files (x86)/DOSBox-0.74-3/DOSBox.exe"}
if [ "$1" = "--nobuild" ]; then shift; else
  sh "$R/tools/verify.sh" >/dev/null || { echo "application modules do not match: run tools/verify.sh"; exit 1; }
  sh "$R/tools/libverify.sh" >/dev/null || { echo "library modules do not match: run tools/libverify.sh"; exit 1; }
fi
L="$R/link"; rm -rf "$L"; mkdir -p "$L"
cp "$R/../TLINK.EXE" "$L/"
mods() { grep -v '^#' "$1" | awk 'NF{print $1}'; }
first="c0 ldiv llsh lrsh lursh"
for m in $first; do cp "$R/libdos/$(echo $m | tr a-z A-Z).OBJ" "$L/"; done
for m in $(mods "$R/modules.txt"); do cp "$R/dos/$(echo $m | tr a-z A-Z).OBJ" "$L/"; done
rest=$(mods "$R/libmodules.txt" | grep -v -x -E "c0|ldiv|llsh|lrsh|lursh")
for m in $rest; do cp "$R/libdos/$(echo $m | tr a-z A-Z).OBJ" "$L/"; done
# response file: object names, 6 per line, continued with +
{ echo $first $(mods "$R/modules.txt") $rest | tr ' ' '\n' | awk '{printf "%s%s", $0, (NR%6==0 ? " +\r\n" : " ")}'; printf ',TCC,TCC\r\n'; } > "$L/LINK.RSP"
printf '%s\r\n' "@echo off" "tlink $* @LINK.RSP > LINK.TXT" "exit" > "$L/RUN.BAT"
"$DOSBOX" -conf "$(cygpath -w "$R/../experiments/run.conf")" -noconsole -c "mount c \"$(cygpath -w "$L")\"" -c "c:" -c "RUN.BAT" >/dev/null 2>&1
tr -d '\r' < "$L/LINK.TXT"
if cmp "$L/TCC.EXE" "$R/../TCC.EXE"; then echo "TCC.EXE relinked: byte-identical"; else python "$R/tools/execmp.py" "$L/TCC.EXE" "$R/../TCC.EXE"; exit 1; fi
