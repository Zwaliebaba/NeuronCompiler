@echo off
echo ==== OBJOUT >> OUT.TXT
tcc -c -ml -p -O -Z -G -d OBJOUT.C >> OUT.TXT
exit
