@echo off
echo ==== ASMOUT >> OUT.TXT
tcc -c -ml -p -O -Z -G -d ASMOUT.C >> OUT.TXT
echo ==== ASMSTMT >> OUT.TXT
tcc -c -ml -p -O -Z -G -d ASMSTMT.C >> OUT.TXT
echo ==== BRANCH >> OUT.TXT
tcc -c -ml -p -O -Z -G -d BRANCH.C >> OUT.TXT
echo ==== CALL >> OUT.TXT
tcc -c -ml -p -O -Z -G -d CALL.C >> OUT.TXT
echo ==== CHECK >> OUT.TXT
tcc -c -ml -p -O -Z -G -d CHECK.C >> OUT.TXT
echo ==== CODEQ >> OUT.TXT
tcc -c -ml -p -O -Z -G -d CODEQ.C >> OUT.TXT
echo ==== COMPILE >> OUT.TXT
tcc -c -ml -p -O -Z -G -d COMPILE.C >> OUT.TXT
echo ==== DECL >> OUT.TXT
tcc -c -ml -p -O -Z -G -d DECL.C >> OUT.TXT
echo ==== DECLARTR >> OUT.TXT
tcc -c -ml -p -O -Z -G -d DECLARTR.C >> OUT.TXT
echo ==== EXPAND >> OUT.TXT
tcc -c -ml -p -O -Z -G -d EXPAND.C >> OUT.TXT
echo ==== EXPR >> OUT.TXT
tcc -c -ml -p -O -Z -G -d EXPR.C >> OUT.TXT
echo ==== FOLD >> OUT.TXT
tcc -c -ml -p -O -Z -G -d FOLD.C >> OUT.TXT
echo ==== FRAME >> OUT.TXT
tcc -c -ml -p -O -Z -G -d FRAME.C >> OUT.TXT
echo ==== FTIME >> OUT.TXT
tcc -c -ml -p -O -Z -G -d FTIME.C >> OUT.TXT
echo ==== GENEXPR >> OUT.TXT
tcc -c -ml -p -O -Z -G -d GENEXPR.C >> OUT.TXT
echo ==== GENSTMT >> OUT.TXT
tcc -c -ml -p -O -Z -G -d GENSTMT.C >> OUT.TXT
echo ==== GLOBALS >> OUT.TXT
tcc -c -ml -p -O -Z -G -d GLOBALS.C >> OUT.TXT
echo ==== GLOBALS2 >> OUT.TXT
tcc -c -ml -p -O -Z -G -d GLOBALS2.C >> OUT.TXT
echo ==== IDENT >> OUT.TXT
tcc -c -ml -p -O -Z -G -d IDENT.C >> OUT.TXT
echo ==== INITZR >> OUT.TXT
tcc -c -ml -p -O -Z -G -d INITZR.C >> OUT.TXT
echo ==== INSN >> OUT.TXT
tcc -c -ml -p -O -Z -G -d INSN.C >> OUT.TXT
echo ==== INTRIN >> OUT.TXT
tcc -c -ml -p -O -Z -G -d INTRIN.C >> OUT.TXT
echo ==== JUMPOPT >> OUT.TXT
tcc -c -ml -p -O -Z -G -d JUMPOPT.C >> OUT.TXT
echo ==== KINDTAB >> OUT.TXT
tcc -c -ml -p -O -Z -G -d KINDTAB.C >> OUT.TXT
echo ==== LABELS >> OUT.TXT
tcc -c -ml -p -O -Z -G -d LABELS.C >> OUT.TXT
echo ==== LEX >> OUT.TXT
tcc -c -ml -p -O -Z -G -d LEX.C >> OUT.TXT
echo ==== LOWER >> OUT.TXT
tcc -c -ml -p -O -Z -G -d LOWER.C >> OUT.TXT
echo ==== MACRO >> OUT.TXT
tcc -c -ml -p -O -Z -G -d MACRO.C >> OUT.TXT
echo ==== MAIN >> OUT.TXT
tcc -c -ml -p -O -Z -G -d MAIN.C >> OUT.TXT
echo ==== MEMORY >> OUT.TXT
tcc -c -ml -p -O -Z -G -d MEMORY.C >> OUT.TXT
echo ==== MESSAGE >> OUT.TXT
tcc -c -ml -p -O -Z -G -d MESSAGE.C >> OUT.TXT
echo ==== OBJOUT >> OUT.TXT
tcc -c -ml -p -O -Z -G -d OBJOUT.C >> OUT.TXT
echo ==== OMF >> OUT.TXT
tcc -c -ml -p -O -Z -G -d OMF.C >> OUT.TXT
echo ==== OPERAND >> OUT.TXT
tcc -c -ml -p -O -Z -G -d OPERAND.C >> OUT.TXT
echo ==== OPTIONS >> OUT.TXT
tcc -c -ml -p -O -Z -G -d OPTIONS.C >> OUT.TXT
echo ==== OUTFILE >> OUT.TXT
tcc -c -ml -p -O -Z -G -d OUTFILE.C >> OUT.TXT
echo ==== PP >> OUT.TXT
tcc -c -ml -p -O -Z -G -d PP.C >> OUT.TXT
echo ==== PPINPUT >> OUT.TXT
tcc -c -ml -p -O -Z -G -d PPINPUT.C >> OUT.TXT
echo ==== PREDEF >> OUT.TXT
tcc -c -ml -p -O -Z -G -d PREDEF.C >> OUT.TXT
echo ==== REGALLOC >> OUT.TXT
tcc -c -ml -p -O -Z -G -d REGALLOC.C >> OUT.TXT
echo ==== SOURCE >> OUT.TXT
tcc -c -ml -p -O -Z -G -d SOURCE.C >> OUT.TXT
echo ==== STATINIT >> OUT.TXT
tcc -c -ml -p -O -Z -G -d STATINIT.C >> OUT.TXT
echo ==== STMT >> OUT.TXT
tcc -c -ml -p -O -Z -G -d STMT.C >> OUT.TXT
echo ==== STRLIT >> OUT.TXT
tcc -c -ml -p -O -Z -G -d STRLIT.C >> OUT.TXT
echo ==== STRUCTGN >> OUT.TXT
tcc -c -ml -p -O -Z -G -d STRUCTGN.C >> OUT.TXT
echo ==== SYMBOL >> OUT.TXT
tcc -c -ml -p -O -Z -G -d SYMBOL.C >> OUT.TXT
echo ==== TAGS >> OUT.TXT
tcc -c -ml -p -O -Z -G -d TAGS.C >> OUT.TXT
echo ==== TREE >> OUT.TXT
tcc -c -ml -p -O -Z -G -d TREE.C >> OUT.TXT
echo ==== TYPES >> OUT.TXT
tcc -c -ml -p -O -Z -G -d TYPES.C >> OUT.TXT
exit
