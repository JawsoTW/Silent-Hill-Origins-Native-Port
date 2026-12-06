#!/usr/bin/env python3
r"""Add the PSP version's extra level props to the PS2 rooms (sho patch 0155, PC SETTINGS > PSP > PSP GEOMETRY), or
give the PS2 rooms the PSP's whole level meshes (sho patch 0158, PSP ROOMS). Offline; the disc is not changed.

geo_compare.py showed that the PS2 level meshes are the more detailed ones, but that 95 rooms lost props the PSP
still has in its level mesh (gurneys, vines, chairs, the pram, ...; props the PS2 rebuilt as its own models are left
alone). PSP GEOMETRY takes every PSP triangle of such a prop (a group of PSP points further than 10 cm from any PS2
surface, with no PS2 geometry inside its box), turns it into PS2 native mesh data (the same DMA/VIF layout as the
room's own meshes) and appends it to the room's level mesh; also to the PS2's 2nd, dark copy of each level mesh,
with the PSP's own baked vertex colours. Textures: the PS2's own version when it has one (name, name_PS2, ...),
otherwise the PSP texture converted to a PS2 one and added to the room's .txd files. Collision (2026-11-09):
each floor-standing prop gets a box in the room's collision (zone_add_collision); before, the props had none.
PSP ROOMS (psp_rooms=1) does the same with every PSP level mesh triangle instead, in place of the PS2's (the PS2's
sectors, materials and plugins kept; collision stays the PS2's, plus the prop boxes); textures: a PS2 texture only when its name is the
very same, else the PSP's converted. PSP MODELS (psp_models=1, sho patch 0161, geo_models.py): the PSP's character
and item models where both versions have the same skeleton, their textures added to the file's own dictionary.
PSP ANIMATIONS (psp_animations=1, sho patch 0167): the PSP's whole characters instead -- skeleton, meshes, face and
animations (Travis included: 44 frames on the PSP, 54 on the PS2); files where that can't be done get PSP MODELS'.
PSP SKY DOMES (psp_skydomes=1, sho patch 0169): the night sky domes only the PSP has (5 motel otherworld areas).
PSP TEXTURES (psp_textures=1, sho patch 0183): the PSP's redrawn textures where laid out the same way (and its 2D
pictures); PSP meshes always get the PSP's own version of a texture laid out differently (see swap_textures).

Output: ONE of sound\SH_geo.pak (the disc's SH.ARC plus the props / rooms), SH_fixes_geo.pak or SH_psp_geo.pak
(sound_port.py's paks plus them): the one for the current PSP SOUNDS / PS2 BUG FIXES / PSP ROOMS settings (play.bat's
import rebuilds it when they change), in the 0153 pak format with header word 7 saying what it holds (1 props,
2 rooms, + 4 models, + 8 skeletons and animations, + 16 sky domes, + 32 textures), its changed files zlib-compressed like the disc's; ps2_iso.cpp picks it.

usage:
  python tools/psp/geo_port.py <ps2 game> <psp game> [-o <out .pak>] [--base <sound pak>] [--rooms] [--models]
        [--models-only] [--anims] [--sky] [--textures] [--only member ...] [-v]
        (without -o: only reports what it would add)
  python tools/psp/geo_port.py auto [<psp game>] [--force]   (psp_import.py / the launcher's Import PSP Files)
"""
import os, sys, struct, collections, time, zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import geo_compare as gc  # noqa: E402
import audio_audit as aa  # noqa: E402
import sound_port as sp  # noqa: E402  (sho patch 0153: the pak format)
from psp_source import find_ps2, find_psp, source_stamp, ROOT, _ini_get  # noqa: E402

RW_VER = 0x1C020065


def chunk(cid, payload, ver=RW_VER):
    return struct.pack("<3I", cid, len(payload), ver) + payload


class Node:
    """An RW chunk; children parsed for container chunks, raw payload otherwise."""
    CONTAINERS = {0x0B, 0x0A, 0x09, 0x03, 0x08, 0x07, 0x06}

    def __init__(self, cid, ver, data=b"", kids=None):
        self.cid, self.ver, self.data, self.kids = cid, ver, data, kids

    @classmethod
    def parse(cls, b, s, e):
        out = []
        for cid, cs, ce, ver in gc.chunks(b, s, e):
            if cid in cls.CONTAINERS and cid != 0x01:
                out.append(Node(cid, ver, kids=cls.parse(b, cs, ce)))
            else:
                out.append(Node(cid, ver, data=b[cs:ce]))
        return out

    def bytes(self):
        if self.kids is None:
            return chunk(self.cid, self.data, self.ver)
        return chunk(self.cid, b"".join(k.bytes() for k in self.kids), self.ver)

    def find(self, cid):
        return next((k for k in self.kids if k.cid == cid), None) if self.kids is not None else None


# ------------------------------------------------------------------------------------------------ PSP vertices

def psp_mesh_vertices(nat, nmeshes, lo, hi):
    """Full vertices [(pos, uv, rgba, normal)] per mesh of a PSP world sector (stride 36: uv f32x2, rgba, nrm f32x3, pos)."""
    b = nat
    s = 12
    if struct.unpack_from("<I", b, s)[0] != 0x0A:
        return None
    recs = [struct.unpack_from("<8I", b, s + 12 + 32 * i) for i in range(nmeshes)]
    data0 = s + 4
    out = []
    for r in recs:
        cnt, off = r[5], r[7]
        vs = []
        for k in range(cnt):
            o = data0 + off + 36 * k
            u, v = struct.unpack_from("<2f", b, o)
            rgba = b[o + 8:o + 12]
            n = struct.unpack_from("<3f", b, o + 12)
            p = struct.unpack_from("<3f", b, o + 24)
            vs.append((p, (u, v), rgba, n))
        if not all(lo[j] - 0.05 <= q[0][j] <= hi[j] + 0.05 for q in vs for j in range(3)):
            out.append(None)  # not the usual layout: leave this mesh alone
        else:
            out.append(vs)
    return out


# ------------------------------------------------------------------------------------------------ PS2 mesh writer

NOP, STMOD0, STCYCL = 0x00000000, 0x05000000, 0x01000104
FLUSH, MSCAL0, MSCNT = 0x11000000, 0x15000000, 0x17000000


def template_unpacks(nat_payload):
    """The unpack codes (cmd, imm) of a native mesh's first batch, and its batch size."""
    o = 16 + 8 + 16  # struct head, platform, mesh 0 size/flags, DMA tag
    codes = []
    while o + 4 <= len(nat_payload):
        c = struct.unpack_from("<I", nat_payload, o)[0]
        o += 4
        cmd, num = (c >> 24) & 0x7F, (c >> 16) & 0xFF
        if cmd & 0x60 == 0x60:
            vn, vl = (cmd >> 2) & 3, cmd & 3
            codes.append((cmd, c & 0xFFFF, vn, vl, num))
            o += ((num or 256) * (32 >> vl) * (vn + 1) + 31) // 32 * 4
        elif cmd in (0x14, 0x15, 0x17):
            break
    if not codes:
        return None, 0
    return [(c[0], c[1], c[2], c[3]) for c in codes], codes[0][4]


def attr_bytes(vn, vl, verts, w_value, colour):
    out = bytearray()
    for p, uv, rgba, n in verts:
        if (vn, vl) == (2, 0):
            out += struct.pack("<3f", *p)
        elif (vn, vl) == (3, 0):
            out += struct.pack("<4f", p[0], p[1], p[2], w_value)
        elif (vn, vl) == (1, 0):
            out += struct.pack("<2f", *uv)
        elif (vn, vl) == (3, 2):
            out += colour(rgba)
        elif (vn, vl) == (2, 2):
            out += bytes((max(-127, min(127, int(round(x * 127)))) & 0xFF) for x in n)
        else:
            raise ValueError("unknown attribute V%d-%d" % (vn + 1, 32 >> vl))
    while len(out) % 4:
        out += b"\0"
    return bytes(out)


def build_mesh(strip, unpacks, batch, w_value, colour):
    """PS2 native mesh record (size, flags, DMA chain) for one triangle strip."""
    words = []

    def align():
        while len(words) % 4:
            words.append(NOP)
    batches = []
    i = 0
    while True:
        batches.append(strip[i:i + batch])
        if i + batch >= len(strip):
            break
        i += batch - 2
    for bi, bv in enumerate(batches):
        for cmd, imm, vn, vl in unpacks:
            align()
            words += [NOP, STMOD0, STCYCL, (cmd << 24) | (len(bv) << 16) | imm]
            data = attr_bytes(vn, vl, bv, w_value, colour)
            words += list(struct.unpack("<%dI" % (len(data) // 4), data))
        align()
        last = bi == len(batches) - 1
        words += [0x04000000 | len(bv), MSCAL0 if bi == 0 else MSCNT] + ([FLUSH, FLUSH] if last else [NOP, NOP])
    qwc = len(words) // 4
    dma = struct.pack("<4I", 0x60000000 | qwc, 0, FLUSH, FLUSH) + struct.pack("<%dI" % len(words), *words)
    dma += b"\xe5" * 127
    return struct.pack("<2I", len(dma), 1) + dma


# ------------------------------------------------------------------------------------------------ strips

def tri_runs(vs, keep):
    """Runs of kept triangles of a strip, as strips that keep their winding."""
    runs, cur, start = [], None, None
    for i in range(len(vs) - 2):
        if keep(i):
            if cur is None:
                cur, start = [vs[i], vs[i + 1], vs[i + 2]], i
            else:
                cur.append(vs[i + 2])
        elif cur is not None:
            runs.append((start, cur))
            cur = None
    if cur is not None:
        runs.append((start, cur))
    return runs


def join_runs(runs):
    """One strip from several, joined by degenerate triangles; odd starts get a lead vertex to keep winding."""
    out = []
    for start, r in runs:
        if out:
            out += [out[-1], r[0]]
            if (len(out)) % 2 != start % 2:
                out.append(r[0])
        elif start % 2:
            out.append(r[0])
        out += r
    return out


# ------------------------------------------------------------------------------------------------ worlds

def world_sectors(node):
    """atomic sector nodes of a world node, in order."""
    out = []

    def walk(n):
        for k in n.kids:
            if k.cid == 0x09:
                out.append(k)
            elif k.cid == 0x0A:
                walk(k)
    walk(node)
    return out


def mat_names(world_node):
    ml = world_node.find(0x08)
    raw = ml.bytes()
    return gc.read_matlist(raw, 12, len(raw))


def new_material(template, tex):
    """A copy of the PS2 template material with another texture name."""
    m = Node.parse(template.bytes(), 0, len(template.bytes()))[0]
    t = m.find(0x06)
    if t is None:
        return None
    strs = [k for k in t.kids if k.cid == 0x02]
    name = tex.encode("latin-1") + b"\0"
    while len(name) % 4:
        name += b"\0"
    strs[0].data = name
    if len(strs) > 1:
        strs[1].data = b"\0\0\0\0"
    return m


def add_materials(world_node, names):
    """Append materials for these texture names (reusing PS2 ones of the same name); returns name -> index."""
    ml = world_node.find(0x08)
    st = ml.find(0x01)
    n = struct.unpack_from("<I", st.data)[0]
    idx = list(struct.unpack_from("<%di" % n, st.data, 4))
    have = [x.lower() for x in mat_names(world_node)]
    templ = next((k for k in ml.kids if k.cid == 0x07 and k.find(0x06) is not None), None)
    out = {}
    for t in names:
        if t.lower() in have:
            out[t] = have.index(t.lower())
            continue
        if t.startswith("(untextured ") and templ:
            m = Node.parse(templ.bytes(), 0, len(templ.bytes()))[0]
            m.kids = [k for k in m.kids if k.cid != 0x06]
            sd = bytearray(m.find(0x01).data)
            sd[4:8] = bytes.fromhex(t[12:20])
            struct.pack_into("<I", sd, 12, 0)  # not textured
            m.find(0x01).data = bytes(sd)
            ml.kids.append(m)
            idx.append(-1)
            out[t] = len(idx) - 1
            have.append(t.lower())
            continue
        m = new_material(templ, t) if templ else None
        if m is None:
            continue
        ml.kids.append(m)
        idx.append(-1)
        out[t] = len(idx) - 1
        have.append(t.lower())
    st.data = struct.pack("<I", len(idx)) + struct.pack("<%di" % len(idx), *idx)
    return out


def append_meshes(sector, meshes, unpacks, batch, w_value, colour):
    """meshes: [(material index, strip)]. Adds them to the sector's binmesh + native data + counts + bounds."""
    st = sector.find(0x01)
    ext = sector.find(0x03)
    bm = ext.find(0x50E)
    nat = ext.find(0x510)
    flags, n, total = struct.unpack_from("<3I", bm.data)
    recs = bm.data[12:]
    nat_inner = Node.parse(nat.data, 0, len(nat.data))[0]  # struct chunk holding platform + meshes
    body = bytearray(nat_inner.data)
    tris = verts = 0
    for mat, strip in meshes:
        recs += struct.pack("<2I", len(strip), mat)
        total += len(strip)
        n += 1
        body += build_mesh(strip, unpacks, batch, w_value, colour)
        tris += len(strip) - 2
        verts += len(strip)
    bm.data = struct.pack("<3I", flags, n, total) + recs
    nat_inner.data = bytes(body)
    nat.data = nat_inner.bytes()
    f = list(struct.unpack_from("<3i6f2i", st.data))
    f[1] += tris
    f[2] += verts
    for p in (q[0] for _, s in meshes for q in s):
        for j in range(3):
            f[3 + j] = min(f[3 + j], p[j])
            f[6 + j] = max(f[6 + j], p[j])
    st.data = struct.pack("<3i6f2i", *f) + st.data[44:]
    return tris, verts


def fix_world_header(world_node, tris, verts):
    st = world_node.find(0x01)
    f = list(struct.unpack_from("<i3f6I6f", st.data))
    f[4] += tris
    f[5] += verts
    lo = [1e30] * 3
    hi = [-1e30] * 3
    for s in world_sectors(world_node):
        g = struct.unpack_from("<3i6f", s.find(0x01).data)
        for j in range(3):
            lo[j] = min(lo[j], g[3 + j], g[6 + j])
            hi[j] = max(hi[j], g[3 + j], g[6 + j])
    f[10:13] = hi
    f[13:16] = lo
    st.data = struct.pack("<i3f6I6f", *f) + st.data[64:]


def sector_for(world_node, p):
    best, bd = None, 1e30
    for s in world_sectors(world_node):
        g = struct.unpack_from("<3i6f", s.find(0x01).data)
        lo = [min(g[3 + j], g[6 + j]) for j in range(3)]
        hi = [max(g[3 + j], g[6 + j]) for j in range(3)]
        d = sum(max(lo[j] - p[j], 0, p[j] - hi[j]) for j in range(3))
        if d < bd and s.find(0x03) is not None and s.find(0x03).find(0x510) is not None:
            best, bd = s, d
    return best


# ------------------------------------------------------------------------------------------------ one zone

def psp_props(psp_world_bytes, ps2_shape, ps2_points):
    """PSP prop triangles: {texture: [runs]} for groups that geo_compare reports as SHAPES ONLY ON PSP."""
    b = psp_world_bytes
    root = list(gc.chunks(b))[0]
    mats = None
    ml = gc.child(b, root[1], root[2], 0x08)
    mats = gc.read_matlist(b, ml[1], ml[2]) if ml else []
    sectors = []

    def walk(s, e):
        for c in gc.chunks(b, s, e):
            if c[0] == 0x0A:
                walk(c[1], c[2])
            elif c[0] == 0x09:
                sectors.append(c)
    walk(root[1], root[2])
    meshes = []  # (texture, verts)
    for c in sectors:
        sst = gc.child(b, c[1], c[2], 0x01)
        hdr = struct.unpack_from("<3i6f", b, sst[1])
        lo = [min(hdr[3 + j], hdr[6 + j]) for j in range(3)]
        hi = [max(hdr[3 + j], hdr[6 + j]) for j in range(3)]
        ext = gc.child(b, c[1], c[2], 0x03)
        nat = gc.child(b, ext[1], ext[2], 0x510) if ext else None
        if not nat:
            continue
        flags, ms = gc.read_binmesh(b, ext[1], ext[2])
        vv = psp_mesh_vertices(b[nat[1]:nat[2]], len(ms), lo, hi)
        if vv is None:
            continue
        for (mat, cnt), vs in zip(ms, vv):
            if vs:
                meshes.append((mats[mat] if mat < len(mats) else "?", vs))
    pts = {}
    for t, vs in meshes:
        for q in vs:
            pts[(round(q[0][0], 3), round(q[0][1], 3), round(q[0][2], 3))] = t
    groups = [c for c in gc.leftovers(pts, ps2_shape) or [] if gc.big(c)]
    groups = [c for c in groups if not gc.rebuilt_on_ps2(c, ps2_points, pts)]  # only props the PS2 dropped
    grid = gc.TriGrid(ps2_shape)
    inside = set()
    for n, lo, hi, tex in groups:
        for p in pts:
            if all(lo[j] - 1e-3 <= p[j] <= hi[j] + 1e-3 for j in range(3)) and not grid.near(p, gc.TOL):
                inside.add(p)
    key = lambda q: (round(q[0][0], 3), round(q[0][1], 3), round(q[0][2], 3))
    out = collections.defaultdict(list)
    for t, vs in meshes:
        def keep(i, vs=vs):
            a, b_, c = vs[i], vs[i + 1], vs[i + 2]
            if key(a) == key(b_) or key(b_) == key(c) or key(a) == key(c):
                return False
            return key(a) in inside and key(b_) in inside and key(c) in inside
        runs = gc_runs = tri_runs(vs, keep)
        if gc_runs:
            out[t] += runs
    return out, groups


def zone_props(name, ps2_data, psp_data):
    """The PSP-only props of a zone: [(ps2 guid, {texture: runs}, groups)] per level mesh, and the two Members."""
    a, b = gc.Member(name, ps2_data), gc.Member(name, psp_data)
    out = []
    if not (a.studio and b.studio):
        return out, a, b
    pairs, _, _ = gc.match_assets(a, b)
    for ga, gb in pairs:
        x, y = a.assets[ga], b.assets[gb]
        if "world" not in x or "world" not in y or not x["world"]["shape"]:
            continue
        if all(v == "(collision)" for v in x["world"]["points"].values()):
            continue
        pp = psp_payload(psp_data, gb)
        props, groups = psp_props(pp[1], x["world"]["shape"], x["world"]["points"])
        if props:
            out.append((ga, props, groups))
    return out, a, b


def port_zone(name, ps2_data, psp_data, log, rename=None, found=None):
    """New PS2 zone bytes (or None) and the set of PSP texture names the props use. rename(psp texture) gives the
    texture name the PS2 material gets (None: leave that texture's triangles out); found: zone_props() result."""
    rename = rename or (lambda t: t)
    found, a, b = found if found is not None else zone_props(name, ps2_data, psp_data)
    # PS2 asset payloads to rewrite: guid -> new payload
    new_payloads = {}
    textures = set()
    for ga, props, groups in found:
        x = a.assets[ga]
        props = {t: r for t, r in props.items() if rename(t)}
        if not props:
            continue
        # the main mesh (white light, like the PS2's) and its dark 2nd copy (PSP baked colours)
        targets = [(ga, False)]
        twin = next((g for g in a.order if g != ga and a.assets[g]["type"] == "rwID_WORLD"
                     and gc.short_path(a.assets[g]) == gc.short_path(x)), None)
        if twin:
            targets.append((twin, True))
        for g, dark in targets:
            hdr, rwb = psp_payload(ps2_data, g)
            world = Node.parse(rwb, 0, len(rwb))[0]
            secs = world_sectors(world)
            nat0 = secs[0].find(0x03).find(0x510) if secs and secs[0].find(0x03) else None
            if nat0 is None:
                continue
            unpacks, batch = template_unpacks(nat0.data)
            if not unpacks:
                continue
            w_value = 0.0
            if dark:
                colour = lambda rgba: bytes(rgba)
                matmap = {t: 0 for t in props}  # the dark copy draws everything with its one material
            else:
                colour = lambda rgba: b"\xff\xff\xff\xff"
                got = add_materials(world, sorted({rename(t) for t in props}))
                matmap = {t: got[rename(t)] for t in props if rename(t) in got}
            per_sector = collections.defaultdict(list)
            for t, runs in props.items():
                if t not in matmap:
                    continue
                for run in runs:
                    c = run[1][len(run[1]) // 2][0]
                    per_sector[id(sector_for(world, c))].append((t, run))
            T = V = 0
            for s in secs:
                lst = per_sector.get(id(s))
                if not lst:
                    continue
                bytex = collections.defaultdict(list)
                for t, run in lst:
                    bytex[t].append(run)
                meshes = [(matmap[t], join_runs(r)) for t, r in sorted(bytex.items())]
                tt, vv = append_meshes(s, meshes, unpacks, batch, w_value, colour)
                T += tt
                V += vv
            fix_world_header(world, T, V)
            new_payloads[g] = hdr + world.bytes()
        textures |= set(props)
        log("  %s: %s %d props, %d textures (%s)" % (name, gc.short_path(x), len(groups), len(props),
                                                     ", ".join(sorted(props)[:8])))
    if not new_payloads:
        return None, textures
    return rebuild_stream(ps2_data, new_payloads), textures


# ------------------------------------------------------------------------------------------------ whole rooms

def psp_world_meshes(rwb):
    """[(texture name, vertices of one strip)] of every mesh of a PSP world, and the count of meshes not read."""
    w = Node.parse(rwb, 0, len(rwb))[0]
    raw = w.find(0x08).bytes()
    mats = gc.read_matlist(raw, 12, len(raw))
    # untextured materials by their colour: "(untextured 666666ff)"
    st = w.find(0x08).find(0x01)
    idx = struct.unpack_from("<%di" % struct.unpack_from("<I", st.data)[0], st.data, 4)
    own = [k for k in w.find(0x08).kids if k.cid == 0x07]
    full = []
    for i in idx:
        full.append(own[len(full) if i < 0 else i] if (len(full) if i < 0 else i) < len(own) else None)
    for i, m in enumerate(full[:len(mats)]):
        if m is not None and m.find(0x06) is None:
            mats[i] = "(untextured %s)" % m.find(0x01).data[4:8].hex()
    out, bad = [], 0
    for s in world_sectors(w):
        ext = s.find(0x03)
        if ext is None or ext.find(0x510) is None:
            continue
        g = struct.unpack_from("<3i6f", s.find(0x01).data)
        lo = [min(g[3 + j], g[6 + j]) for j in range(3)]
        hi = [max(g[3 + j], g[6 + j]) for j in range(3)]
        bm = ext.find(0x50E).data
        n = struct.unpack_from("<I", bm, 4)[0]
        ms = [struct.unpack_from("<2I", bm, 12 + 8 * i) for i in range(n)]
        vv = psp_mesh_vertices(ext.find(0x510).data, n, lo, hi)
        if vv is None:
            bad += n
            continue
        for (cnt, mat), vs in zip(ms, vv):
            if vs is None:
                bad += 1
            elif len(vs) >= 3:
                out.append((mats[mat] if mat < len(mats) else "?", vs))
    return out, bad


def clear_sector(sector):
    """Drops every mesh of a PS2 native world sector (binmesh, DMA data, counts)."""
    st, ext = sector.find(0x01), sector.find(0x03)
    bm, nat = ext.find(0x50E), ext.find(0x510)
    flags = struct.unpack_from("<I", bm.data)[0]
    bm.data = struct.pack("<3I", flags, 0, 0)
    inner = Node.parse(nat.data, 0, len(nat.data))[0]
    inner.data = inner.data[:4]  # the platform word
    nat.data = inner.bytes()
    f = list(struct.unpack_from("<3i6f2i", st.data))
    f[1] = f[2] = 0
    st.data = struct.pack("<3i6f2i", *f) + st.data[44:]


def sector_box(s):
    g = struct.unpack_from("<3i6f", s.find(0x01).data)
    return [min(g[3 + j], g[6 + j]) for j in range(3)], [max(g[3 + j], g[6 + j]) for j in range(3)]


def nearest(boxes, p):
    best, bd = 0, 1e30
    for i, (lo, hi) in enumerate(boxes):
        d = sum(max(lo[j] - p[j], 0, p[j] - hi[j]) for j in range(3))
        if d < bd:
            best, bd = i, d
    return best


def room_world(ps2_rwb, meshes, rename, dark):
    """The PS2 world (RW bytes) with its level mesh replaced by the PSP's: PS2 sectors, header, plugins and
    materials kept; every PSP triangle goes to the sector holding its centre (strips split there, winding kept)."""
    world = Node.parse(ps2_rwb, 0, len(ps2_rwb))[0]
    secs = [s for s in world_sectors(world) if s.find(0x03) is not None and s.find(0x03).find(0x510) is not None]
    if not secs:
        return None, 0, 0
    tmpl = next((s.find(0x03).find(0x510).data for s in secs if template_unpacks(s.find(0x03).find(0x510).data)[0]),
                None)
    if tmpl is None:
        return None, 0, 0
    unpacks, batch = template_unpacks(tmpl)
    meshes = [(t, vs) for t, vs in meshes if rename(t)]
    if dark:
        colour = lambda rgba: bytes(rgba)
        matmap = {t: 0 for t, _ in meshes}
    else:
        colour = lambda rgba: b"\xff\xff\xff\xff"
        got = add_materials(world, sorted({rename(t) for t, _ in meshes}))
        matmap = {t: got[rename(t)] for t, _ in meshes if rename(t) in got}
    old_t = sum(struct.unpack_from("<3i", s.find(0x01).data)[1] for s in world_sectors(world))
    old_v = sum(struct.unpack_from("<3i", s.find(0x01).data)[2] for s in world_sectors(world))
    for s in secs:
        clear_sector(s)
    boxes = [sector_box(s) for s in secs]
    per = collections.defaultdict(lambda: collections.defaultdict(list))
    key = lambda q: (round(q[0][0], 4), round(q[0][1], 4), round(q[0][2], 4))
    for t, vs in meshes:
        if t not in matmap:
            continue
        where = []
        for i in range(len(vs) - 2):
            a, b_, c = vs[i], vs[i + 1], vs[i + 2]
            if key(a) == key(b_) or key(b_) == key(c) or key(a) == key(c):
                where.append(-1)
                continue
            where.append(nearest(boxes, [(a[0][j] + b_[0][j] + c[0][j]) / 3 for j in range(3)]))
        # degenerate triangles (the PSP's own strip joins) go with their neighbours, so a strip that stays in one
        # sector is kept as the PSP has it
        real = [w for w in where if w >= 0]
        if not real:
            continue
        last = real[0]
        for i, w in enumerate(where):
            if w < 0:
                where[i] = last
            else:
                last = w
        for k in set(where):
            runs = tri_runs(vs, lambda i, k=k: where[i] == k)
            if runs:
                per[k][matmap[t]] += runs
    T = V = 0
    for k, bymat in per.items():
        ms = [(m, join_runs(r)) for m, r in sorted(bymat.items())]
        tt, vv = append_meshes(secs[k], ms, unpacks, batch, 0.0, colour)
        T += tt
        V += vv
    st = world.find(0x01)
    f = list(struct.unpack_from("<i3f6I6f", st.data))
    f[4] = max(0, f[4] - old_t)
    f[5] = max(0, f[5] - old_v)
    st.data = struct.pack("<i3f6I6f", *f) + st.data[64:]
    fix_world_header(world, T, V)
    return world.bytes(), T, V


def room_level_worlds(name, ps2_data, psp_data):
    """[(ps2 guid, ps2 twin guid or None, psp guid)] of the paired level meshes (not collision) and the Members."""
    a, b = gc.Member(name, ps2_data), gc.Member(name, psp_data)
    out = []
    if not (a.studio and b.studio):
        return out, a, b
    pairs, _, _ = gc.match_assets(a, b)
    for ga, gb in pairs:
        x, y = a.assets[ga], b.assets[gb]
        if "world" not in x or "world" not in y or not x["world"]["shape"]:
            continue
        if all(v == "(collision)" for v in x["world"]["points"].values()):
            continue
        twin = next((g for g in a.order if g != ga and a.assets[g]["type"] == "rwID_WORLD"
                     and gc.short_path(a.assets[g]) == gc.short_path(x)), None)
        out.append((ga, twin, gb))
    return out, a, b


def room_textures(name, ps2_data, psp_data):
    found, a, b = room_level_worlds(name, ps2_data, psp_data)
    tex = set()
    for ga, twin, gb in found:
        ms, _ = psp_world_meshes(psp_payload(psp_data, gb)[1])
        tex |= {t for t, _ in ms}
    return tex, found


def room_zone(name, ps2_data, psp_data, log, rename=None, found=None):
    """New PS2 zone bytes with the PSP's level meshes (PSP ROOMS), or None; and the PSP texture names used."""
    rename = rename or (lambda t: t)
    if found is None:
        found, _, _ = room_level_worlds(name, ps2_data, psp_data)
    new_payloads, used = {}, set()
    for ga, twin, gb in found:
        ms, bad = psp_world_meshes(psp_payload(psp_data, gb)[1])
        if not ms:
            continue
        if bad:
            log("  %s: %d PSP meshes not readable, left out" % (name, bad))
        for g, dark in ((ga, False), (twin, True)):
            if g is None:
                continue
            hdr, rwb = psp_payload(ps2_data, g)
            nb, T, V = room_world(rwb, ms, rename, dark)
            if nb is None:
                continue
            new_payloads[g] = hdr + nb
            if not dark:
                log("  %s: level mesh %s -> PSP's, %d triangles" % (name, g[:9], T))
        used |= {t for t, _ in ms if rename(t)}
    if not new_payloads:
        return None, used
    return rebuild_stream(ps2_data, new_payloads), used


def psp_payload(data, guid):
    """(asset header incl. the 8 bytes before the RW data, RW data) of a stream's asset."""
    for cid, s, e, v in gc.chunks(data):
        if cid != 0x716:
            continue
        p = data[s:e]
        an, g, typ, path, off = gc.asset_header(p)
        if g == guid:
            return p[:off], p[off:]
    raise KeyError(guid)


def rebuild_stream(data, new_payloads):
    out = bytearray()
    for cid, s, e, v in gc.chunks(data):
        p = data[s:e]
        if cid == 0x716:
            an, g, typ, path, off = gc.asset_header(p)
            if g in new_payloads:
                np_ = bytearray(new_payloads[g])
                struct.pack_into("<I", np_, off - 4, len(np_) - off)  # size of the RW data
                p = bytes(np_)
        out += struct.pack("<3I", cid, len(p), v) + p
    return bytes(out)



# ------------------------------------------------------------------------------------------------ textures
# Both versions use 4/8-bit palette textures. A PS2 native texture ("PS2\0", RW 3.7 newstyle raster) holds a GIF
# transfer of its pixels (indices swizzled the way librw's swizzleRaster does, SWIZZLED4/8) and of its palette
# (alpha 0-128, 8-bit palettes in CSM1 order). Its header (TEX0, buffer layout, sizes) only depends on width, height
# and depth, so a converted PSP texture reuses the header of a PS2 texture of the same size. PSP textures: palette
# at +0xAC of the raster struct, then the pixels in 16-byte x 8-row blocks. Both decoders were checked against each
# other on 261 textures both versions share (identical indices and colours).

def txd_textures(d):
    """[(name, start, end)] of the native textures (0x15) in a plain TXD (PS2 or PSP)."""
    out = []
    if len(d) < 12 or struct.unpack_from("<I", d, 0)[0] != 0x16:
        return out
    for cid, s, e, v in gc.chunks(d, 12, 12 + struct.unpack_from("<I", d, 4)[0]):
        if cid != 0x15:
            continue
        name = None
        for c2, s2, e2, v2 in gc.chunks(d, s, e):
            if c2 == 0x02 and name is None:
                name = d[s2:e2].split(b"\0")[0].decode("latin-1")
            elif c2 == 0x01 and e2 - s2 > 0x90 and name is None and d[s2 + 0x64:s2 + 0x68] == b"\x0a\0\0\0":
                name = d[s2 + 0x6C:s2 + 0x8C].split(b"\0")[0].decode("latin-1")
        if name:
            out.append((name, s - 12, e))
    return out


def ps2_raster(d, s, e):
    """Fields of a PS2 native texture chunk d[s:e] (its 0x40-byte raster header), its pixel and palette blobs."""
    ch = list(gc.chunks(d, s + 12, e))
    if len(ch) < 4 or d[ch[0][1]:ch[0][1] + 4] != b"PS2\0":
        return None
    rs = ch[3]
    sub = list(gc.chunks(d, rs[1], rs[2]))
    if len(sub) < 2 or sub[0][2] - sub[0][1] != 64:
        return None
    f = struct.unpack_from("<3iHhQIIQQIIII", d, sub[0][1])
    keys = "w h depth fmt ver tex0 paloff tex1low miptbp1 miptbp2 pixsize palsize totsize mipval".split()
    r = dict(zip(keys, f))
    po = sub[1][1]
    r["pix_at"] = po - s
    r["pal_at"] = po + r["pixsize"] - s
    r["pix"] = d[po:po + r["pixsize"]]
    r["pal"] = d[po + r["pixsize"]:po + r["pixsize"] + r["palsize"]]
    return r


def _swz(x, y, logw):
    """librw ps2raster.cpp swizzle()."""
    X = lambda n: (x >> n) & 1
    Y = lambda n: (y >> n) & 1
    x ^= (Y(1) ^ Y(2)) << 2
    nx = (x & 7) | ((x >> 1) & ~7)
    ny = (y & 1) | ((y >> 1) & ~1)
    return (Y(1) | X(3) << 1) | nx << 2 | ny << (logw - 1 + 2)


def ps2_index_order(w, h, depth):
    """For each pixel (y*w+x), where its index sits in the PS2 transfer (librw swizzleRaster)."""
    logw = (w - 1).bit_length()
    mask = (1 << (logw + 2)) - 1
    W, H = max(w, 32 if depth == 4 else 16), max(h, 4)
    order = []
    for y in range(h):
        y0 = y & ~3
        for x in range(w):
            order.append((y0 << logw) + (_swz(x, y, logw) & mask))
    return order, W, H


def _get(buf, i, depth):
    return buf[i] if depth == 8 else (buf[i >> 1] >> 4 if i & 1 else buf[i >> 1] & 15)


def _put(buf, i, v, depth):
    if depth == 8:
        buf[i] = v
    else:
        j = i >> 1
        buf[j] = (buf[j] & 0x0F) | (v << 4) if i & 1 else (buf[j] & 0xF0) | v


def psp_texture(d, s, e):
    """A PSP native texture: name, w, h, depth, palette [(r,g,b,a)], linear indices, filter/addressing."""
    ch = list(gc.chunks(d, s + 12, e))
    if not ch or ch[0][0] != 0x01:
        return None
    b = d[ch[0][1]:ch[0][2]]
    if len(b) < 0xAC or b[0x64:0x68] != b"\x0a\0\0\0":
        return None
    w, h = struct.unpack_from("<2H", b, 4)
    dep = b[8]
    if dep not in (4, 8):
        return None
    n = 16 if dep == 4 else 256
    pal = [tuple(b[0xAC + 4 * i:0xAC + 4 * i + 4]) for i in range(n)]
    px = b[0xAC + 4 * n:]
    rowb = w * dep // 8
    if rowb < 16 or h % 8 or len(px) < rowb * h:
        return None
    lin = bytearray(rowb * h)
    src = 0
    for by in range(0, h, 8):
        for bx in range(rowb // 16):
            for yy in range(8):
                o = (by + yy) * rowb + bx * 16
                lin[o:o + 16] = px[src:src + 16]
                src += 16
    idx = [_get(lin, i, dep) for i in range(w * h)]
    return dict(name=b[0x6C:0x8C].split(b"\0")[0].decode("latin-1"), w=w, h=h, depth=dep, pal=pal, idx=idx,
                fa=struct.unpack_from("<I", b, 0x68)[0])


def ps2_texture_chunk(t, name, template):
    """PS2 native texture chunk (bytes) for PSP texture t, built on a PS2 texture (bytes, raster fields) of the same
    width, height and depth."""
    tb, r = template
    w, h, dep = t["w"], t["h"], t["depth"]
    order, W, H = ps2_index_order(w, h, dep)
    img = bytearray(r["pix"][80:])
    for i, v in enumerate(t["idx"]):
        _put(img, order[i], v, dep)
    n = len(t["pal"])
    cols = [(c[0], c[1], c[2], c[3] * 128 // 255) for c in t["pal"]]
    if n == 256:
        cols = [cols[i ^ 0x18] if (i & 0x18) in (0x08, 0x10) else cols[i] for i in range(256)]
    pal = bytearray(r["pal"])
    pal[80:80 + 4 * n] = b"".join(bytes(c) for c in cols)
    ch = list(gc.chunks(tb, 12, len(tb)))
    rs, ext = ch[3], (ch[4] if len(ch) > 4 else None)
    raster = bytearray(tb[rs[1] - 12:rs[2]])
    base = rs[1] - 12
    raster[r["pix_at"] + 80 - base:r["pix_at"] + 80 - base + len(img)] = img
    raster[r["pal_at"] - base:r["pal_at"] - base + len(pal)] = pal
    nm = name.encode("latin-1")[:31] + b"\0"
    nm += b"\0" * (-len(nm) % 4)
    body = chunk(0x01, b"PS2\0" + struct.pack("<I", t["fa"])) + chunk(0x02, nm) + chunk(0x02, b"\0\0\0\0") + \
        bytes(raster) + (tb[ext[1] - 12:ext[2]] if ext else chunk(0x03, b""))
    return chunk(0x15, body)


def txd_add(d, chunks_):
    """A TXD with these native texture chunks added (before its extension)."""
    if not chunks_:
        return d
    sub = list(gc.chunks(d, 12, 12 + struct.unpack_from("<I", d, 4)[0]))
    st = sub[0]
    count, dev = struct.unpack_from("<2H", d, st[1])
    head = chunk(0x01, struct.pack("<2H", count + len(chunks_), dev) + d[st[1] + 4:st[2]], st[3])
    tex = b"".join(d[c[1] - 12:c[2]] for c in sub[1:] if c[0] == 0x15)
    rest = b"".join(d[c[1] - 12:c[2]] for c in sub[1:] if c[0] != 0x15)
    return chunk(0x16, head + tex + b"".join(chunks_) + rest, struct.unpack_from("<I", d, 8)[0])


class TexLib:
    """Every native texture in one version's TXD members: lower name -> (member, start, end); for PS2 also
    templates by (w, h, depth)."""

    def __init__(self, members, ps2):
        self.members = members
        self.by_name = {}
        self.templates = {}
        for m in sorted(n for n in members if n.endswith(".txd")):
            try:
                d = members[m]()
            except Exception:
                continue
            for name, s, e in txd_textures(d):
                self.by_name.setdefault(name.lower(), (m, s, e, name))
                if ps2:
                    r = ps2_raster(d, s, e)
                    if r and r["ver"] == 2 and r["mipval"] == 0 and r["fmt"] in (0x4504, 0x2504):
                        self.templates.setdefault((r["w"], r["h"], r["depth"]), (m, s, e))

    def chunk(self, key):
        m, s, e = self.by_name[key][:3]
        return self.members[m]()[s:e]

    def template(self, w, h, depth):
        k = self.templates.get((w, h, depth))
        if not k:
            return None
        tb = self.members[k[0]]()[k[1]:k[2]]
        return tb, ps2_raster(tb, 0, len(tb))


def ps2_names_for(t):
    t = t.lower()
    return [t, t + "_ps2", "ps2_" + t, "ps_2_" + t, t + "_ps2b"]


def zone_txds(zone, members):
    """The PS2 TXD members a zone loads: <zone>.txd and every <other>-<zone>.txd."""
    z = zone.lower()
    return sorted(m for m in members if m == z + ".txd" or (m.endswith("-" + z + ".txd")))


def zone_own_textures(psp_data):
    """port 3309: {lower name: (txd bytes, start, end, name)} of the texture dictionaries a PSP zone file holds
    itself (rwID_TEXDICTIONARY assets). Some PSP zones keep their level textures there and have no <zone>.txd
    (IntroRoad: the road, rocks, signs, truck, big trees), so TexLib, which reads the .txd members only, never saw
    them and PSP ROOMS / GEOMETRY left their triangles out."""
    out = {}
    if not psp_data:
        return out
    for cid, s, e, v in gc.chunks(psp_data):
        if cid != 0x716:
            continue
        p = psp_data[s:e]
        try:
            an, g, typ, path, off = gc.asset_header(p)
        except struct.error:
            continue
        if typ != "rwID_TEXDICTIONARY":
            continue
        txd = p[off:]
        for name, ts, te in txd_textures(txd):
            out.setdefault(name.lower(), (txd, ts, te, name))
    return out


def resolve_textures(zone, textures, ps2_members, ps2_lib, psp_lib, log, exact=False, psp_data=None):
    """For each PSP prop texture: the name the PS2 material uses, and the texture chunks to add to the zone's TXDs.
    exact (PSP ROOMS): only a PS2 texture of the very same name stands in for the PSP's (no _PS2 remakes, which
    fit the PS2's own meshes). psp_data (port 3309): the PSP zone file, whose own texture dictionary is looked in
    first for a PSP texture (as geo_models.py does for models). Returns (rename dict, {txd member: [chunks]},
    notes)."""
    own = zone_own_textures(psp_data)
    txds = zone_txds(zone, ps2_members)
    have = {}
    for m in txds:
        have[m] = {n.lower(): n for n, s, e in txd_textures(ps2_members[m]())}
    in_zone = {}
    for m in txds:
        in_zone.update(have[m])
    rename, add, notes = {}, collections.defaultdict(list), collections.Counter()
    for t in sorted(textures):
        if t.startswith("(untextured "):
            rename[t] = t  # add_materials makes an untextured material of that colour
            continue
        cands = [t.lower()] if exact else ps2_names_for(t)
        hit = next((c for c in cands if c in in_zone), None)
        if hit:
            rename[t] = in_zone[hit]
            notes["PS2's own texture, already in the room"] += 1
            continue
        hit = next((c for c in cands if c in ps2_lib.by_name), None)
        if hit:
            ch = ps2_lib.chunk(hit)
            name = ps2_lib.by_name[hit][3]
            notes["PS2's own texture, copied in"] += 1
        else:
            src = own.get(t.lower())  # port 3309: the zone's own first
            if src:
                pt = psp_texture(src[0], src[1], src[2])
            else:
                src = psp_lib.by_name.get(t.lower())
                pt = psp_texture(psp_lib.members[src[0]](), src[1], src[2]) if src else None
            if pt is None:
                log("  %s: texture %s not found in the PSP files, its triangles left out" % (zone, t))
                notes["texture missing, left out"] += 1
                continue
            tmpl = ps2_lib.template(pt["w"], pt["h"], pt["depth"])
            if tmpl is None and pt["depth"] == 4:
                tmpl = ps2_lib.template(pt["w"], pt["h"], 8)
                if tmpl:
                    pt = dict(pt, depth=8, pal=pt["pal"] + [(0, 0, 0, 0)] * 240)
            if tmpl is None:
                log("  %s: no PS2 texture of size %dx%d %d-bit to build %s on, its triangles left out"
                    % (zone, pt["w"], pt["h"], pt["depth"], t))
                notes["no PS2 texture layout of that size, left out"] += 1
                continue
            name = src[3]
            ch = ps2_texture_chunk(pt, name, tmpl)
            notes["converted from the PSP"] += 1
        rename[t] = name
        for m in txds:
            if name.lower() not in have[m]:
                add[m].append(ch)
    return rename, add, {k: v for k, v in notes.items() if v}


# ------------------------------------------------------------------------------------------------ textures (0183)
# sho patch 0183: PSP TEXTURES (psp_textures=1, content + 32). tex_compare.py over both discs: of ~40,000 PS2 textures
# 17,773 have the very same picture on the PSP; ~1,450 differ (719 smaller on the PSP, 25 bigger, 349 the same size
# but redrawn, 360 nearly the same). Many redrawn ones are laid out differently (Travis_Face, Filing_Cabinet: the PSP's
# own meshes map them differently), so on a PS2 mesh they'd come out scrambled. So:
#  - PSP TEXTURES gives a PS2 texture the PSP's same-named one (same file) when its picture is laid out the same way
#    (layout_match: their 16x16 brightness maps correlate >= 0.8) or it's a 2D picture (inventory icons, puzzle close-
#    ups: globalstream, icon_*, sho_*) that still correlates >= 0.5, and leaves pictures that are only rounding apart (diff < 2) alone;
#  - a PSP mesh (PSP MODELS / ANIMATIONS, PSP ROOMS) always gets the PSP's version of a texture laid out differently,
#    with or without PSP TEXTURES (before 0183 it kept the PS2's: e.g. Travis's PSP face wore the PS2 face picture).
# The PS2's own remakes (name_PS2 ...) belong to its own meshes and aren't touched. A PSP texture is built at its own
# size where a PS2 texture layout of that size exists, else scaled to the PS2 texture's size.

LAYOUT_MIN = 0.8
LAYOUT_2D_MIN = 0.5  # a 2D picture still has to look like the PS2's (sho_il_light_over: PS2 red lamp, PSP grey disc)


def ps2_decode(d, s, e):
    """A PS2 native texture d[s:e] as w, h, depth, idx, pal [(r,g,b,a 0-255)], fa, or None (not 4/8-bit)."""
    r = ps2_raster(d, s, e)
    if not r or r["fmt"] not in (0x4504, 0x2504) or r["depth"] not in (4, 8):
        return None
    w, h, dep = r["w"], r["h"], r["depth"]
    order, W, H = ps2_index_order(w, h, dep)
    img = r["pix"][80:]
    if len(img) * 8 < max(order) * dep + dep:
        return None
    idx = [_get(img, order[i], dep) for i in range(w * h)]
    n = 16 if dep == 4 else 256
    raw = r["pal"][80:80 + 4 * n]
    cols = [tuple(raw[4 * i:4 * i + 4]) for i in range(n)]
    if n == 256:
        cols = [cols[i ^ 0x18] if (i & 0x18) in (0x08, 0x10) else cols[i] for i in range(256)]
    cols = [(c[0], c[1], c[2], min(255, c[3] * 255 // 128)) if len(c) == 4 else (0, 0, 0, 0) for c in cols]
    ch = list(gc.chunks(d, s + 12, e))
    fa = struct.unpack_from("<I", d, ch[0][1] + 4)[0]
    return dict(w=w, h=h, depth=dep, idx=idx, pal=cols, fa=fa, mip=r["mipval"], r=r)


def _rgba(t):
    pal = t["pal"]
    return [pal[i] if i < len(pal) else (0, 0, 0, 0) for i in t["idx"]]


def _scale_idx(t, W, H):
    w, h, idx = t["w"], t["h"], t["idx"]
    return [idx[(y * h // H) * w + (x * w // W)] for y in range(H) for x in range(W)]


def picture_diff(a, b):
    """Mean difference (0-255 per channel) of two decoded textures, the smaller scaled up to the bigger."""
    W, H = max(a["w"], b["w"]), max(a["h"], b["h"])
    pa = [a["pal"][i] if i < len(a["pal"]) else (0, 0, 0, 0) for i in _scale_idx(a, W, H)]
    pb = [b["pal"][i] if i < len(b["pal"]) else (0, 0, 0, 0) for i in _scale_idx(b, W, H)]
    t = 0
    for p, q in zip(pa, pb):
        t += abs(p[0] - q[0]) + abs(p[1] - q[1]) + abs(p[2] - q[2]) + abs(p[3] - q[3]) // 2
    return t / (3.5 * max(1, len(pa)))


def _luma16(t):
    w, h = t["w"], t["h"]
    px = _rgba(t)
    acc = [0.0] * 256
    cnt = [0] * 256
    for y in range(h):
        gy = y * 16 // h
        row = px[y * w:(y + 1) * w]
        for x, p in enumerate(row):
            k = gy * 16 + x * 16 // w
            acc[k] += (0.3 * p[0] + 0.59 * p[1] + 0.11 * p[2]) * p[3] / 255.0
            cnt[k] += 1
    return [a / c if c else 0.0 for a, c in zip(acc, cnt)]


def layout_match(a, b):
    """Correlation (-1 .. 1) of the two pictures' 16x16 brightness maps: ~1 = laid out the same way."""
    A, B = _luma16(a), _luma16(b)
    ma, mb = sum(A) / 256.0, sum(B) / 256.0
    A = [x - ma for x in A]
    B = [x - mb for x in B]
    sab = sum(x * y for x, y in zip(A, B))
    saa, sbb = sum(x * x for x in A), sum(y * y for y in B)
    if saa < 1e-6 or sbb < 1e-6:
        return 1.0 if saa < 1e-6 and sbb < 1e-6 else 0.0  # one plain colour: the layout doesn't matter / does
    return sab / (saa * sbb) ** 0.5


def _to16(t):
    """An 8-bit texture as a 4-bit one: its 16 most used colours, every pixel the nearest of them."""
    use = collections.Counter(t["idx"])
    keep = [i for i, n in use.most_common(16)]
    cols = [t["pal"][i] for i in keep] + [(0, 0, 0, 0)] * (16 - len(keep))
    near = {}
    for i in use:
        c = t["pal"][i]
        near[i] = min(range(len(keep)), key=lambda j: sum((c[k] - cols[j][k]) ** 2 for k in range(4)))
    return dict(t, depth=4, pal=cols, idx=[near[i] for i in t["idx"]])


def ps2_chunk_for(pt, name, ps2_lib, like=None, own=None, fa=None):
    """PS2 native texture chunk for PSP texture pt (psp_texture's dict): at its own size on a PS2 texture layout of
    that size, else scaled to the PS2 texture's size (like: its decoded dict; own: (its chunk bytes) as the layout).
    None when there's nothing to build it on."""
    t = dict(pt, fa=fa if fa is not None else pt.get("fa", 0x1102))
    tries = [(t["w"], t["h"], t["depth"])]
    if t["depth"] == 4:
        tries.append((t["w"], t["h"], 8))
    if like:
        tries += [(like["w"], like["h"], like["depth"]), (like["w"], like["h"], 8 if like["depth"] == 4 else 4)]
    for W, H, D in tries:
        tmpl = ps2_lib.template(W, H, D)
        if tmpl is None and own is not None and like and (W, H, D) == (like["w"], like["h"], like["depth"]) and \
                like["mip"] == 0 and like["r"]["ver"] == 2:
            tmpl = (own, ps2_raster(own, 0, len(own)))
        if tmpl is None:
            continue
        u = t
        if (W, H) != (t["w"], t["h"]):
            u = dict(u, w=W, h=H, idx=_scale_idx(u, W, H))
        if D == 4 and u["depth"] == 8:
            u = _to16(u)
        elif D == 8 and u["depth"] == 4:
            u = dict(u, depth=8, pal=list(u["pal"]) + [(0, 0, 0, 0)] * (256 - len(u["pal"])))
        return ps2_texture_chunk(u, name, tmpl)
    return None


def txd_replace(d, new):
    """A TXD with some native textures replaced ({lower name: new chunk bytes})."""
    sub = list(gc.chunks(d, 12, 12 + struct.unpack_from("<I", d, 4)[0]))
    body = b""
    for c in sub:
        piece = d[c[1] - 12:c[2]]
        if c[0] == 0x15:
            nm = next((n for n, s, e in txd_textures(chunk(0x16, chunk(0x01, struct.pack("<2H", 1, 0)) + piece))), "")
            piece = new.get((nm or "").lower(), piece)
        body += piece
    return chunk(0x16, body, struct.unpack_from("<I", d, 8)[0])


def tex_dicts(name, data):
    """[(asset guid or None for a .txd file, txd bytes)] of a file's texture dictionaries."""
    if name.endswith(".txd"):
        return [(None, data)] if data[:4] == b"\x16\0\0\0" else []
    if b"rwID_TEXDICTIONARY" not in data:
        return []
    out = []
    for cid, s, e, v in gc.chunks(data):
        if cid == 0x716:
            p = data[s:e]
            an, g, typ, path, off = gc.asset_header(p)
            if typ == "rwID_TEXDICTIONARY":
                out.append((g, p[off:]))
    return out


# port 3310: the game's eight button pictures (GlobalStream) stay the disc's: BUTTON ICONS (sho patch 0165) finds them
# in memory by the disc's pixels and writes the PlayStation / Xbox 360 sets over them; the PSP's own (PSP buttons,
# laid out the same) weren't found, so GRAPHICS MODE PSP showed PSP buttons whatever BUTTON ICONS said
KEEP_PS2_TEXTURES = {("globalstream", n) for n in ("cross_on", "cross_off", "circle_on", "circle_off", "square_on",
                                                   "square_off", "triangle_on", "triangle_off")}


def is_2d_picture(member, name):
    n = name.lower()
    return member == "globalstream" or n.startswith("icon_") or n.startswith("sho_")


def swap_textures(member, data, psp_data, ps2_lib, want, notes):
    """data with textures given their PSP same-named twins (same file) where want(name, ps2 dict, psp dict, diff,
    layout) says so; None if nothing changed."""
    psp = {}
    for g, txd in tex_dicts(member, psp_data):
        for n, s, e in txd_textures(txd):
            if n:
                psp.setdefault(n.lower(), (txd, s, e))
    if not psp:
        return None
    new_payloads, new_file = {}, None
    for g, txd in tex_dicts(member, data):
        rep = {}
        for n, s, e in txd_textures(txd):
            src = psp.get((n or "").lower())
            if not src:
                continue
            a = ps2_decode(txd, s, e)
            b = psp_texture(*src)
            if a is None or b is None:
                continue
            dv = picture_diff(a, b) if (a["w"], a["h"]) == (b["w"], b["h"]) else 99.0
            if dv < 2:
                continue
            lm = layout_match(a, b)
            if not want(n, a, b, dv, lm):
                continue
            ch = ps2_chunk_for(b, n, ps2_lib, like=a, own=txd[s:e], fa=a["fa"])
            if ch is None:
                notes["textures: no PS2 layout to build the PSP's on"] += 1
                continue
            rep[n.lower()] = ch
            notes["textures given the PSP's picture" + (" (laid out differently)" if lm < LAYOUT_MIN else "")] += 1
        if rep:
            nt = txd_replace(txd, rep)
            if g is None:
                new_file = nt
            else:
                hdr = psp_payload(data, g)[0]
                new_payloads[g] = hdr + nt
    if new_file is not None:
        return new_file
    return rebuild_stream(data, new_payloads) if new_payloads else None


# ------------------------------------------------------------------------------------------------ sky domes (0169)
# sho patch 0169: five of the motel's otherworld areas (MO_1_Alley1_D, Courtyard_D, DoubleBays_D, PoolArea_D,
# MO_2_WalkwayPool_D) have a night sky dome on the PSP only: a CSkyDome entity (chunk 0x704) whose first attribute
# links a .rws asset (chunk 0x716): [PI texture dictionary 0x23 (PSP only), group 0x29, the dome clump, group 0x29,
# its texture animation 0x1B (scheme 0x1102, registered by the PS2 code the same way, sho patch 0167 notes), 0x2A,
# 0x2A]. The PS2's own dome (TO_MO, TO_Skybox) is built the same way without the 0x23. A PSP dome is added to the
# PS2 zone: its asset with the clump rebuilt as a PS2 mesh (geo_models.convert_clump_full on the TO_MO dome), the
# PI dictionary left out and its texture (an RwImage, here 8x8 of one colour) made a PS2 texture in the zone's
# TXDs, then the entity as the PSP has it (same format as the PS2's), right after the zone's CZoneCollision, and
# the zone's class table (chunk 0x71C) counting one more CSkyDome.

def _entity_head(p):
    """(class, guid hex, linked asset guid hex or '') of an entity payload (chunk 0x704)."""
    o, cls, guid, link, section = 4, "", "", "", ""
    while o + 8 <= len(p):
        size, tag = struct.unpack_from("<2I", p, o)
        if size < 8 or o + size > len(p):
            break
        d = p[o + 8:o + size]
        if tag == 0x20000000:
            cls = d.split(b"\0")[0].decode("latin-1")
        elif tag == 0x40000000:
            guid = d[:16].hex()
        elif tag == 0x80000000:
            section = d.split(b"\0")[0].decode("latin-1")
        elif tag == 0 and section == "CSystemCommands" and len(d) >= 16 and not link:
            link = d[:16].hex()
        o += size
    return cls, guid, link


def zone_skies(data):
    """[(entity guid, entity payload, asset payload, asset rw offset)] of the sky domes in a zone stream."""
    assets, out = {}, []
    for cid, s, e, v in gc.chunks(data):
        p = data[s:e]
        if cid == 0x716:
            an, g, typ, path, off = gc.asset_header(p)
            if typ == "rwID_RWS":
                assets[g] = (p, off)
        elif cid == 0x704 and b"CSkyDome" in p:
            cls, guid, link = _entity_head(p)
            if cls == "CSkyDome" and link in assets:
                out.append((guid, p) + assets[link])
    return out


def sky_template(ps2_members):
    """The PS2's own sky dome clump (TO_MO), to copy the PS2 mesh layout from."""
    for z in sorted(ps2_members):
        if "." in z:
            continue
        try:
            d = ps2_members[z]()
        except Exception:
            continue
        if b"CSkyDome" not in d:
            continue
        for guid, ep, ap, off in zone_skies(d):
            for cid, s, e, v in gc.chunks(ap, off):
                if cid == 0x10:
                    return ap[s - 12:e]
    return None


def pi_textures(b):
    """[(name, w, h, colour index rows, palette [(r,g,b,a)], filter/addressing)] of a PI texture dictionary
    (chunk 0x23 payload): RwImages (0x18) each followed by its texture (0x06)."""
    out, img = [], None
    start = next((o for o in range(0, min(len(b), 32), 4) if b[o:o + 4] == b"\x18\0\0\0"), 4)  # after its count words
    for cid, s, e, v in gc.chunks(b, start):
        if cid == 0x18:
            ch = list(gc.chunks(b, s, e))
            if ch and ch[0][0] == 0x01:
                w, h, dep, stride = struct.unpack_from("<4I", b, ch[0][1])
                px = b[ch[0][2]:ch[0][2] + stride * h]
                n = 16 if dep == 4 else 256 if dep == 8 else 0
                pal = [tuple(b[ch[0][2] + stride * h + 4 * i:ch[0][2] + stride * h + 4 * i + 4]) for i in range(n)]
                img = (w, h, dep, stride, px, pal) if n and stride >= w * dep // 8 else None
        elif cid == 0x06 and img:
            ch = list(gc.chunks(b, s, e))
            fa = struct.unpack_from("<I", b, ch[0][1])[0] & 0xFFFF if ch and ch[0][0] == 0x01 else 0x1102
            name = b[ch[1][1]:ch[1][2]].split(b"\0")[0].decode("latin-1") if len(ch) > 1 else ""
            w, h, dep, stride, px, pal = img
            if dep == 4 and stride < w:  # packed nibbles
                idx = [(px[y * stride + x // 2] >> (4 * (x & 1))) & 15 for y in range(h) for x in range(w)]
            else:
                idx = [px[y * stride + x] & (15 if dep == 4 else 255) for y in range(h) for x in range(w)]
            out.append((name, w, h, dep, idx, pal, fa))
            img = None
    return out


def ps2_texture_from_image(name, w, h, dep, idx, pal, fa, ps2_lib):
    """A PS2 native texture chunk for a PI image, on a PS2 texture layout of that size (or, scaled up nearest-
    neighbour, the smallest square one there is), or None."""
    sizes = [(w, h, dep), (w, h, 8)] + sorted({k for k in ps2_lib.templates if k[0] == k[1] and k[0] >= max(w, h)},
                                                key=lambda k: (k[0], k[2]))
    for W, H, D in sizes:
        tmpl = ps2_lib.template(W, H, D)
        if tmpl is None:
            continue
        p2 = list(pal) + [(0, 0, 0, 0)] * ((256 if D == 8 else 16) - len(pal))
        if D == 4 and len(pal) > 16:
            continue
        ix = [idx[(y * h // H) * w + (x * w // W)] for y in range(H) for x in range(W)]
        t = dict(name=name, w=W, h=H, depth=D, pal=p2[:256 if D == 8 else 16], idx=ix, fa=fa)
        return ps2_texture_chunk(t, name, tmpl), (W, H, D)
    return None, None


def class_table_add(p, cls, after):
    """The zone's class table (chunk 0x71C payload: count, then per class its name, NUL-ended and padded to 4
    with 0xBF, and how many there are; 8 more bytes) with one more `cls` (a new line right after `after`)."""
    n = struct.unpack_from("<I", p, 0)[0]
    o, rows = 4, []
    for _ in range(n):
        j = p.index(b"\0", o)
        name = p[o:j].decode("latin-1")
        o = (j + 1 + 3) & ~3
        rows.append([name, struct.unpack_from("<I", p, o)[0]])
        o += 4
    tail = p[o:]
    hit = next((r for r in rows if r[0] == cls), None)
    if hit:
        hit[1] += 1
    else:
        at = next((i + 1 for i, r in enumerate(rows) if r[0] == after), len(rows))
        rows.insert(at, [cls, 1])
    out = bytearray(struct.pack("<I", len(rows)))
    for name, c in rows:
        nm = name.encode("latin-1") + b"\0"
        out += nm + b"\xbf" * (-len(nm) % 4) + struct.pack("<I", c)
    return bytes(out + tail)


def sky_zone(name, ps2_data, psp_data, template, ps2_lib, log):
    """(new zone bytes, [texture chunks for the zone's TXDs]) with the PSP's sky domes the PS2 zone lacks, or
    (None, [])."""
    import geo_models as gm
    have = {g for g, *_ in zone_skies(ps2_data)}
    add = [x for x in zone_skies(psp_data) if x[0] not in have]
    if not add:
        return None, []
    if template is None:
        log("  %s: sky dome left out (no PS2 sky dome to copy the mesh layout from)" % name)
        return None, []
    new_chunks, tex = [], []
    for guid, ep, ap, off in add:
        rw = b""
        for cid, s, e, v in gc.chunks(ap, off):
            if cid == 0x23:  # its textures go into the zone's TXDs
                for t in pi_textures(ap[s:e]):
                    ch, size = ps2_texture_from_image(*t, ps2_lib)
                    if ch is None:
                        log("  %s: sky dome texture %s: no PS2 texture layout to build it on, dome left out" % (name, t[0]))
                        return None, []
                    tex.append(ch)
                    log("  %s: sky dome texture %s (%dx%d) made a PS2 texture (%dx%d %d-bit)" % ((name, t[0], t[1], t[2]) + size))
                continue
            body = ap[s - 12:e]
            if cid == 0x10:
                out, why = gm.convert_clump_full(template, body, log, "%s sky dome" % name, own_templates=True)  # port 3302
                if out is None:
                    log("  %s: sky dome left out (%s)" % (name, why))
                    return None, []
                body = out
            rw += body
        hdr = bytearray(ap[:off].replace(b"\\PSP\\", b"\\PS2\\"))
        struct.pack_into("<I", hdr, off - 4, len(rw))
        new_chunks.append((bytes(hdr) + rw, ep))
        log("  %s: the PSP's sky dome %s added (asset %d bytes)" % (name, guid[:8], len(rw)))
    out = bytearray()
    placed = False
    for cid, s, e, v in gc.chunks(ps2_data):
        p = ps2_data[s:e]
        if cid == 0x71C:
            for _ in new_chunks:
                p = class_table_add(p, "CSkyDome", "CZoneCollision")
        out += struct.pack("<3I", cid, len(p), v) + p
        if not placed and cid == 0x704 and _entity_head(p)[0] == "CZoneCollision":
            for a, ent in new_chunks:
                out += struct.pack("<3I", 0x716, len(a), v) + a + struct.pack("<3I", 0x704, len(ent), v) + ent
            placed = True
    if not placed:
        log("  %s: sky dome left out (no CZoneCollision entity to put it after)" % name)
        return None, []
    return bytes(out), tex


# ------------------------------------------------------------------------------------------------ prop collision
# Prop collision (2026-11-09, geo_port.py only, no runtime patch): PSP GEOMETRY / PSP ROOMS props get collision. A zone's collision is its own small plain world
# (linked by CZoneCollision; e.g. 46 triangles for the hospital lobby): walls and floors, one material per surface
# kind, and per world sector RenderWare's collision tree (plugin 0x11D, a COLLTREE chunk) that RenderWare Physics
# (_rwpTrilistSectorForAllIntersections 0x2AB048, character movement) walks; a sector without one collides with
# nothing. The PSP's collision worlds are the PS2's (the PSP props have none either). Ray casts (camera, aiming,
# line of sight) use the game's own CollisionBSP (asset rwID_CBSP, built from the collision world's triangles);
# CZoneCollision::PostCreate (0x178EC8) builds it from the world itself when the zone has none
# (CollisionBSPBuilder, 0x219978 / 0x218A40), so a zone given prop collision drops its rwID_CBSP asset.
# Each floor-standing prop (bottom within 30 cm of a floor triangle under it, 30 cm .. 3 m tall, at most 5 m across)
# gets a box: 4 sides + top (10 triangles, facing out), the wall material, in the sector holding its centre; hanging
# or flat props (vines, rugs, stains) get none. COLLTREE stream: u32 0x37002, chunk 0x2C { struct { u32 flags (1 =
# map), bbox (min, max), u32 triangles, u32 splits, splits[] (16 bytes: left node, right node = u8 type (axis*4,
# +1 on the left), u8 leaf triangle count or 0xFF for a split, u16 first map entry or split index, f32 left max /
# right min along the axis; split 0 = root, preorder), u16 map[triangles] } }.

COLL_LEAF = 4


def colltree_bytes(pos, tris, ver):
    """RenderWare collision tree (plugin 0x11D payload) over a plain sector's triangles."""
    boxes = []
    for t in tris:
        p = [pos[t[0]], pos[t[1]], pos[t[2]]]
        boxes.append(([min(q[j] for q in p) for j in range(3)], [max(q[j] for q in p) for j in range(3)]))
    splits, order = [], []

    def node(ids):
        if len(ids) <= COLL_LEAF:
            first = len(order)
            order.extend(ids)
            return [0, len(ids), first]
        return [0, 0xFF, split(ids)]

    def split(ids):
        cen = {i: [(boxes[i][0][j] + boxes[i][1][j]) / 2 for j in range(3)] for i in ids}
        ext = [max(cen[i][j] for i in ids) - min(cen[i][j] for i in ids) for j in range(3)]
        ax = ext.index(max(ext))
        ids = sorted(ids, key=lambda i: cen[i][ax])
        h = len(ids) // 2
        lo, hi = ids[:h], ids[h:]
        me = len(splits)
        splits.append(None)
        lv = max(boxes[i][1][ax] for i in lo)
        rv = min(boxes[i][0][ax] for i in hi)
        ln = node(lo)
        rn = node(hi)
        splits[me] = (ax * 4 + 1, ln[1], ln[2], lv, ax * 4, rn[1], rn[2], rv)
        return me
    if len(tris) <= COLL_LEAF:
        order = list(range(len(tris)))  # no splits: the root is one leaf
    else:
        split(list(range(len(tris))))
    lo = [min(b[0][j] for b in boxes) for j in range(3)]
    hi = [max(b[1][j] for b in boxes) for j in range(3)]
    body = struct.pack("<I6f2I", 1, *(lo + hi), len(tris), len(splits))
    body += b"".join(struct.pack("<BBHfBBHf", *s) for s in splits)
    body += struct.pack("<%dH" % len(order), *order)
    return struct.pack("<I", 0x37002) + chunk(0x2C, chunk(0x01, body, ver), ver)


def _sector_read(sec, fmt):
    st = sec.find(0x01)
    b = st.data
    base, nt, nv = struct.unpack_from("<3i", b, 0)
    o = 44
    pos = [struct.unpack_from("<3f", b, o + 12 * i) for i in range(nv)]
    o += 12 * nv
    extra = []  # per-vertex arrays after the positions: (bytes per vertex, data)
    for bit, size in ((0x10, 4), (0x08, 4)):
        if fmt & bit:
            extra.append((size, b[o:o + size * nv]))
            o += size * nv
    ntex = (fmt >> 16) & 0xFF or (2 if fmt & 0x80 else (1 if fmt & 0x04 else 0))
    for _ in range(ntex):
        extra.append((8, b[o:o + 8 * nv]))
        o += 8 * nv
    tris = [list(struct.unpack_from("<4H", b, o + 8 * i)) for i in range(nt)]
    return dict(head=b[:44], pos=pos, extra=extra, tris=tris, tail=b[o + 8 * nt:], fmt=fmt)


def _floor_y(sectors, x, z, below):
    """Height of the highest upward-facing collision triangle under (x, z) at or below `below`, or None."""
    best = None
    for s in sectors:
        pos = s["pos"]
        for t in s["tris"]:
            a, b, c = pos[t[0]], pos[t[1]], pos[t[2]]
            u = [b[j] - a[j] for j in range(3)]
            v = [c[j] - a[j] for j in range(3)]
            n = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
            if n[1] <= 0 or n[1] * n[1] < 0.5 * (n[0] ** 2 + n[1] ** 2 + n[2] ** 2):
                continue
            d = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2])
            if abs(d) < 1e-9:
                continue
            l1 = ((b[2] - c[2]) * (x - c[0]) + (c[0] - b[0]) * (z - c[2])) / d
            l2 = ((c[2] - a[2]) * (x - c[0]) + (a[0] - c[0]) * (z - c[2])) / d
            l3 = 1 - l1 - l2
            if min(l1, l2, l3) < -1e-4:
                continue
            y = l1 * a[1] + l2 * b[1] + l3 * c[1]
            if y <= below and (best is None or y > best):
                best = y
    return best


def merge_boxes(boxes, gap=0.15):
    """Boxes (lo, hi) merged where they touch or are less than `gap` apart (one prop split into parts)."""
    boxes = [([*lo], [*hi]) for lo, hi in boxes]
    merged = True
    while merged:
        merged = False
        for i in range(len(boxes)):
            for j in range(i + 1, len(boxes)):
                a, b = boxes[i], boxes[j]
                if all(a[0][k] - gap <= b[1][k] and b[0][k] - gap <= a[1][k] for k in range(3)):
                    boxes[i] = ([min(a[0][k], b[0][k]) for k in range(3)], [max(a[1][k], b[1][k]) for k in range(3)])
                    del boxes[j]
                    merged = True
                    break
            if merged:
                break
    return boxes


def collision_world_guid(m):
    for g in m.order:
        x = m.assets[g]
        if x["type"] == "rwID_WORLD" and x.get("world") and x["world"]["points"] and \
                all(v == "(collision)" for v in x["world"]["points"].values()):
            return g
    return None


def zone_add_collision(name, data, groups, log):
    """(zone bytes with a collision box per floor-standing prop and no rwID_CBSP, number of boxes) or (None, 0).
    groups: [(n, lo, hi, texture)] PSP prop groups (zone_props / psp_props)."""
    m = gc.Member(name, data)
    g = collision_world_guid(m) if m.studio else None
    if g is None:
        return None, 0
    hdr, rw = psp_payload(data, g)
    world = Node.parse(rw, 0, len(rw))[0]
    ws = world.find(0x01)
    wsd = bytearray(ws.data)
    fmt = struct.unpack_from("<I", wsd, 36)[0]
    secs = world_sectors(world)
    if not secs or any(s.find(0x01) is None for s in secs):
        return None, 0
    if fmt & 0x01000000:  # native sectors: not a plain collision world
        return None, 0
    info = [_sector_read(s, fmt) for s in secs]
    # the wall material: the one most vertical triangles use
    walls = collections.Counter()
    for s in info:
        for t in s["tris"]:
            a, b, c = (s["pos"][k] for k in t[:3])
            u = [b[j] - a[j] for j in range(3)]
            v = [c[j] - a[j] for j in range(3)]
            ny = u[2] * v[0] - u[0] * v[2]
            L = sum(x * x for x in ((u[1] * v[2] - u[2] * v[1]), ny, (u[0] * v[1] - u[1] * v[0]))) ** 0.5 or 1
            if abs(ny / L) < 0.3:
                walls[t[3]] += 1
    if not walls:
        for s in info:
            for t in s["tris"]:
                walls[t[3]] += 1
    wall_mat = walls.most_common(1)[0][0]
    # which leaf sector holds a point: walk the plane sectors
    def leaf_of(p):
        root = next(c for c in world.kids if c.cid in (0x09, 0x0A))
        node = root
        while node.cid == 0x0A:
            t, val = struct.unpack_from("<if", node.find(0x01).data, 0)
            kids = [c for c in node.kids if c.cid in (0x09, 0x0A)]
            node = kids[0] if p[t // 4] < val else kids[1]
        return secs.index(node)
    boxes, skipped = collections.defaultdict(list), collections.Counter()
    for lo, hi in merge_boxes([(lo, hi) for n, lo, hi, tex in groups]):
        w, h, dz = hi[0] - lo[0], hi[1] - lo[1], hi[2] - lo[2]
        if h < 0.3 or h > 3.0:
            skipped["not 30 cm .. 3 m tall"] += 1
            continue
        if max(w, dz) > 5.0 or min(w, dz) < 0.05:
            skipped["too big or too thin"] += 1
            continue
        cx, cz = (lo[0] + hi[0]) / 2, (lo[2] + hi[2]) / 2
        # the floor under it: any walkable floor triangle under its footprint (the collision floor only covers
        # where Travis can walk: a prop with none under it is out of reach and needs no box)
        fys = [y for y in (_floor_y(info, lo[0] + (hi[0] - lo[0]) * i / 4, lo[2] + (hi[2] - lo[2]) * j / 4,
                                    lo[1] + 0.3) for i in range(5) for j in range(5)) if y is not None]
        if not fys:
            skipped["out of reach (no floor under it)"] += 1
            continue
        fy = max(fys)
        if lo[1] - fy > 0.3:
            skipped["not standing on the floor (hanging or raised)"] += 1
            continue
        k = leaf_of((cx, (lo[1] + hi[1]) / 2, cz))
        boxes[k].append(((lo[0], fy - 0.05, lo[2]), (hi[0], hi[1], hi[2])))
    total = sum(len(v) for v in boxes.values())
    if not total:
        if skipped:
            log("  %s: no prop collision (%s)" % (name, ", ".join("%d %s" % (v, k) for k, v in skipped.items())))
        return None, 0
    ver = ws.ver
    add_t = add_v = 0
    for k, bl in boxes.items():
        s = info[k]
        pos, tris = list(s["pos"]), [list(t) for t in s["tris"]]
        extra = [(size, bytearray(dat)) for size, dat in s["extra"]]
        for (x0, y0, z0), (x1, y1, z1) in bl:
            faces = [  # (4 corners counter-clockwise seen from outside, normal)
                ([(x0, y0, z0), (x0, y1, z0), (x1, y1, z0), (x1, y0, z0)], (0, 0, -127)),
                ([(x1, y0, z1), (x1, y1, z1), (x0, y1, z1), (x0, y0, z1)], (0, 0, 127)),
                ([(x0, y0, z1), (x0, y1, z1), (x0, y1, z0), (x0, y0, z0)], (-127, 0, 0)),
                ([(x1, y0, z0), (x1, y1, z0), (x1, y1, z1), (x1, y0, z1)], (127, 0, 0)),
                ([(x0, y1, z0), (x0, y1, z1), (x1, y1, z1), (x1, y1, z0)], (0, 127, 0)),
            ]
            for corners, nrm in faces:
                b0 = len(pos)
                pos.extend(corners)
                for i, (size, dat) in enumerate(extra):
                    if size == 4 and i == 0 and fmt & 0x10:
                        dat += struct.pack("<4b", nrm[0], nrm[1], nrm[2], 0) * 4
                    else:
                        dat += bytes(size) * 4
                # winding: cross(v1 - v0, v2 - v0) points out (as the game's own collision triangles)
                for a, b, c in ((0, 1, 2), (0, 2, 3)):
                    p0, p1, p2 = corners[a], corners[b], corners[c]
                    u = [p1[j] - p0[j] for j in range(3)]
                    v = [p2[j] - p0[j] for j in range(3)]
                    cr = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
                    if sum(cr[j] * nrm[j] for j in range(3)) < 0:
                        b, c = c, b
                    tris.append([b0 + a, b0 + b, b0 + c, wall_mat])
        if len(pos) > 0xFFFF:
            return None, 0
        add_t += len(tris) - len(s["tris"])
        add_v += len(pos) - len(s["pos"])
        lo3 = [min(q[j] for q in pos) for j in range(3)]
        hi3 = [max(q[j] for q in pos) for j in range(3)]
        head = bytearray(s["head"])
        struct.pack_into("<2i6f", head, 4, len(tris), len(pos), *(lo3 + hi3))
        body = bytes(head) + b"".join(struct.pack("<3f", *q) for q in pos)
        body += b"".join(bytes(dat) for size, dat in extra)
        body += b"".join(struct.pack("<4H", *t) for t in tris) + s["tail"]
        sec = secs[k]
        sec.find(0x01).data = body
        ext = sec.find(0x03)
        bm = ext.find(0x50E)
        if bm is not None:  # one 3-index strip (or list entry) per new triangle
            flags, nmesh, nidx = struct.unpack_from("<3I", bm.data, 0)
            new = tris[len(s["tris"]):]
            add = b"".join(struct.pack("<5I", 3, t[3], t[0], t[1], t[2]) for t in new)
            bm.data = struct.pack("<3I", flags, nmesh + len(new), nidx + 3 * len(new)) + bm.data[12:] + add
        ct = ext.find(0x11D)
        tree = colltree_bytes(pos, tris, ver)
        if ct is None:
            ext.kids.append(Node(0x11D, ver, data=tree))
        else:
            ct.data = tree
    # world header: triangle / vertex totals, bounding box (sup, inf)
    nt0, nv0 = struct.unpack_from("<2i", wsd, 16)
    struct.pack_into("<2i", wsd, 16, nt0 + add_t, nv0 + add_v)
    allp = [q for s in secs for q in [struct.unpack_from("<3f", s.find(0x01).data, 44 + 12 * i)
                                      for i in range(struct.unpack_from("<i", s.find(0x01).data, 8)[0])]]
    struct.pack_into("<6f", wsd, 40, *([max(q[j] for q in allp) for j in range(3)] +
                                        [min(q[j] for q in allp) for j in range(3)]))
    ws.data = bytes(wsd)
    _fix_plane_extents(world)
    out = rebuild_stream(data, {g: hdr + world.bytes()})
    # drop the zone's CollisionBSP: CZoneCollision::PostCreate builds one from the new collision world
    keep = bytearray()
    dropped = 0
    for cid, s_, e_, v in gc.chunks(out):
        if cid == 0x716 and gc.asset_header(out[s_:e_])[2] == "rwID_CBSP":
            dropped += 1
            continue
        keep += out[s_ - 12:e_]
    log("  %s: %d prop collision boxes%s%s" % (name, total, "" if dropped else " (no CBSP to drop)",
                                             "; left out: " + ", ".join("%d %s" % (v, k) for k, v in skipped.items())
                                             if skipped else ""))
    return bytes(keep), total


def _fix_plane_extents(world):
    """Plane sectors' left / right extents (struct floats 4, 5) grown to cover their children's sector boxes."""
    def box(node):
        if node.cid == 0x09:
            b = node.find(0x01).data
            v = struct.unpack_from("<6f", b, 12)
            return [min(v[j], v[3 + j]) for j in range(3)], [max(v[j], v[3 + j]) for j in range(3)]
        st = bytearray(node.find(0x01).data)
        t = struct.unpack_from("<i", st, 0)[0] // 4
        kids = [c for c in node.kids if c.cid in (0x09, 0x0A)]
        bl, br = box(kids[0]), box(kids[1])
        lv, rv = struct.unpack_from("<2f", st, 16)
        struct.pack_into("<2f", st, 16, max(lv, bl[1][t]), min(rv, br[0][t]))
        node.find(0x01).data = bytes(st)
        return [min(bl[0][j], br[0][j]) for j in range(3)], [max(bl[1][j], br[1][j]) for j in range(3)]
    root = next((c for c in world.kids if c.cid in (0x09, 0x0A)), None)
    if root is not None:
        box(root)


# ------------------------------------------------------------------------------------------------ whole game

def zone_names(ps2_members, psp_members):
    """Members holding a level mesh on both versions (no extension, RenderWare Studio stream)."""
    out = []
    for n in sorted(ps2_members):
        if "." in n or n not in psp_members:
            continue
        out.append(n)
    return out


def seed_templates(ps2_members, psp_members, gm):
    if "skinned" in gm._TEMPLATES and "rigid" in gm._TEMPLATES:
        return
    N = gm._node_class()
    for m in sorted(ps2_members):
        if m.endswith(".txd") or m not in psp_members:
            continue
        a = ps2_members[m]()
        if b"rwID_CLUMP" not in a:
            continue
        for cid, s, e, v in gc.chunks(a):
            if cid != 0x716:
                continue
            p = a[s:e]
            try:
                an, g, typ, path, off = gc.asset_header(p)
                if typ != "rwID_CLUMP":
                    continue
                c = N.parse(p[off:], 0, len(p) - off)[0]
                if c.cid == 0x10:
                    gm.remember_templates(c)
            except (struct.error, IndexError, KeyError, ValueError, AssertionError, AttributeError):
                continue
            if "skinned" in gm._TEMPLATES and "rigid" in gm._TEMPLATES:
                return


def port_game(ps2_members, psp_members, log, only=None, content=1):
    """{member: new bytes} for every zone that gains props (CONTENT_PROPS) or whose level meshes become the PSP's
    (CONTENT_ROOMS), every member whose models become the PSP's (CONTENT_MODELS) and every TXD that gains
    textures."""
    rooms = bool(content & CONTENT_ROOMS)
    t0 = time.time()
    log("indexing textures ...")
    ps2_lib = TexLib(ps2_members, True)
    psp_lib = TexLib(psp_members, False)
    log("  %d PS2 textures (%d sizes to build on), %d PSP textures" % (len(ps2_lib.by_name), len(ps2_lib.templates),
                                                                        len(psp_lib.by_name)))
    changed = {}
    tex_adds = collections.defaultdict(list)
    mesh_tex = collections.defaultdict(set)  # 0183: {member: textures a PSP mesh there uses}
    totals = collections.Counter()
    zones = [z for z in zone_names(ps2_members, psp_members) if not only or z in only]
    if not content & (CONTENT_PROPS | CONTENT_ROOMS):
        zones = []
    for i, z in enumerate(zones):
        try:
            a, b = ps2_members[z](), psp_members[z]()
        except Exception as e:
            log("  %s: can't read (%s)" % (z, e))
            continue
        if b"rwID_WORLD" not in a or b"rwID_WORLD" not in b:
            continue
        try:
            if rooms:
                textures, found = room_textures(z, a, b)
                if not found or not textures:
                    continue
                rename, add, notes = resolve_textures(z, textures, ps2_members, ps2_lib, psp_lib, log, exact=True,
                                                      psp_data=b)
                out, used = room_zone(z, a, b, log, rename=lambda t: rename.get(t), found=found)
                for m in zone_txds(z, ps2_members):  # 0183: these keep the PS2's same-named textures
                    mesh_tex[m] |= {t.lower() for t in textures}
            else:
                found = zone_props(z, a, b)
                if not found[0]:
                    continue
                textures = {t for _, props, _ in found[0] for t in props}
                rename, add, notes = resolve_textures(z, textures, ps2_members, ps2_lib, psp_lib, log, psp_data=b)
                out, used = port_zone(z, a, b, log, rename=lambda t: rename.get(t), found=found)
        except (ValueError, KeyError, IndexError, struct.error, ZeroDivisionError) as e:
            log("  %s: skipped (%s: %s)" % (z, type(e).__name__, e))
            totals["zones skipped (unreadable)"] += 1
            continue
        if out is None:
            continue
        try:  # prop collision (2026-11-09): collision boxes for the floor-standing props
            pg = zone_props(z, a, b)[0] if rooms else \
                [(ga, props, [g for g in groups if any(rename.get(t) for t in g[3])]) for ga, props, groups in found[0]]
            cout, nbox = zone_add_collision(z, out, [g for _, _, groups in pg for g in groups], log)
        except (ValueError, KeyError, IndexError, struct.error, ZeroDivisionError, AttributeError, StopIteration) as e:
            log("  %s: prop collision skipped (%s: %s)" % (z, type(e).__name__, e))
            cout, nbox = None, 0
        if cout is not None:
            out = cout
            totals["zones given prop collision"] += 1
            totals["prop collision boxes"] += nbox
        changed[z] = out
        if rooms:
            totals["rooms given the PSP's level mesh"] += 1
        else:
            totals["zones with PSP props added"] += 1
            totals["props added"] += sum(len(g) for _, props, g in found[0] if any(rename.get(t) for t in props))
        for k, v in notes.items():
            totals["textures: " + k] += v
        for m, chs in add.items():
            for ch in chs:
                tex_adds[m].append(ch)
    if content & CONTENT_SKY:  # sho patch 0169: the PSP's sky domes
        tmpl = sky_template(ps2_members)
        for z in zone_names(ps2_members, psp_members):
            if only and z not in only:
                continue
            try:
                b = psp_members[z]()
                if b"CSkyDome" not in b:
                    continue
                a = changed.get(z) or ps2_members[z]()
                out, tex = sky_zone(z, a, b, tmpl, ps2_lib, log)
            except (ValueError, KeyError, IndexError, struct.error, ZeroDivisionError, AttributeError) as e:
                log("  %s: sky dome skipped (%s: %s)" % (z, type(e).__name__, e))
                totals["zones with sky domes skipped (unreadable)"] += 1
                continue
            if out is None:
                continue
            changed[z] = out
            totals["zones given the PSP's sky dome"] += 1
            for m in zone_txds(z, ps2_members):
                names = {n.lower() for n, s_, e_ in txd_textures(ps2_members[m]())}
                for ch in tex:
                    if txd_textures(chunk(0x16, chunk(0x01, struct.pack("<2H", 1, 0)) + ch))[0][0].lower() not in names:
                        tex_adds[m].append(ch)
            if not zone_txds(z, ps2_members):
                log("  %s: no TXD of its own for the sky dome's texture" % z)
    for m, chs in tex_adds.items():
        seen, uniq = set(), []
        for ch in chs:
            nm = txd_textures(chunk(0x16, chunk(0x01, struct.pack("<2H", 1, 0)) + ch))[0][0].lower()
            if nm not in seen:
                seen.add(nm)
                uniq.append(ch)
        changed[m] = txd_add(ps2_members[m](), uniq)
        totals["TXD files given textures"] += 1
    if content & (CONTENT_MODELS | CONTENT_ANIMS | CONTENT_CHARS | CONTENT_ITEMS | CONTENT_TRAVIS | CONTENT_MONSTERS):  # 0161
        import geo_models as gm                       # (geo_models.py), also in zones changed above; 0167: with their
        full_all = bool(content & CONTENT_ANIMS)       # skeletons and animations
        # port 3302: the PS2 mesh layouts the PSP's whole models are rebuilt in (geo_models._TEMPLATES) taken the same
        # way whatever is switched on: the first PS2 skinned and rigid native geometries in name order of the files
        # these options can change (before, the first file converted, so ITEM MODELS gave other meshes with
        # CHARACTER MODELS on than without; pak v2 needs each option's pieces to be the same in every combination)
        seed_templates(ps2_members, psp_members, gm)
        for m in sorted(ps2_members):
            if m.endswith(".txd") or m not in psp_members or (only and m not in only):
                continue
            # port 3030: CHARACTER MODELS (+ 64) = the characters whole, PSP skeletons and animations (Travis too), and
            # with them the rooms' members (their cutscene animations must fit the PSP's skeletons); ITEM MODELS
            # (+ 128) = the items whole (no animations) and, without CHARACTER MODELS, the rooms' objects' meshes
            kind = model_kind(m)
            if content & (CONTENT_MODELS | CONTENT_ANIMS):  # 0161 / 0167's paks, as they were
                full = full_all
            elif kind == "character":  # port 3307: Travis, the monsters and the other characters each their own
                if not content & GROUP_CONTENT[model_group(m)]:
                    continue
                full = True
            elif kind == "item":
                if not content & CONTENT_ITEMS:
                    continue
                full = True
            elif content & CONTENT_CHARS:
                full = True
            elif content & CONTENT_ITEMS:
                full = False
            else:
                continue
            try:
                a = changed.get(m) or ps2_members[m]()
                kinds = (b"rwID_CLUMP", b"rwID_HANIMANIMATION", b"rwID_DMORPHANIMATION") if full else (b"rwID_CLUMP",)
                if not any(k in a for k in kinds):  # 0167: members with only animations (cutscenes) too
                    continue
                b = psp_members[m]()
                if not any(k in b for k in kinds):
                    continue
                out = gm.convert_member(m, a, b, ps2_lib, psp_lib, log, full=full)
            except (ValueError, KeyError, IndexError, struct.error, ZeroDivisionError, AttributeError) as e:
                log("  %s: models skipped (%s: %s)" % (m, type(e).__name__, e))
                totals["files with models skipped (unreadable)"] += 1
                continue
            if out is None:
                continue
            changed[m] = out
            totals["files given the PSP's models"] += 1
            mesh_tex[m] |= gm.LAST_TEXTURES
            if full:
                totals["of them with the PSP's skeletons and animations" if gm.LAST_FULL else
                       "of them with the PSP's meshes only (PS2 animations)"] += 1
    if content & CONTENT_PSP_ANIMS:  # port 3308: the PSP's skeletal animations on the PS2's skeletons
        import geo_models as gm
        log("animations ...")
        for m in sorted(ps2_members):
            if m.endswith(".txd") or m not in psp_members or (only and m not in only):
                continue
            try:
                a = changed.get(m) or ps2_members[m]()
                if b"rwID_HANIMANIMATION" not in a:
                    continue
                b = psp_members[m]()
                if b"rwID_HANIMANIMATION" not in b:
                    continue
                out = gm.convert_anims(m, a, b, log)
            except (ValueError, KeyError, IndexError, struct.error, ZeroDivisionError, AttributeError) as e:
                log("  %s: animations skipped (%s: %s)" % (m, type(e).__name__, e))
                totals["files with animations skipped (unreadable)"] += 1
                continue
            if out is not None:
                changed[m] = out
                totals["files given the PSP's animations"] += 1
    tex_all = bool(content & CONTENT_TEXTURES)  # sho patch 0183: PSP TEXTURES; PSP meshes always (see above)
    if tex_all or mesh_tex:
        log("textures ...")
        for m in sorted(ps2_members):
            if m not in psp_members or (only and m not in only) or not (tex_all or m in mesh_tex):
                continue
            mine = mesh_tex.get(m, ())

            def want(n, a, b, dv, lm, m=m, mine=mine):
                if (m, n.lower()) in KEEP_PS2_TEXTURES:  # port 3310
                    return False
                if n.lower() in mine and (lm < LAYOUT_MIN or tex_all):
                    return True
                return tex_all and (lm >= LAYOUT_MIN or (is_2d_picture(m, n) and lm >= LAYOUT_2D_MIN))
            try:
                a = changed.get(m) or ps2_members[m]()
                if not (m.endswith(".txd") or b"rwID_TEXDICTIONARY" in a):
                    continue
                out = swap_textures(m, a, psp_members[m](), ps2_lib, want, totals)
            except (ValueError, KeyError, IndexError, struct.error, ZeroDivisionError, AttributeError) as e:
                log("  %s: textures skipped (%s: %s)" % (m, type(e).__name__, e))
                totals["files with textures skipped (unreadable)"] += 1
                continue
            if out is not None:
                changed[m] = out
                totals["files given PSP textures"] += 1
    log("%s (%.0f s)" % (", ".join("%s %d" % kv for kv in sorted(totals.items())) or "nothing to add",
                         time.time() - t0))
    return changed


# ------------------------------------------------------------------------------------------------ paks (0153 format)

def pak_members(ps2_path, pak_path):
    """(ArcGame of the disc, {member: bytes getter} as the game sees SH.ARC with that sound pak, set of members the
    pak changed). pak_path None: the disc as it is."""
    ps2 = sp.ArcGame(ps2_path)
    if ps2.arc is None:
        raise ValueError("no SH.ARC found in %s" % ps2_path)
    if not pak_path:
        return ps2, ps2.members, set()
    view = sp.PakView(ps2.arc.f, pak_path)
    arc = aa.Arc(view, view.size)
    members, changed = {}, set()
    for e0, e1 in zip(ps2.arc.entries, arc.entries):
        key = e1[0].replace("\\", "/").split("/")[-1].lower()
        members[key] = (lambda e=e1, a=arc: a.read(e))
        if e0[1:] != e1[1:]:
            changed.add(key)
    return ps2, members, changed


# word 8 of a pak's header (the first reserved one): what a geometry pak holds (ps2_iso.cpp, sho patch 0158)
CONTENT_PROPS, CONTENT_ROOMS, CONTENT_MODELS, CONTENT_ANIMS, CONTENT_SKY = 1, 2, 4, 8, 16  # 8: 0167, 16: 0169
CONTENT_TEXTURES = 32  # sho patch 0183
CONTENT_CHARS, CONTENT_ITEMS = 64, 128  # port 3030: CHARACTER MODELS, ITEM MODELS (in place of 4 and 8 for the settings)
# port 3307: TRAVIS MODEL and MONSTER MODELS apart from CHARACTER MODELS (which keeps the cutscene people and the rooms'
# animated objects); port 3308: PSP ANIMATIONS (the PSP's skeletal animations on the PS2's skeletons)
CONTENT_TRAVIS, CONTENT_MONSTERS, CONTENT_PSP_ANIMS = 256, 512, 1024


def model_group(member):
    """port 3307: which setting a character member's models follow: "travis" (TRAVIS MODEL: cplayerbehaviour.travis*,
    every costume and Travis carrying Alessa, and the mirror's Travis), "monsters" (MONSTER MODELS: cenemybehaviour.*,
    the enemies and bosses) or "characters" (CHARACTER MODELS: the cutscene people cigccharacter.*, young Travis
    included, and the rooms' animated objects)"""
    if member.startswith("cplayerbehaviour.travis") or member == "cigccharacter.travismirror":
        return "travis"
    if member.startswith("cenemybehaviour."):
        return "monsters"
    return "characters"


GROUP_CONTENT = {"travis": CONTENT_TRAVIS, "monsters": CONTENT_MONSTERS, "characters": CONTENT_CHARS}


def model_kind(member):
    """port 3030: "character" (Travis cplayerbehaviour.*, the monsters cenemybehaviour.*, the cutscene people
    cigccharacter.*), "item" (cinventoryitemdef.*, the items you pick up: no animations) or "room" (a zone's member:
    its objects and cutscene animations)."""
    if member.startswith(("cplayerbehaviour.", "cenemybehaviour.", "cigccharacter.")):
        return "character"
    if member.startswith("cinventoryitemdef."):
        return "item"
    return "room"


def write_pak(base, replaced, compress, out_path, content=0):
    """sound_port.write_pak (the 0153 "SHOP" pak), but the members in `compress` are stored zlib-compressed the way
    the disc stores its own (table entry: stored size, then the full size; the game inflates when they differ):
    the rooms shrink to about a third."""
    entries = base.arc.entries
    f = base.arc.f
    f.seek(0)
    hdr = f.read(20)
    count = struct.unpack_from("<I", hdr, 4)[0]
    table = bytearray(f.read(16 * count))
    disc_size = base.arc_size
    pos = append_base = (disc_size + 2047) & ~2047
    blob = bytearray()
    for i, e in enumerate(entries):
        key = e[0].replace("\\", "/").split("/")[-1].lower()
        if key not in replaced:
            continue
        data = replaced[key]
        # port 3301: every member zlib-compressed (the sound pak's ones too, and ones that don't shrink): the game
        # (OpenFile 0x205110) inflates any member whose full-size word isn't 0, so a plain one with it set read as
        # nothing (the hospital loading loop)
        stored = zlib.compress(data, 9)
        pad = (-pos) % 2048
        blob += b"\0" * pad
        pos += pad
        struct.pack_into("<4I", table, 16 * i, sp.u32(table, 16 * i), pos, len(stored), len(data))
        blob += stored
        pos += len(stored)
    prefix = hdr + bytes(table)
    # the archive size twice: word 6 is the one ps2_iso.cpp's openPak checks and uses (0153's writer left it 0)
    head = sp.PAK_MAGIC + struct.pack("<7I4I", 1, disc_size, len(prefix), append_base, len(blob),
                                      append_base + len(blob), append_base + len(blob), content, 0, 0, 0)
    tmp = out_path + ".part"
    with open(tmp, "wb") as w:
        w.write(head)
        w.write(prefix)
        w.write(blob)
    os.replace(tmp, out_path)
    return append_base + len(blob)


def pak_fits(path, disc_arc_size):
    """A 0153 pak made for this disc's SH.ARC (what ps2_iso.cpp's openPak checks first)."""
    try:
        with open(path, "rb") as f:
            h = f.read(48)
    except OSError:
        return False
    return len(h) == 48 and h[:4] == sp.PAK_MAGIC and struct.unpack_from("<2I", h, 4) == (1, disc_arc_size)


def wanted_variant(root, out_dir, disc_arc_size, sound=None):
    """The sound pak the game will use with the current settings (as ps2_iso.cpp picks it, 0153/0156): SH_psp.pak
    when PSP SOUNDS is on (psp_sounds, on unless 0) and it's there, else SH_fixes.pak when PS2 BUG FIXES is on
    (ps2_fixes, on unless 0) and it's there, else none (the disc's). Returns (base pak or None, props pak name)."""
    ini = os.path.join(root, "build", "pc", "sho_pc.ini")
    on = lambda k: _ini_get(ini, k) != "0"
    psp, fixes = os.path.join(out_dir, "SH_psp.pak"), os.path.join(out_dir, "SH_fixes.pak")
    if sound is not None:  # port 3030 (--both-sounds): the one for that sound choice, whatever the settings say
        if sound == "psp" and pak_fits(psp, disc_arc_size):
            return psp, "SH_psp_geo.pak"
        if sound == "fixes" and pak_fits(fixes, disc_arc_size):
            return fixes, "SH_fixes_geo.pak"
        return None, None
    if on("psp_sounds") and pak_fits(psp, disc_arc_size):
        return psp, "SH_psp_geo.pak"
    if on("ps2_fixes") and pak_fits(fixes, disc_arc_size):
        return fixes, "SH_fixes_geo.pak"
    return None, "SH_geo.pak"


def wanted_content(root):
    """What the geometry pak should hold for the current settings: the PSP's whole level meshes when PSP ROOMS is
    on (psp_rooms=1; they include the props), else the props with PSP GEOMETRY on (psp_geometry=1); plus the PSP's
    models with PSP MODELS on (psp_models=1, sho patch 0161). Nothing on: the props (so the options can be switched
    on; the game doesn't use the pak then). ps2_iso.cpp uses the pak only while the settings want what it holds."""
    ini = os.path.join(root, "build", "pc", "sho_pc.ini")
    on = lambda k: _ini_get(ini, k)[:1] == "1"
    c = CONTENT_ROOMS if on("psp_rooms") else CONTENT_PROPS if on("psp_geometry") else 0
    # port 3030: CHARACTER MODELS / ITEM MODELS (the old psp_animations= / psp_models= when the new keys aren't there,
    # as ps2_iso.cpp reads them)
    on2 = lambda k, old: (_ini_get(ini, k) or _ini_get(ini, old))[:1] == "1"
    c |= CONTENT_CHARS if on2("psp_character_models", "psp_animations") else 0
    # port 3307 / 3308: an older sho_pc.ini without them: TRAVIS / MONSTER MODELS follow CHARACTER MODELS
    c |= CONTENT_TRAVIS if on2("psp_travis_model", "psp_character_models") else 0
    c |= CONTENT_MONSTERS if on2("psp_monster_models", "psp_character_models") else 0
    c |= CONTENT_PSP_ANIMS if on("psp_character_animations") else 0
    c |= CONTENT_ITEMS if on2("psp_item_models", "psp_models") else 0
    c |= CONTENT_SKY if on("psp_skydomes") else 0  # sho patch 0169
    c |= CONTENT_TEXTURES if on("psp_textures") else 0  # sho patch 0183
    return c or CONTENT_PROPS


def build(ps2_path, psp_path, base_pak, out_path, log=print, only=None, dry=False, content=CONTENT_PROPS):
    """Writes out_path: the sound pak base_pak (or the disc) plus the PSP props (or rooms), in the 0153 pak format.
    Returns True when written."""
    ps2, members, base_changed = pak_members(ps2_path, base_pak)
    psp = aa.Game(psp_path)
    if not any(n.startswith("cenemybehaviour.") for n in psp.members):
        raise ValueError("%s doesn't look like Silent Hill: Origins (no SH.ARC with its files)" % psp_path)
    changed = port_game(members, psp.members, log, only, content=content)
    if dry or not changed:
        return False
    replaced = {m: members[m]() for m in base_changed}
    replaced.update(changed)
    os.makedirs(os.path.dirname(os.path.abspath(out_path)), exist_ok=True)
    write_pak(ps2, replaced, set(changed), out_path, content)
    # read it back: every changed member as built
    chk = sp.PakView(ps2.arc.f, out_path)
    arc = aa.Arc(chk, chk.size)
    got = {e[0].replace("\\", "/").split("/")[-1].lower(): e for e in arc.entries}
    bad = [m for m in replaced if arc.read(got[m]) != replaced[m]]
    if bad:
        os.remove(out_path)
        raise RuntimeError("read-back mismatch in %s" % ", ".join(bad[:5]))
    log("wrote %s (%d files changed, %.1f MB)" % (out_path, len(replaced), os.path.getsize(out_path) / 1e6))
    return True


def auto(root, force=False, psp_override=None, log=print, check=False, sound=None):
    """Builds the props pak for the current settings next to the PS2 disc (sound\\SH_geo.pak, SH_fixes_geo.pak or
    SH_psp_geo.pak, see wanted_variant) and removes the other two; only when missing or when a source, the settings'
    choice or this tool changed. 0 = fine (also when there's no PSP copy: PSP GEOMETRY stays greyed out).
    check=True (`auto --check`, the launcher's Play, 2026-11-09): builds and removes nothing, only says whether it's
    up to date: 0 = yes (or nothing to build), 3 = out of date, with a line "[geometry] out of date: settings|tools: ..."."""
    import json
    ps2 = find_ps2(root)
    if not ps2:
        log("[geometry] no PS2 disc found (build\\pc\\gamedata, or iso= in sho_pc.ini): PSP GEOMETRY not built")
        return 0
    psp = psp_override or find_psp(root)
    if not psp:
        log("[geometry] no PSP copy found: PSP GEOMETRY stays greyed out")
        return 0
    out_dir = os.path.join(os.path.dirname(os.path.abspath(ps2)), "sound")
    here = os.path.dirname(os.path.abspath(__file__))
    try:
        disc = sp.ArcGame(ps2)
    except (ValueError, OSError) as e:
        log("[geometry] can't read %s: %s" % (ps2, e))
        return 1
    if disc.arc is None:
        log("[geometry] no SH.ARC in %s" % ps2)
        return 1
    base, out_name = wanted_variant(root, out_dir, disc.arc_size, sound)
    if out_name is None:  # port 3030: --both-sounds, and that sound pak isn't there
        return 0
    content = wanted_content(root)
    # port 3030 (GEOMETRY without PSP SOUNDS): the pak for the other sound choice is kept when it holds what the
    # settings want, so PSP SOUNDS can be switched either way without a rebuild (import_psp.bat builds both); paks
    # built for other settings are removed (the game wouldn't use them)
    for other in () if check else ("SH_geo.pak", "SH_fixes_geo.pak", "SH_psp_geo.pak"):
        if other != out_name:
            try:
                keep = json.load(open(os.path.join(out_dir, other + ".stamp"))).get("content") == content
            except (OSError, ValueError, AttributeError):
                keep = False
            for x in () if keep else (other, other + ".stamp"):
                if os.path.isfile(os.path.join(out_dir, x)):
                    os.remove(os.path.join(out_dir, x))
    out = os.path.join(out_dir, out_name)
    st_path = out + ".stamp"
    srcs = {"ps2": ps2, "psp": psp, "geo_compare": os.path.join(here, "geo_compare.py"),
            "sound_port": os.path.join(here, "sound_port.py"), "geo_models": os.path.join(here, "geo_models.py")}
    if base:
        srcs["base"] = base
    try:
        want = source_stamp(os.path.abspath(__file__), srcs)
    except OSError as e:
        log("[geometry] %s: %s" % (out_name, e))
        return 0
    want["content"] = content
    try:
        have = json.load(open(st_path))
    except (OSError, ValueError):
        have = None
    if not force and have is not None and {k: v for k, v in have.items() if k != "pak"} == want \
            and os.path.isfile(out) == bool(have.get("pak")):
        return 0
    if check:  # 2026-11-09: Play no longer builds; the launcher asks, play.bat plays with what's there
        if have is None:
            built = [n for n in ("SH_geo.pak", "SH_fixes_geo.pak", "SH_psp_geo.pak") if os.path.isfile(os.path.join(out_dir, n))]
            why = "settings: %s isn't built (built: %s)" % (out_name, ", ".join(built) or "none")
        elif have.get("content") != content:
            why = "settings: %s was built for other GEOMETRY / ROOMS / CHARACTER MODELS / ITEM MODELS / SKY DOMES / TEXTURES" % out_name
        else:
            why = "tools: %s was built with older tools or other disc files (%s)" % (
                out_name, ", ".join(sorted(k for k in want if have.get(k) != want[k])) or "pak missing")
        log("[geometry] out of date: " + why)
        return 3
    what = [w for bit, w in ((CONTENT_PROPS, "extra props"), (CONTENT_ROOMS, "rooms"), (CONTENT_MODELS, "models"),
                                              (CONTENT_ANIMS, "skeletons and animations"), (CONTENT_SKY, "sky domes"),
                                              (CONTENT_TEXTURES, "textures"), (CONTENT_CHARS, "characters"),
                                              (CONTENT_ITEMS, "item models"), (CONTENT_TRAVIS, "Travis"),
                                              (CONTENT_MONSTERS, "monsters"), (CONTENT_PSP_ANIMS, "animations"))
            if content & bit]
    log("[geometry] building %s with the PSP's %s for the current settings (a few minutes; again only when the PSP "
        "GEOMETRY / ROOMS / CHARACTER MODELS / ITEM MODELS / SKY DOMES / TEXTURES settings change)" % (out_name, " and ".join(what)))
    try:
        if not build(ps2, psp, base, out, log=lambda s: None if s.startswith("  ") else log("[geometry] " + s),
                     content=content):
            if os.path.isfile(out):
                os.remove(out)
        want["pak"] = os.path.isfile(out)
        os.makedirs(out_dir, exist_ok=True)
        json.dump(want, open(st_path, "w"))
    except (ValueError, RuntimeError, OSError, struct.error) as e:
        log("[geometry] %s not built: %s" % (out_name, e))
        return 1
    return 0


def main(argv):
    if argv[:1] == ["auto"]:
        # port 3304: no per-setting geometry paks any more: pak_v2.py builds every option into sound\SH_psp_v2.pak
        # with build() below
        print("[geometry] geo_port.py auto: the PSP data file is made by pak_v2.py now (port 3304); nothing to do")
        return 0
    if argv[:1] == ["auto-v1"]:  # (kept to compare: the old per-setting pak)
        rest = [a for a in argv[1:] if a not in ("--force", "--check", "--both-sounds")]
        kw = dict(force="--force" in argv, psp_override=rest[0] if rest else None, check="--check" in argv)
        if "--both-sounds" in argv:  # port 3030 (import_psp.bat): the settings' pak, then the other sound choice's
            rc = auto(ROOT, **kw)
            for sound in ("psp", "fixes"):
                rc = rc or auto(ROOT, sound=sound, **kw)
            return rc
        return auto(ROOT, **kw)
    import argparse
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("ps2")
    ap.add_argument("psp")
    ap.add_argument("-o", "--out", help="pak to write (default: none, report only)")
    ap.add_argument("--base", help="sound pak to build on (sound\\SH_fixes.pak or SH_psp.pak)")
    ap.add_argument("--only", nargs="*", help="only these zones (lower case)")
    ap.add_argument("--rooms", action="store_true", help="the PSP's whole level meshes (PSP ROOMS), not just the props")
    ap.add_argument("--models", action="store_true", help="also the PSP's models (PSP MODELS)")
    ap.add_argument("--models-only", action="store_true", help="only the PSP's models")
    ap.add_argument("--anims", action="store_true", help="the PSP's models with their own skeletons and animations "
                    "(PSP ANIMATIONS, sho patch 0167; implies --models)")
    ap.add_argument("--sky", action="store_true", help="also the PSP's sky domes (PSP SKY DOMES, sho patch 0169)")
    ap.add_argument("--textures", action="store_true", help="also the PSP's textures (PSP TEXTURES, sho patch 0183)")
    ap.add_argument("--characters", action="store_true", help="the PSP's whole characters (CHARACTER MODELS, port 3030)")
    ap.add_argument("--items", action="store_true", help="the PSP's item models (ITEM MODELS, port 3030)")
    ap.add_argument("-v", action="store_true", help="every zone's details")
    a = ap.parse_args(argv)
    log = print if a.v else (lambda s: None if s.startswith("  ") else print(s))
    build(a.ps2, a.psp, a.base, a.out or "", log=log, only=set(a.only) if a.only else None, dry=not a.out,
          content=(0 if a.models_only else CONTENT_ROOMS if a.rooms else CONTENT_PROPS) |
          (CONTENT_MODELS if a.models or a.models_only or a.anims else 0) |
          (CONTENT_ANIMS if a.anims else 0) | (CONTENT_SKY if a.sky else 0) |
          (CONTENT_TEXTURES if a.textures else 0) | (CONTENT_CHARS if a.characters else 0) |
          (CONTENT_ITEMS if a.items else 0))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
