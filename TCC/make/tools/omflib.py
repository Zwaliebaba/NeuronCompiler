"""Minimal Intel OMF reader for Turbo C 2.0 objects and libraries (THEADR/LNAMES/SEGDEF/PUBDEF/LEDATA/FIXUPP).
   python omflib.py LIB|OBJ            list modules, segment sizes and publics
"""
import sys

def records(b, i=0):
    while i + 3 <= len(b):
        t = b[i]; ln = b[i + 1] | (b[i + 2] << 8)
        yield i, t, b[i + 3:i + 2 + ln]          # without checksum
        i += 3 + ln
        if t == 0x8A or t == 0x8B:
            return

def modules(b):
    """yield (offset, bytes) per module; handles .OBJ and .LIB (F0 header, page aligned)."""
    if b[0] == 0xF0:
        page = (b[1] | (b[2] << 8)) + 3
        i = page
        while i < len(b) and b[i] == 0x80:
            start = i
            for j, t, d in records(b, i):
                end = j + 3 + len(d) + 1
            yield start, b[start:end]
            i = (end + page - 1) // page * page
    else:
        yield 0, b

def parse(ob):
    lnames = [None]; segs = [None]; data = {}; pubs = []; name = None; fix = {}
    last = None; exts = [None]
    for i, t, d in records(ob):
        if t == 0x80:
            name = d[1:1 + d[0]].decode("latin-1")
        elif t == 0x96:
            j = 0
            while j < len(d):
                n = d[j]; lnames.append(d[j + 1:j + 1 + n].decode("latin-1")); j += 1 + n
        elif t == 0x98:
            acbp = d[0]; j = 1
            if acbp >> 5 == 0: j += 3
            segs.append((lnames[d[j + 2]], d[j] | (d[j + 1] << 8), acbp))
        elif t == 0x8C:
            j = 0
            while j < len(d):
                n = d[j]; exts.append(d[j + 1:j + 1 + n].decode("latin-1")); j += 1 + n
                j += 1 if d[j] < 0x80 else 2
        elif t == 0x90:
            j = 0
            g = d[j]; j += 1; s = d[j]; j += 1
            if s == 0: j += 2
            while j < len(d):
                n = d[j]; nm = d[j + 1:j + 1 + n].decode("latin-1"); j += 1 + n
                off = d[j] | (d[j + 1] << 8); j += 2
                j += 1 if d[j] < 0x80 else 2
                pubs.append((segs[s][0] if s else "?", off, nm))
        elif t == 0xA0:
            s = d[0]; off = d[1] | (d[2] << 8); nm = segs[s][0]
            data.setdefault(nm, {})
            for k, x in enumerate(d[3:]): data[nm][off + k] = x
            last = (nm, off)
        elif t == 0x9C and last:
            j = 0
            while j < len(d):
                if d[j] & 0x80:
                    loc = ((d[j] & 0x7F) << 8) | d[j + 1]; j += 2
                    kind = (loc >> 10) & 0x0F; pos = loc & 0x3FF
                    fd = d[j]; j += 1
                    if not (fd & 0x80):
                        if (fd >> 4) & 7 < 3: j += 1 if d[j] < 0x80 else 2
                    if not (fd & 0x08): j += 1 if d[j] < 0x80 else 2
                    if not (fd & 0x04): j += 2
                    n = {0: 1, 1: 2, 2: 2, 3: 4, 4: 1, 5: 2}.get(kind, 2)
                    for k in range(n): fix.setdefault(last[0], set()).add(last[1] + pos + k)
                else:
                    th = d[j]; j += 1
                    if ((th >> 2) & 7) < 3 or (th & 0x40) == 0 and ((th >> 2) & 7) < 3: j += 1 if d[j] < 0x80 else 2
    return name, segs[1:], data, pubs, fix

if __name__ == "__main__":
    b = open(sys.argv[1], "rb").read()
    for off, mb in modules(b):
        name, segs, data, pubs, fix = parse(mb)
        print("%06x %-12s %s  %s" % (off, name, " ".join("%s:%x" % (s[0], s[1]) for s in segs if s[1]),
                                     " ".join(p[2] for p in pubs)))
