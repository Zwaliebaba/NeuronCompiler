"""Compare the code segment of a Turbo C .OBJ with the bytes of the same module in TCC.EXE.

usage: python objcmp.py FILE.OBJ SEG:OFF [--exe=TCC.EXE] [--dgroup=3420] [--data=OFF] [--fixups=F.json] [--quiet]

SEG:OFF is where the module's code starts in Ghidra's load image (based at 1000:0000), e.g. 2746:000D.
Bytes covered by a FIXUPP in the object are masked: they hold addresses that only the linker fills in.
Exit status 0 when every unmasked byte matches.
"""
import sys, os, struct

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_EXE = os.path.join(HERE, "..", "..", "TCC.EXE")


def idx(d, i):
    if d[i] & 0x80:
        return ((d[i] & 0x7F) << 8) | d[i + 1], i + 2
    return d[i], i + 1


def name(d, i):
    n = d[i]
    return d[i + 1:i + 1 + n].decode("latin-1"), i + 1 + n


def read_obj(path):
    """-> (code bytes, set of masked offsets, segment name, publics {name: off})"""
    b = open(path, "rb").read()
    i = 0; lnames = ["?"]; segs = [None]; image = {}; mask = set(); last = None; pubs = {}
    exts = ["?"]; grps = ["?"]; global FIXUPS, DATA, DMASK, DPUBS, BSSLEN; FIXUPS = []; DATA = {}; DMASK = set(); DPUBS = {}; BSSLEN = 0
    while i < len(b):
        t = b[i]; ln = b[i + 1] | (b[i + 2] << 8); d = b[i + 3:i + 3 + ln - 1]
        if t == 0x96:
            j = 0
            while j < len(d):
                x, j = name(d, j); lnames.append(x)
        elif t == 0x98:
            acbp = d[0]; j = 1
            if (acbp >> 5) == 0: j += 3
            slen = d[j] | (d[j + 1] << 8); j += 2
            sn, j = idx(d, j); cn, j = idx(d, j)
            segs.append((lnames[sn], lnames[cn], slen))
            if lnames[cn] == "BSS": BSSLEN = slen
        elif t in (0x8C, 0xB0):
            j = 0
            while j < len(d):
                x, j = name(d, j); ty, j = idx(d, j); exts.append(x)
                if t == 0xB0:
                    kind = d[j]; j += 1
                    for _ in range(2 if kind == 0x61 else 1):
                        v = d[j]; j += 1 if v < 0x81 else 1 + {0x81: 2, 0x84: 3, 0x88: 4}[v]
        elif t == 0x9A:
            g, j = idx(d, 0); grps.append(lnames[g])
        elif t == 0x90:
            g, j = idx(d, 0); sg, j = idx(d, j)
            if sg == 0: j += 2
            while j < len(d):
                x, j = name(d, j); off = d[j] | (d[j + 1] << 8); j += 2; ty, j = idx(d, j)
                if segs[sg] and segs[sg][1] == "CODE": pubs[x] = off
                elif segs[sg]: DPUBS[x] = (segs[sg][0], off)
        elif t in (0xA0, 0xA1):
            sg, j = idx(d, 0); off = d[j] | (d[j + 1] << 8); j += 2
            data = d[j:]
            last = (sg, off, len(data))
            if segs[sg][1] == "CODE":
                for k, c in enumerate(data): image[off + k] = c
            elif segs[sg][1] == "DATA":
                for k, c in enumerate(data): DATA[off + k] = c
        elif t in (0x9C, 0x9D):
            j = 0
            while j < len(d):
                c = d[j]
                if c & 0x80:   # FIXUP subrecord
                    locat = ((c << 8) | d[j + 1]); j += 2
                    loc = (locat >> 10) & 0xF; dro = locat & 0x3FF
                    fixdat = d[j]; j += 1
                    if not (fixdat & 0x80):
                        fr = (fixdat >> 4) & 7
                        if fr < 3: _, j = idx(d, j)
                    tname = "?"
                    if not (fixdat & 0x08):
                        ti, j = idx(d, j)   # target datum: segment/group/external index
                        tm = fixdat & 3
                        tname = {0: lambda: "SEG:" + (segs[ti][0] if ti < len(segs) and segs[ti] else "?"),
                                 1: lambda: "GRP:" + (grps[ti] if ti < len(grps) else "?"),
                                 2: lambda: exts[ti] if ti < len(exts) else "?"}.get(tm, lambda: "?")()
                    disp = 0
                    if not (fixdat & 0x04): disp = d[j] | (d[j + 1] << 8); j += 2
                    size = {0: 1, 1: 2, 2: 2, 3: 4, 4: 1, 5: 2, 9: 2, 11: 6, 13: 4}.get(loc, 2)
                    if last and segs[last[0]][1] == "CODE":
                        FIXUPS.append({"pos": last[1] + dro, "loc": loc, "self": not (locat & 0x4000), "target": tname, "disp": disp})
                    if last and segs[last[0]][1] == "CODE":
                        for k in range(size): mask.add(last[1] + dro + k)
                    elif last and segs[last[0]][1] == "DATA":
                        for k in range(size): DMASK.add(last[1] + dro + k)
                else:          # THREAD subrecord
                    j += 1
                    method = (c >> 2) & 7
                    if (c & 0x40) == 0:
                        if method < 3: _, j = idx(d, j)
                    else:
                        if method < 3: _, j = idx(d, j)
        i += 3 + ln
    n = max(image) + 1 if image else 0
    code = bytes(image.get(k, 0) for k in range(n))
    segname = [s[0] for s in segs[1:] if s and s[1] == "CODE"]
    return code, mask, (segname[0] if segname else "?"), pubs


def exe_bytes(exe, seg, off, n):
    b = open(exe, "rb").read()
    hdr = struct.unpack_from("<H", b, 8)[0] * 16
    pos = hdr + (seg - 0x1000) * 16 + off
    return b[pos:pos + n]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    quiet = "--quiet" in sys.argv
    exe = DEFAULT_EXE; dgroup = 0x3420
    for a in sys.argv:
        if a.startswith("--exe="): exe = a[6:]
        if a.startswith("--dgroup="): dgroup = int(a[9:], 16)
    obj, where = args[0], args[1]
    seg, off = [int(x, 16) for x in where.split(":")]
    code, mask, segname, pubs = read_obj(obj)
    orig = exe_bytes(exe, seg, off, len(code))
    diffs = [k for k in range(len(code)) if k not in mask and (k >= len(orig) or code[k] != orig[k])]
    starts = sorted((o, nm) for nm, o in pubs.items())
    def where_(k):
        f = [nm for o, nm in starts if o <= k]
        return f[-1] if f else "?"
    print("%s: %s, %d bytes, %d masked, %d differ" % (os.path.basename(obj), segname, len(code), len(mask), len(diffs)))
    for a in sys.argv:
        if a.startswith("--fixups="):   # JSON for the Ghidra-side target check (tcc_fixcheck.py)
            import json
            out = []
            for fx in FIXUPS:
                p = fx["pos"]; raw = orig[p:p + {0: 1, 1: 2, 2: 2, 3: 4, 4: 1, 5: 2}.get(fx["loc"], 2)]
                fx = dict(fx); fx["exe"] = raw.hex(); fx["obj"] = code[p:p + len(raw)].hex(); fx["addr"] = "%04x:%04x" % (seg, off + p); out.append(fx)
            dbase = [x[7:] for x in sys.argv if x.startswith("--data=")]
            json.dump({"obj": obj, "base": where, "dgroup": "%04x" % dgroup, "codeseg": segname, "database": dbase[0] if dbase else None, "fixups": out}, open(a[9:], "w"), indent=0)
    if diffs and not quiet:
        shown = 0; prev = -99
        for k in diffs:
            if k - prev > 1:
                lo = max(0, k - 4); hi = min(len(code), k + 12)
                print("  @%04X (%04X:%04X) in %s" % (k, seg, off + k, where_(k)))
                print("    obj: " + " ".join(("..") if j in mask else "%02x" % code[j] for j in range(lo, hi)))
                print("    exe: " + " ".join(("..") if j in mask else "%02x" % orig[j] for j in range(lo, min(hi, len(orig)))))
                shown += 1
                if shown >= 12: print("  ..."); break
            prev = k
    for a in sys.argv:
        if a.startswith("--data="):
            doff = int(a[7:], 16)
            n = max(DATA) + 1 if DATA else 0
            dimg = bytes(DATA.get(k, 0) for k in range(n))
            dorig = exe_bytes(exe, dgroup, doff, n)
            dd = [k for k in range(n) if k not in DMASK and dimg[k] != dorig[k]]
            print("  _DATA: %d bytes at %04X:%04X, %d masked, %d differ; _BSS %d bytes; data publics: %s" % (
                n, dgroup, doff, len(DMASK), len(dd), BSSLEN, ", ".join("%s@%s+%X" % (k, v[0], v[1]) for k, v in sorted(DPUBS.items(), key=lambda x: x[1]))))
            if dd:
                print("    obj: " + dimg.hex(" "))
                print("    exe: " + dorig.hex(" "))
                diffs = diffs + dd
    sys.exit(0 if not diffs else 1)


if __name__ == "__main__":
    main()
