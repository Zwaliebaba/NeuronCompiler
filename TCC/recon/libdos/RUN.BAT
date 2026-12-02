@echo off
echo ==== C0 >> OUT.TXT
tasm /mx C0.ASM >> OUT.TXT
echo ==== LDIV >> OUT.TXT
tasm /mx LDIV.ASM >> OUT.TXT
echo ==== LLSH >> OUT.TXT
tasm /mx LLSH.ASM >> OUT.TXT
echo ==== LRSH >> OUT.TXT
tasm /mx LRSH.ASM >> OUT.TXT
echo ==== LURSH >> OUT.TXT
tasm /mx LURSH.ASM >> OUT.TXT
echo ==== LXMUL >> OUT.TXT
tasm /mx LXMUL.ASM >> OUT.TXT
echo ==== PADA >> OUT.TXT
tasm /mx PADA.ASM >> OUT.TXT
echo ==== PADD >> OUT.TXT
tasm /mx PADD.ASM >> OUT.TXT
echo ==== PSBP >> OUT.TXT
tasm /mx PSBP.ASM >> OUT.TXT
echo ==== SCOPY >> OUT.TXT
tasm /mx SCOPY.ASM >> OUT.TXT
echo ==== SETCARRY >> OUT.TXT
tasm /mx SETCARRY.ASM >> OUT.TXT
echo ==== LTOA10 >> OUT.TXT
tasm /mx LTOA10.ASM >> OUT.TXT
exit
