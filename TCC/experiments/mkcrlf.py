import sys
src = sys.stdin.read().replace("\r", "")
open(sys.argv[1], "wb").write(src.replace("\n", "\r\n").encode("latin-1"))
