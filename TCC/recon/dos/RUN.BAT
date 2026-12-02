@echo off
echo ==== TREE >> OUT.TXT
tcc -c -ml -p -O -Z -G -d TREE.C >> OUT.TXT
echo ==== FTIME >> OUT.TXT
tcc -c -ml -p -O -Z -G -d FTIME.C >> OUT.TXT
exit
