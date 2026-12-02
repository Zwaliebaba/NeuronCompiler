"""Find the Turbo C library modules linked into an .EXE: python libmatch.py EXE LIB C0.OBJ codeend dgroupseg
   Prints, per module found, its code address and the addresses of its publics (Ghidra-style 1000:xxxx / DGROUP)."""
import sys, struct
from omflib import modules, parse
exe, lib, c0 = sys.argv[1:4]
codeend = int(sys.argv[4], 16); dgseg = int(sys.argv[5], 16)
b = open(exe, "rb").read(); img = b[struct.unpack("<H", b[8:10])[0] * 16:]
dgbase = (dgseg - 0x1000) * 16
def find(seg, fx, lo, hi):
    n = max(seg) + 1
    keys = [k for k in range(n) if k in seg and k not in fx]
    if not keys: return []
    hits = []
    for a in range(lo, hi - n + 1):
        ok = True
        for k in keys:
            if img[a + k] != seg[k]: ok = False; break
        if ok: hits.append(a)
    return hits
res = []
for off, mb in modules(open(lib, "rb").read()):
    name, segs, data, pubs, fix = parse(mb)
    tx = data.get("_TEXT"); dt = data.get("_DATA")
    tsz = dict((s[0], s[1]) for s in segs).get("_TEXT", 0)
    hit = None
    if tx and tsz >= 4:
        h = find(tx, fix.get("_TEXT", set()), 0x1bc, codeend)
        if len(h) == 1: hit = h[0]
        elif len(h) > 1: hit = h
    dhit = None
    if dt and len(dt) >= 4:
        h = find(dt, fix.get("_DATA", set()), dgbase, len(img))
        if len(h) == 1: dhit = h[0] - dgbase
    if hit is not None or dhit is not None:
        res.append((hit if isinstance(hit, int) else 1 << 30, name, hit, dhit, pubs, tsz))
for _, name, hit, dhit, pubs, tsz in sorted(res, key=lambda r: r[0]):
    hs = ("1000:%04x" % hit) if isinstance(hit, int) else str(hit)
    print("%-10s code %s size %x data %s" % (name, hs, tsz, ("%04x" % dhit) if dhit is not None else "-"))
    for seg, o, nm in pubs:
        if seg == "_TEXT" and isinstance(hit, int): print("    1000:%04x %s" % (hit + o, nm))
        elif seg == "_DATA" and dhit is not None: print("    %04x:%04x %s" % (dgseg, dhit + o, nm))
        else: print("    %s+%x %s" % (seg, o, nm))
