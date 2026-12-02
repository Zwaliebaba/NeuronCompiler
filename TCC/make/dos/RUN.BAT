@echo off
echo ==== EXPR >> OUT.TXT
tcc -c -mc -p -O -Z -d -a EXPR.C >> OUT.TXT
echo ==== INPUT >> OUT.TXT
tcc -c -mc -p -O -Z -d -a INPUT.C >> OUT.TXT
echo ==== EXEC >> OUT.TXT
tcc -c -mc -p -O -Z -d -a EXEC.C >> OUT.TXT
echo ==== RULES >> OUT.TXT
tcc -c -mc -p -O -Z -d -a RULES.C >> OUT.TXT
echo ==== MACROS >> OUT.TXT
tcc -c -mc -p -O -Z -d -a MACROS.C >> OUT.TXT
echo ==== MAIN >> OUT.TXT
tcc -c -mc -p -O -Z -d -a MAIN.C >> OUT.TXT
echo ==== MAKE >> OUT.TXT
tcc -c -mc -p -O -Z -d -a MAKE.C >> OUT.TXT
echo ==== UTIL >> OUT.TXT
tcc -c -mc -p -O -Z -d -a UTIL.C >> OUT.TXT
echo ==== ERRMSG >> OUT.TXT
tcc -c -mc -p -O -Z -d -a ERRMSG.C >> OUT.TXT
echo ==== VPRINT >> OUT.TXT
tcc -c -mc -p -O -Z -d -a VPRINT.C >> OUT.TXT
echo ==== FNSPLIT >> OUT.TXT
tcc -c -mc -p -O -Z -d -a FNSPLIT.C >> OUT.TXT
exit
