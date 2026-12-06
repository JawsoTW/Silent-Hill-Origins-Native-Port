#!/usr/bin/env python3
"""The PSP version's room light, for librw's FLASHLIGHT = PSP (sho patch 0218). Offline; nothing on either disc is changed.

In torch rooms (zone mode 2 and 5) the PS2 keeps a dark copy of each level whose vertex colours are the room's dim
light (grey); the PSP keeps one copy of the level, and its vertex colours are that light (coloured, often brighter):
the PSP draws the level untextured into its light buffer with them (BOOT.BIN 0x7BC84, world flags 0x82) and the
textured level with the texture alone (flags 0x69: TFUNC REPLACE). This writes every PSP level's vertex colours, with
their positions, by zone, to build/pc/gamedata/psp_room_light.bin (next to the PS2 disc); librw gives each vertex of
the PS2's dark copy the colour of the nearest PSP vertex of that zone.

PSP native world meshes (plugin 0x510, platform 0x0A): a 32-byte record per mesh (count at +20, data offset at +28,
data at payload + 16 + offset), 36 bytes per vertex: u, v (f32), colour (RGBA8), normal (3 f32), position (3 f32).

File: "SHRL", u32 1, u32 zones; per zone: u8 name length, name (lower case), u32 vertices, then per vertex
3 f32 position + RGBA8 (positions within 1 mm kept once).

usage:
  python tools/psp/room_light_port.py auto [<psp game>] [--force]   what psp_import.py runs
  python tools/psp/room_light_port.py <psp game> -o out.bin [--only name ...]
"""
import os, sys, json, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import audio_audit as aa  # noqa: E402


def chunks(b, o=0, end=None):
    end = len(b) if end is None else end
    while o + 12 <= end:
        cid, size, ver = struct.unpack_from("<3I", b, o)
        if size > end - o - 12:
            return
        yield cid, o + 12, o + 12 + size
        o += 12 + size


def asset_type(p):
    """type and data offset of an 0x716 asset payload (u32 header size, name, guid, type, ...)"""
    hsize = struct.unpack_from("<I", p, 0)[0]
    o = 4
    nl = struct.unpack_from("<I", p, o)[0]
    o += 4 + nl + 16
    tl = struct.unpack_from("<I", p, o)[0]
    typ = p[o + 4:o + 4 + tl].split(b"\0")[0].decode("latin-1")
    return typ, hsize + 8


def native_vertices(p, s, e, out):
    """the vertices of one PSP native mesh block (an 0x510 chunk's payload s..e)"""
    if e - s < 16 or struct.unpack_from("<I", p, s + 12)[0] != 0x0A:
        return
    base = s + 12
    tab, data0 = base + 12, base + 4
    n = 0
    while n < 4096 and tab + 32 * n + 32 <= e:
        r = struct.unpack_from("<8I", p, tab + 32 * n)
        if r[0] != 0xFFFFFFFF or r[3] != 4:
            break
        n += 1
        cnt, off = r[5], r[7]
        if cnt > 65536 or data0 + off + 36 * cnt > e:
            continue
        for k in range(cnt):
            o = data0 + off + 36 * k
            x, y, z = struct.unpack_from("<3f", p, o + 24)
            out.append((x, y, z, p[o + 8:o + 12]))


def world_vertices(p, s, e, out):
    for cid, cs, ce in chunks(p, s, e):
        if cid == 0x510:
            native_vertices(p, cs, ce, out)
        elif cid in (0x0B, 0x0A, 0x09, 0x03):
            world_vertices(p, cs, ce, out)


def zone_vertices(data):
    """the vertices of the zone's level (its biggest drawable world)"""
    best = []
    for cid, s, e in chunks(data):
        if cid != 0x716:
            continue
        p = data[s:e]
        try:
            typ, off = asset_type(p)
        except struct.error:
            continue
        if typ != "rwID_WORLD":
            continue
        v = []
        for c2, s2, e2 in chunks(p, off):
            if c2 == 0x0B:
                world_vertices(p, s2, e2, v)
        if len(v) > len(best):
            best = v
    return best


def build(psp, only=None, log=print):
    B = aa.Game(psp)
    zones = sorted(n for n in B.members if "." not in n and (not only or n in only))
    parts, stats = [], collections.Counter()
    for n in zones:
        try:
            v = zone_vertices(B.members[n]())
        except Exception as ex:  # an odd file: skipped
            log("  %s: can't read (%s)" % (n, ex))
            continue
        if not v:
            continue
        seen, keep = set(), []
        for x, y, z, c in v:
            k = (round(x * 1000), round(y * 1000), round(z * 1000))
            if k not in seen:
                seen.add(k)
                keep.append(struct.pack("<3f", x, y, z) + c)
        name = n.lower().encode("latin-1")[:255]
        parts.append(struct.pack("<B", len(name)) + name + struct.pack("<I", len(keep)) + b"".join(keep))
        stats["zones"] += 1
        stats["vertices"] += len(keep)
    log("[room light] %d zones, %d vertices" % (stats["zones"], stats["vertices"]))
    return b"SHRL" + struct.pack("<2I", 1, len(parts)) + b"".join(parts)


from psp_source import ROOT, find_ps2, find_psp, source_stamp, psp_dir, migrate  # noqa: E402


def auto(root, force=False, psp_override=None, log=print):
    migrate(root, log)  # port 3305
    ps2 = find_ps2(root)
    if not ps2:
        log("[room light] no PS2 disc found: psp_room_light.bin not built")
        return 1
    psp = psp_override or find_psp(root)
    out = os.path.join(psp_dir(ps2), "psp_room_light.bin")  # port 3305: psp\ next to the disc
    os.makedirs(os.path.dirname(out), exist_ok=True)
    if not psp:
        log("[room light] no PSP copy found: FLASHLIGHT = PSP keeps the PS2's room light")
        return 0
    st_path = out + ".stamp"
    want = source_stamp(os.path.abspath(__file__), {"psp": psp})
    try:
        have = json.load(open(st_path))
    except (OSError, ValueError):
        have = None
    if not force and have == want and os.path.isfile(out):
        return 0
    log("[room light] building %s from %s" % (out, psp))
    data = build(psp, None, log)
    open(out + ".tmp", "wb").write(data)
    os.replace(out + ".tmp", out)
    json.dump(want, open(st_path, "w"))
    return 0


def main(argv):
    args = argv[1:]
    force = "--force" in args
    args = [a for a in args if a != "--force"]
    only = None
    if "--only" in args:
        i = args.index("--only"); only = {x.lower() for x in args[i + 1:]}; del args[i:]
    out = None
    if "-o" in args:
        i = args.index("-o"); out = args[i + 1]; del args[i:i + 2]
    if args[:1] == ["auto"] and len(args) <= 2:
        return auto(ROOT, force, args[1] if len(args) == 2 else None)
    if len(args) != 1 or not out:
        sys.exit(__doc__)
    open(out, "wb").write(build(args[0], only))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
