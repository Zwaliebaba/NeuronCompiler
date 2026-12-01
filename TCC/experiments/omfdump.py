"""Minimal Intel OMF (8086) record dumper for Turbo C 2.0 objects.  usage: python omfdump.py FILE.OBJ"""
import sys

NAMES = {0x80: "THEADR", 0x88: "COMENT", 0x8A: "MODEND", 0x8C: "EXTDEF", 0x8E: "TYPDEF", 0x90: "PUBDEF",
         0x94: "LINNUM", 0x96: "LNAMES", 0x98: "SEGDEF", 0x9A: "GRPDEF", 0x9C: "FIXUPP", 0xA0: "LEDATA",
         0xA2: "LIDATA", 0xB0: "COMDEF"}


def idx(d, i):
    if d[i] & 0x80:
        return ((d[i] & 0x7F) << 8) | d[i + 1], i + 2
    return d[i], i + 1


def name(d, i):
    n = d[i]
    return d[i + 1:i + 1 + n].decode("latin-1"), i + 1 + n


def main(path):
    b = open(path, "rb").read()
    i = 0; lnames = ["?"]
    while i < len(b):
        t = b[i]; ln = b[i + 1] | (b[i + 2] << 8); d = b[i + 3:i + 3 + ln - 1]
        csum = (sum(b[i:i + 3 + ln]) & 0xFF)
        nm = NAMES.get(t, "%02X" % t)
        s = ""
        if t == 0x80:
            s = name(d, 0)[0]
        elif t == 0x88:
            s = "attr %02X class %02X: %s" % (d[0], d[1], d[2:].hex(" ") if not all(32 <= c < 127 for c in d[2:]) or len(d) < 3 else repr(d[2:].decode("latin-1")))
        elif t == 0x96:
            j = 0; ns = []
            while j < len(d):
                x, j = name(d, j); ns.append(x)
            lnames += ns; s = ", ".join("%d:%s" % (len(lnames) - len(ns) + k, x) for k, x in enumerate(ns))
        elif t == 0x98:
            acbp = d[0]; j = 1
            if (acbp >> 5) == 0: j += 3
            slen = d[j] | (d[j + 1] << 8); j += 2
            sn, j = idx(d, j); cn, j = idx(d, j); on, j = idx(d, j)
            s = "acbp %02X (align %d comb %d big %d) len %04X name %s class %s ovl %d" % (
                acbp, acbp >> 5, (acbp >> 2) & 7, (acbp >> 1) & 1, slen, lnames[sn], lnames[cn], on)
        elif t == 0x9A:
            g, j = idx(d, 0); segs = []
            while j < len(d):
                j += 1; x, j = idx(d, j); segs.append(x)
            s = "%s = segs %s" % (lnames[g], segs)
        elif t in (0x90, 0x8C, 0xB0):
            j = 0
            if t == 0x90:
                g, j = idx(d, 0); sg, j = idx(d, j)
                if sg == 0: j += 2
                s = "grp %d seg %d: " % (g, sg)
            items = []
            while j < len(d):
                x, j = name(d, j)
                if t == 0x90:
                    off = d[j] | (d[j + 1] << 8); j += 2; ty, j = idx(d, j); items.append("%s@%04X" % (x, off))
                elif t == 0x8C:
                    ty, j = idx(d, j); items.append(x)
                else:
                    ty, j = idx(d, j); kind = d[j]; j += 1
                    def cl(j):
                        v = d[j]
                        if v < 0x81: return v, j + 1
                        n = {0x81: 2, 0x84: 3, 0x88: 4}[v]
                        return int.from_bytes(d[j + 1:j + 1 + n], "little"), j + 1 + n
                    if kind == 0x61:
                        a, j = cl(j); c, j = cl(j); items.append("%s far %dx%d" % (x, a, c))
                    else:
                        a, j = cl(j); items.append("%s near %d" % (x, a))
            s += ", ".join(items)
        elif t == 0xA0:
            sg, j = idx(d, 0); off = d[j] | (d[j + 1] << 8); j += 2
            s = "seg %d off %04X: %s" % (sg, off, d[j:].hex(" "))
        elif t == 0x94:
            g, j = idx(d, 0); sg, j = idx(d, j); pairs = []
            while j + 3 < len(d):
                pairs.append("%d@%04X" % (d[j] | (d[j + 1] << 8), d[j + 2] | (d[j + 3] << 8))); j += 4
            s = "seg %d: %s" % (sg, " ".join(pairs))
        else:
            s = d.hex(" ")
        print("%-6s len %3d%s %s" % (nm, ln, "" if csum == 0 else " BADSUM", s))
        i += 3 + ln


if __name__ == "__main__":
    main(sys.argv[1])
