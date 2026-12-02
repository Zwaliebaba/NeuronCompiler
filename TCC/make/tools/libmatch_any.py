"""Find library modules in a multi-segment (large model) EXE: python libmatch_any.py EXE LIB DGROUPSEG
   Searches each module's code segment (*_TEXT) over the whole load image and its _DATA inside DGROUP.
   Prints linear image offset and seg:off (segment = (linear - off)/16 + 0x1000 for the module's own paragraph)."""
import sys, struct
from omflib import modules, parse
exe, lib = sys.argv[1:3]; dgseg = int(sys.argv[3], 16)
b = open(exe, "rb").read(); img = b[struct.unpack("<H", b[8:10])[0] * 16:]
dgbase = (dgseg - 0x1000) * 16
def find(seg, fx, lo, hi, step=1):
    n = max(seg) + 1
    keys = [k for k in sorted(seg) if k not in fx]
    if len(keys) < 4: return []
    k0 = keys[0]; b0 = seg[k0]; hits = []
    a = lo
    while True:
        a = img.find(bytes([b0]), a + k0, hi + k0) - k0 if a >= lo else img.find(bytes([b0]), lo + k0, hi + k0) - k0
        if a < lo: break
        if a + n <= len(img) and all(img[a + k] == seg[k] for k in keys): hits.append(a)
        a += 1
        if a + n > hi: break
    return hits
for off, mb in modules(open(lib, "rb").read()):
    name, segs, data, pubs, fix = parse(mb)
    out = []
    for sname, size, acbp in segs:
        if not sname.endswith("_TEXT") or size < 4 or sname not in data: continue
        h = find(data[sname], fix.get(sname, set()), 0, dgbase)
        if len(h) == 1:
            lin = h[0]; seg = 0x1000 + lin // 16; o = lin % 16
            out.append("%s@%05x" % (sname, lin))
            for s, po, pn in pubs:
                if s == sname: print("    %04X:%04X %s" % (seg, o + po, pn))
        elif h: out.append("%s ambiguous %d" % (sname, len(h)))
    if "_DATA" in data and len(data["_DATA"]) >= 4:
        h = find(data["_DATA"], fix.get("_DATA", set()), dgbase, len(img))
        if len(h) == 1:
            out.append("_DATA@%04x" % (h[0] - dgbase))
            for s, po, pn in pubs:
                if s == "_DATA": print("    %04X:%04X %s" % (dgseg, h[0] - dgbase + po, pn))
    if out: print("%-9s %s" % (name, " ".join(out)))
