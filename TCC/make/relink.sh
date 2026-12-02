#!/bin/sh
# Rebuild every MAKE module with the original TCC.EXE, link them with the original TLINK 2.0, C0C.OBJ and CC.LIB,
# and compare the result with MAKE.EXE.   usage: sh make/relink.sh   (TC20 = Turbo C 2.0 directory)
M=$(cd "$(dirname "$0")" && pwd)
TC20=${TC20:-"C:/Users/zwali/OneDrive/TCC20"}
DOSBOX=${DOSBOX:-"/c/Program Files (x86)/DOSBox-0.74-3/DOSBox.exe"}
MODS="expr input exec rules macros main make util errmsg vprint fnsplit"      # link order
sh "$M/verify.sh" $MODS || { echo "module mismatch"; exit 1; }
L="$M/link"; rm -rf "$L"; mkdir -p "$L"
cp "$TC20/TLINK.EXE" "$TC20/C0C.OBJ" "$TC20/CC.LIB" "$L/"
for m in $MODS; do cp "$M/dos/$(echo $m | tr a-z A-Z).OBJ" "$L/"; done
printf '%s\r\n' "@echo off" "tlink c0c $MODS, make, make, cc > LINK.TXT" "exit" > "$L/RUN.BAT"
"$DOSBOX" -conf "$(cygpath -w "$M/../experiments/run.conf")" -noconsole -c "mount c \"$(cygpath -w "$L")\"" -c "c:" -c "RUN.BAT" >/dev/null 2>&1
tr -d '\r' < "$L/LINK.TXT"
cmp "$L/MAKE.EXE" "$M/../MAKE.EXE" && echo "MAKE.EXE relinked: byte-identical"
