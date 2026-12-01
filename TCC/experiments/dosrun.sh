#!/bin/sh
# Runs DOS commands in DOSBox with this folder as C: and prints their output.
# usage: sh dosrun.sh "tcc -S T2.C; tcc -c T2.C"     (needs TCC.EXE copied into this folder)
# Each command's output is appended to OUT.TXT; the batch ends with EXIT because a batch
# started with -c does not return to the rest of DOSBox's -c chain.
W=$(cd "$(dirname "$0")" && pwd)
DOSBOX=${DOSBOX:-"/c/Program Files (x86)/DOSBox-0.74-3/DOSBox.exe"}
printf '%s\r\n' "@echo off" > "$W/RUN.BAT"
echo "$1" | tr ';' '\n' | sed 's/^ *//' | while read -r l; do
  [ -z "$l" ] && continue
  printf '%s\r\n' "echo ==== $l >> OUT.TXT" "$l >> OUT.TXT" >> "$W/RUN.BAT"
done
printf '%s\r\n' "exit" >> "$W/RUN.BAT"
rm -f "$W/OUT.TXT"
"$DOSBOX" -conf "$(cygpath -w "$W/run.conf")" -noconsole -c "mount c \"$(cygpath -w "$W")\"" -c "c:" -c "RUN.BAT" >/dev/null 2>&1
tr -d '\r' < "$W/OUT.TXT"
