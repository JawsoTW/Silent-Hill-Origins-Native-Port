#!/usr/bin/env python3
"""PSP lighting and effects settings for the PS2 game (sho patch 0154). Offline; nothing on either disc is changed.

The PSP version sets up many places with other values than the PS2 one: ambient light colours (CColorLight) and
light sources (CFastLightSource, CSpotLightSurface) -- most of the asylum's and theatre's otherworld rooms are lit two
to four times brighter on the PSP -- and fog (CFogConfig: distances, density) and bloom (CBloomCfg). This writes every
such value, keyed by the placed object's GUID, to build/pc/gamedata/psp_lighting.txt; the game (PC SETTINGS >
GRAPHICS > LIGHTING / EFFECTS = PSP) puts them into the objects as their zone loads.

Only values the PS2 object also has, of the same size, are taken (numbers, colours, positions): asset links (16 bytes:
the fog's model) and names (the fog texture, FX_fog_ALPHA on the PS2) stay the PS2's, and objects only one version
has stay as they are -- except where a zone swapped an object for a new one of the same class on the PSP (a new GUID,
e.g. the motel's fog), which is paired with the PS2's in order.

usage:
  python tools/psp/light_port.py auto [<psp game>] [--force]   what psp_import.py / play.bat runs: finds both games
                                                                   (psp_source.py), builds when missing or out of date
  python tools/psp/light_port.py <ps2 game> <psp game> [-o out.txt]
"""
import os, sys, json, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import audio_audit as aa  # noqa: E402

EFFECTS = ("CFogConfig", "CBloomCfg")
LIGHTING = ("CColorLight", "CFastLightSource", "CSpotLightSurface", "CBaseLight")
CLASSES = EFFECTS + LIGHTING
HEADER = "# sho psp_lighting 1: guid category section tag ps2-bytes psp-bytes (light_port.py; one line per value)\n"


def chunks(b, o=0, end=None):
    end = len(b) if end is None else end
    while o + 12 <= end:
        cid, size, ver = struct.unpack_from("<3I", b, o)
        if size > end - o - 12:
            return
        yield cid, o + 12, o + 12 + size
        o += 12 + size


def cstr(d):
    return d.split(b"\0")[0].decode("latin-1")


def entity(p):
    """class, guid, [(section, tag, bytes)] of an 0x704 chunk payload (u32 0, then records: u32 size, u32 tag, data)"""
    o, recs, cls, guid, section = 4, [], "", "", ""
    while o + 8 <= len(p):
        size, tag = struct.unpack_from("<2I", p, o)
        if size < 8 or o + size > len(p):
            break
        d = p[o + 8:o + size]
        if tag == 0x20000000:
            cls = cstr(d)
        elif tag == 0x40000000:
            guid = d[:16].hex()
        elif tag == 0x80000000:
            section = cstr(d)
        else:
            recs.append((section, tag, bytes(d)))
        o += size
    return cls, guid, recs


def zone_entities(data):
    out = collections.OrderedDict()
    for cid, s, e in chunks(data):
        if cid == 0x704:
            try:
                cls, guid, recs = entity(data[s:e])
            except struct.error:
                continue
            if guid and cls in CLASSES:
                out[guid] = (cls, recs)
    return out


def is_text(d):
    s = d.split(b"\0")[0]
    return len(s) >= 2 and all(32 <= c < 127 for c in s)


def values(a, b):
    """(section, tag, ps2, psp) the PSP sets to another value, same size, not a link or a name"""
    da = {(s, t): d for s, t, d in a}
    out = []
    for s, t, d in b:
        k = (s, t)
        if k in da and len(da[k]) == len(d) and da[k] != d and len(d) != 16 and not (is_text(d) or is_text(da[k])):
            out.append((s, t, da[k], d))
    return out


def build(ps2, psp, log=print):
    A, B = aa.Game(ps2), aa.Game(psp)
    zones = sorted(n for n in set(A.members) & set(B.members) if "." not in n)
    lines, seen, stats = [], {}, collections.Counter()
    for n in zones:
        try:
            ea, eb = zone_entities(A.members[n]()), zone_entities(B.members[n]())
        except Exception as ex:  # an odd file: skipped
            log("  %s: can't read (%s)" % (n, ex))
            continue
        pairs = [(g, g) for g in ea if g in eb and ea[g][0] == eb[g][0]]
        for cls in CLASSES:  # replaced objects (new GUID on the PSP): paired in order
            oa = [g for g in ea if g not in eb and ea[g][0] == cls]
            ob = [g for g in eb if g not in ea and eb[g][0] == cls]
            pairs += list(zip(oa, ob))
        for ga, gb in pairs:
            cls = ea[ga][0]
            for s, t, x, y in values(ea[ga][1], eb[gb][1]):
                key = (ga, s, t, x)  # the game only changes a value that is the PS2's (x)
                if key in seen:
                    if seen[key] != y:
                        stats["conflicting (kept the first)"] += 1
                    continue
                seen[key] = y
                cat = "effects" if cls in EFFECTS else "lighting"
                lines.append("%s %s %s %d %s %s  # %s %s" % (ga, cat, s, t, x.hex(), y.hex(), n, cls))
                stats[cat + " values"] += 1
                stats[cat + " objects"] += 0
        stats["zones"] += 1
    objs = collections.Counter(l.split()[1] for l in {" ".join(l.split()[:2]) for l in lines})
    log("[light] %d zones: %d lighting values in %d objects, %d effects values in %d objects%s" % (
        stats["zones"], stats["lighting values"], objs["lighting"], stats["effects values"], objs["effects"],
        "; %d conflicting" % stats["conflicting (kept the first)"] if stats["conflicting (kept the first)"] else ""))
    return HEADER + "\n".join(lines) + "\n"


from psp_source import ROOT, find_ps2, find_psp, source_stamp, psp_dir, migrate  # noqa: E402


def auto(root, force=False, psp_override=None, log=print):
    migrate(root, log)  # port 3305
    ps2 = find_ps2(root)
    if not ps2:
        log("[light] no PS2 disc found: psp_lighting.txt not built")
        return 1
    psp = psp_override or find_psp(root)
    out = os.path.join(psp_dir(ps2), "psp_lighting.txt")  # port 3305: psp\ next to the disc
    os.makedirs(os.path.dirname(out), exist_ok=True)
    if not psp:
        log("[light] no PSP copy found: LIGHTING / EFFECTS stay PS2 only")
        return 0
    st_path = out + ".stamp"
    want = source_stamp(os.path.abspath(__file__), {"ps2": ps2, "psp": psp if os.path.isfile(psp) else psp})
    try:
        have = json.load(open(st_path))
    except (OSError, ValueError):
        have = None
    if not force and have == want and os.path.isfile(out):
        return 0
    log("[light] building %s from %s + %s" % (out, ps2, psp))
    text = build(ps2, psp, log)
    open(out, "w", encoding="ascii", newline="\n").write(text)
    json.dump(want, open(st_path, "w"))
    return 0


def main(argv):
    args = argv[1:]
    force = "--force" in args
    args = [a for a in args if a != "--force"]
    out = None
    if "-o" in args:
        i = args.index("-o"); out = args[i + 1]; del args[i:i + 2]
    if args[:1] == ["auto"] and len(args) <= 2:
        return auto(ROOT, force, args[1] if len(args) == 2 else None)
    if len(args) != 2:
        sys.exit(__doc__)
    text = build(args[0], args[1])
    if out:
        open(out, "w", encoding="ascii", newline="\n").write(text)
    else:
        sys.stdout.write(text)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
