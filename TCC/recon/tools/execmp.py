"""Compare two MZ executables: header fields, relocation table, load image (first differences)."""
import sys, struct
a, b = [open(p, "rb").read() for p in sys.argv[1:3]]
def hdr(x):
    f = struct.unpack("<14H", x[:28]); return dict(zip("sig lastpage pages nrel hdrparas minalloc maxalloc ss sp csum ip cs relofs ovl".split(), f))
ha, hb = hdr(a), hdr(b)
print("size", len(a), len(b))
for k in ha:
    if ha[k] != hb[k]: print("header %-9s new %6x  orig %6x" % (k, ha[k], hb[k]))
def relocs(x, h):
    return sorted(struct.unpack_from("<HH", x, h["relofs"] + 4 * i)[::-1] for i in range(h["nrel"]))
ra, rb = relocs(a, ha), relocs(b, hb)
if ra != rb:
    sa, sb = set(ra), set(rb)
    print("relocs: %d only in new, %d only in orig" % (len(sa - sb), len(sb - sa)))
    for s, o in sorted(sa - sb)[:10]: print("  new only  %04x:%04x" % (s + 0x1000, o))
    for s, o in sorted(sb - sa)[:10]: print("  orig only %04x:%04x" % (s + 0x1000, o))
ia, ib = a[ha["hdrparas"] * 16:], b[hb["hdrparas"] * 16:]
d = [i for i in range(min(len(ia), len(ib))) if ia[i] != ib[i]]
print("image %d / %d bytes, %d differ" % (len(ia), len(ib), len(d)))
prev = -99; shown = 0
for i in d:
    if i - prev > 16:
        print("  @%05x (%04x:%04x) new %s  orig %s" % (i, 0x1000 + i // 16, i % 16, ia[i:i + 12].hex(" "), ib[i:i + 12].hex(" ")))
        shown += 1
        if shown > 15: break
    prev = i
