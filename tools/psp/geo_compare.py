#!/usr/bin/env python3
"""PS2 vs PSP level geometry check for Silent Hill: Origins (offline, read-only; nothing is changed).

Reads every zone / model file in SH.ARC of both versions (RenderWare Studio streams: 0x716 assets, 0x704 entities),
and reports per file what geometry differs:
  - worlds (rwID_WORLD, the level mesh): triangles, vertices, bounds, sectors, and per texture how much is drawn
    with it and where (bounds of the sectors that use it);
  - models (rwID_CLUMP: props, doors, items, characters): triangles, vertices, textures;
  - placed entities (0x704): ones only one version has (class, models they use, position);
  - collision (rwID_CBSP) sizes.

usage (from the project folder):
  python tools/psp/geo_compare.py <ps2 game> <psp game> [-o out.txt] [--only NAME ...]
  <game> = disc image (.iso), a folder holding SH.ARC (e.g. "PSP Data"), an SH.ARC, or a folder of extracted files.
Needs audio_audit.py next to it (for the ISO / SH.ARC readers).
"""
import os, sys, struct, math, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import audio_audit as aa  # noqa: E402

U32 = struct.Struct("<I")


def u32(b, o):
    return U32.unpack_from(b, o)[0]


def chunks(b, o=0, end=None):
    """RenderWare chunks in b[o:end]: (id, payload start, payload end, version)."""
    end = len(b) if end is None else end
    while o + 12 <= end:
        cid, size, ver = struct.unpack_from("<3I", b, o)
        if size > end - o - 12:
            return
        yield cid, o + 12, o + 12 + size, ver
        o += 12 + size


def child(b, s, e, cid):
    for c in chunks(b, s, e):
        if c[0] == cid:
            return c
    return None


# ------------------------------------------------------------------------------------------------ RW geometry

def read_string(b, s, e):
    return b[s:e].split(b"\0")[0].decode("latin-1")


def read_material(b, s, e):
    tex = ""
    st = child(b, s, e, 0x01)
    textured = u32(b, st[1] + 12) if st and st[2] - st[1] >= 16 else 0
    t = child(b, s, e, 0x06)
    if t:
        strs = [c for c in chunks(b, t[1], t[2]) if c[0] == 0x02]
        if strs:
            tex = read_string(b, strs[0][1], strs[0][2])
    return tex.lower() if tex else ("(untextured)" if not textured else "(no name)")


def read_matlist(b, s, e):
    st = child(b, s, e, 0x01)
    if not st:
        return []
    n = u32(b, st[1])
    idx = [struct.unpack_from("<i", b, st[1] + 4 + 4 * i)[0] for i in range(n)]
    mats = [read_material(b, c[1], c[2]) for c in chunks(b, s, e) if c[0] == 0x07]
    out, k = [], 0
    for i in idx:
        if i < 0:
            out.append(mats[k] if k < len(mats) else "?")
            k += 1
        else:
            out.append(out[i] if i < len(out) else "?")
    return out


def read_binmesh(b, s, e):
    """[(material index, index count)] from a BinMesh PLG (0x50E) in an extension chunk."""
    bm = child(b, s, e, 0x50E)
    if not bm:
        return None, []
    o, end = bm[1], bm[2]
    flags, n, total = struct.unpack_from("<3I", b, o)
    native = (end - o) == 12 + 8 * n
    o += 12
    out = []
    for _ in range(n):
        if o + 8 > end:
            break
        cnt, mat = struct.unpack_from("<2I", b, o)
        out.append((mat, cnt))
        o += 8 + (0 if native else (2 if False else 4) * cnt)
    return flags, out


def tris_from(flags, cnt):
    return max(cnt - 2, 0) if flags == 1 else cnt // 3


class Box:
    def __init__(self):
        self.lo = [1e30] * 3
        self.hi = [-1e30] * 3

    def add(self, a, c):
        for i in range(3):
            self.lo[i] = min(self.lo[i], a[i], c[i])
            self.hi[i] = max(self.hi[i], a[i], c[i])

    def ok(self):
        return self.lo[0] <= self.hi[0]

    def __str__(self):
        if not self.ok():
            return "(none)"
        return "(%.1f %.1f %.1f)-(%.1f %.1f %.1f)" % (*self.lo, *self.hi)


# ------------------------------------------------------------------------------------------------ vertex decoding

# ---- PS2 native (DMA + VIF): positions per batch
def _vif(b, s, e, batches):
    o = s
    while o + 4 <= e:
        code = struct.unpack_from('<I', b, o)[0]; o += 4
        cmd = (code >> 24) & 0x7f; num = (code >> 16) & 0xff; imm = code & 0xffff
        if cmd & 0x60 == 0x60:
            vn, vl = (cmd >> 2) & 3, cmd & 3
            n = num or 256
            size = (n * (32 >> vl) * (vn + 1) + 31) // 32 * 4
            if vl == 0 and vn in (2, 3) and (imm & 0x3ff) in (0, ) or (vl == 0 and vn in (2, 3) and False):
                pass
            if vl == 0 and vn in (2, 3):
                st = 4 * (vn + 1)
                batches.append([struct.unpack_from('<3f', b, o + st * k) for k in range(n) if o + st * k + 12 <= e])
            o += size
        elif cmd == 0x20: o += 4
        elif cmd in (0x30, 0x31): o += 16
        elif cmd == 0x4a: o += (num or 256) * 8
        elif cmd in (0x50, 0x51): o += (imm or 65536) * 16

def ps2_meshes(b, s, e, nmeshes):
    s += 12
    if struct.unpack_from('<I', b, s)[0] != 4:
        return None
    o = s + 4
    out = []
    for m in range(nmeshes):
        if o + 8 > e: break
        size, nop = struct.unpack_from('<2I', b, o); o += 8
        ms, me = o, o + size
        batches = []
        t = ms
        for _ in range(100000):
            if t + 16 > me: break
            lo, hi = struct.unpack_from('<2I', b, t)
            qwc = lo & 0xffff; tid = (lo >> 28) & 7; addr = hi & 0x7fffffff
            _vif(b, t + 8, t + 16, batches)
            if tid in (0, 3):
                _vif(b, ms + addr, ms + addr + 16 * qwc, batches); t += 16
            else:
                _vif(b, t + 16, t + 16 + 16 * qwc, batches); t += 16 + 16 * qwc
            if tid in (0, 6, 7): break
        out.append(batches)
        o = me
    return out

# ---- PSP native: 32-byte table (…, count @+20, data offset @+28), vertex data at payload+16+offset, position last 12 bytes
def psp_meshes(b, s, e, nmeshes, lo, hi):
    s += 12
    if struct.unpack_from('<I', b, s)[0] != 0x0a:
        return None
    tab = s + 12
    recs = [struct.unpack_from('<8I', b, tab + 32 * i) for i in range(nmeshes)]
    offs = sorted(set(r[7] for r in recs))
    data0 = s + 4
    end_all = min([r[2] for r in recs if r[2] > offs[-1]] or [e - data0])
    out = []
    def inside(p, eps=0.05):
        return all(lo[j] - eps <= p[j] <= hi[j] + eps for j in range(3))
    for r in recs:
        cnt, off = r[5], r[7]
        nxt = min([x for x in offs if x > off] or [end_all])
        gap = nxt - off
        best = None
        cands = [st for st in range(12, 68, 4) if cnt * st <= gap]
        cands.sort(key=lambda st: gap - cnt * st)
        for st in cands:
            pts = [struct.unpack_from('<3f', b, data0 + off + st * k + st - 12) for k in range(cnt)]
            if all(inside(p) for p in pts):
                best = pts
                break
        out.append([best] if best else [])
    return out

def strip_tris(batch):
    for i in range(len(batch) - 2):
        a, b_, c = batch[i], batch[i + 1], batch[i + 2]
        u, v = _sub(b_, a), _sub(c, a)
        n = (u[1]*v[2]-u[2]*v[1], u[2]*v[0]-u[0]*v[2], u[0]*v[1]-u[1]*v[0])
        if _dot(n, n) > 1e-12:
            yield a, b_, c

# ---- point to triangle distance
def _sub(a, b): return (a[0]-b[0], a[1]-b[1], a[2]-b[2])
def _dot(a, b): return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]
def pt_tri(p, a, b, c):
    ab, ac, ap = _sub(b, a), _sub(c, a), _sub(p, a)
    d1, d2 = _dot(ab, ap), _dot(ac, ap)
    if d1 <= 0 and d2 <= 0: return _dot(ap, ap)
    bp = _sub(p, b); d3, d4 = _dot(ab, bp), _dot(ac, bp)
    if d3 >= 0 and d4 <= d3: return _dot(bp, bp)
    vc = d1*d4 - d3*d2
    if vc <= 0 and d1 >= 0 and d3 <= 0:
        v = d1/(d1-d3); q = (a[0]+v*ab[0]-p[0], a[1]+v*ab[1]-p[1], a[2]+v*ab[2]-p[2]); return _dot(q, q)
    cp = _sub(p, c); d5, d6 = _dot(ab, cp), _dot(ac, cp)
    if d6 >= 0 and d5 <= d6: return _dot(cp, cp)
    vb = d5*d2 - d1*d6
    if vb <= 0 and d2 >= 0 and d6 <= 0:
        w = d2/(d2-d6); q = (a[0]+w*ac[0]-p[0], a[1]+w*ac[1]-p[1], a[2]+w*ac[2]-p[2]); return _dot(q, q)
    va = d3*d6 - d5*d4
    if va <= 0 and (d4-d3) >= 0 and (d5-d6) >= 0:
        w = (d4-d3)/((d4-d3)+(d5-d6)); bc = _sub(c, b)
        q = (b[0]+w*bc[0]-p[0], b[1]+w*bc[1]-p[1], b[2]+w*bc[2]-p[2]); return _dot(q, q)
    den = 1.0/(va+vb+vc); v = vb*den; w = vc*den
    q = (a[0]+ab[0]*v+ac[0]*w-p[0], a[1]+ab[1]*v+ac[1]*w-p[1], a[2]+ab[2]*v+ac[2]*w-p[2]); return _dot(q, q)

class TriGrid:
    def __init__(self, tris, cell=0.5):
        self.cell = cell; self.g = collections.defaultdict(list)
        for t in tris:
            lo = [min(t[0][j], t[1][j], t[2][j]) for j in range(3)]
            hi = [max(t[0][j], t[1][j], t[2][j]) for j in range(3)]
            if any(hi[j]-lo[j] > 200 for j in range(3)): continue
            r = [range(math.floor(lo[j]/cell), math.floor(hi[j]/cell)+1) for j in range(3)]
            for x in r[0]:
                for y in r[1]:
                    for z in r[2]:
                        self.g[(x, y, z)].append(t)
    def near(self, p, tol):
        c = self.cell; t2 = tol*tol
        k = [math.floor(p[j]/c) for j in range(3)]
        seen = set()
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                for dz in (-1, 0, 1):
                    for t in self.g.get((k[0]+dx, k[1]+dy, k[2]+dz), ()):
                        if id(t) in seen: continue
                        seen.add(id(t))
                        try:
                            if pt_tri(p, *t) <= t2: return True
                        except ZeroDivisionError:
                            pass
        return False

def clusters(points, link=0.6):
    """points: [(pos, label)] -> list of clusters (lists)"""
    cell = link
    g = collections.defaultdict(list)
    for i, (p, _) in enumerate(points):
        g[tuple(math.floor(p[j]/cell) for j in range(3))].append(i)
    seen = [False]*len(points); out = []
    for i in range(len(points)):
        if seen[i]: continue
        stack = [i]; seen[i] = True; cl = []
        while stack:
            k = stack.pop(); cl.append(points[k])
            p = points[k][0]; c = tuple(math.floor(p[j]/cell) for j in range(3))
            for dx in (-1, 0, 1):
                for dy in (-1, 0, 1):
                    for dz in (-1, 0, 1):
                        for m in g.get((c[0]+dx, c[1]+dy, c[2]+dz), ()):
                            if not seen[m]:
                                q = points[m][0]
                                if (p[0]-q[0])**2+(p[1]-q[1])**2+(p[2]-q[2])**2 <= link*link:
                                    seen[m] = True; stack.append(m)
        out.append(cl)
    return out


def read_plain_sector(b, s, e, fmt, nt, nv):
    """non-native world sector (collision worlds): positions + triangles."""
    o = s + 44
    pos = [struct.unpack_from("<3f", b, o + 12 * i) for i in range(nv)]
    o += 12 * nv
    if fmt & 0x10: o += 4 * nv
    if fmt & 0x08: o += 4 * nv
    ntex = (fmt >> 16) & 0xff or (2 if fmt & 0x80 else (1 if fmt & 0x04 else 0))
    o += 8 * nv * ntex
    if o + 8 * nt > e:
        return pos, []
    raw = [struct.unpack_from("<4H", b, o + 8 * i) for i in range(nt)]
    for order in ((1, 2, 3), (0, 1, 2)):
        if all(t[order[0]] < nv and t[order[1]] < nv and t[order[2]] < nv for t in raw):
            return pos, [(pos[t[order[0]]], pos[t[order[1]]], pos[t[order[2]]]) for t in raw]
    return pos, []


def read_world(b, s, e):
    w = {"tris": 0, "verts": 0, "sectors": 0, "box": Box(), "tex": collections.defaultdict(lambda: [0, Box()]),
         "sector_list": [], "shape": [], "points": {}, "undecoded": 0, "format": 0}
    st = child(b, s, e, 0x01)
    if st:
        f = struct.unpack_from("<i3f6I", b, st[1])
        w["tris"], w["verts"], w["format"] = f[4], f[5], f[9]
        if st[2] - st[1] >= 64:
            bb = struct.unpack_from("<6f", b, st[1] + 40)
            w["box"].add(bb[0:3], bb[3:6])
    ml = child(b, s, e, 0x08)
    mats = read_matlist(b, ml[1], ml[2]) if ml else []
    w["mats"] = mats

    def sector(cid, ss, se):
        if cid == 0x0A:
            for c in chunks(b, ss, se):
                if c[0] in (0x09, 0x0A):
                    sector(c[0], c[1], c[2])
        elif cid == 0x09:
            sst = child(b, ss, se, 0x01)
            if not sst:
                return
            base, nt, nv = struct.unpack_from("<3i", b, sst[1])
            bb = struct.unpack_from("<6f", b, sst[1] + 12)
            box = Box()
            box.add(bb[0:3], bb[3:6])
            w["sectors"] += 1
            ext = child(b, ss, se, 0x03)
            used = []
            if ext:
                flags, meshes = read_binmesh(b, ext[1], ext[2])
                nat = child(b, ext[1], ext[2], 0x510)
                if nat:
                    r = ps2_meshes(b, nat[1], nat[2], len(meshes))
                    if r is None:
                        r = psp_meshes(b, nat[1], nat[2], len(meshes), box.lo, box.hi)
                    if r is None:
                        w["undecoded"] += len(meshes)
                    else:
                        for (mat, cnt), batches in zip(meshes, r):
                            name = mats[mat] if mat < len(mats) else "mat%d" % mat
                            if not batches:
                                w["undecoded"] += 1
                            for bt in batches:
                                w["shape"].extend(strip_tris(bt))
                                for q in bt:
                                    w["points"][(round(q[0], 3), round(q[1], 3), round(q[2], 3))] = name
                elif nt and nv:
                    pos, tris = read_plain_sector(b, sst[1], sst[2], w["format"], nt, nv)
                    w["shape"].extend(tris)
                    for q in pos:
                        w["points"][(round(q[0], 3), round(q[1], 3), round(q[2], 3))] = "(collision)"
                for mat, cnt in meshes:
                    name = mats[mat] if mat < len(mats) else "mat%d" % mat
                    t = w["tex"][name]
                    t[0] += tris_from(flags, cnt)
                    t[1].add(box.lo, box.hi)
                    used.append(name)
            w["sector_list"].append((nt, nv, box, tuple(sorted(set(used)))))
    for c in chunks(b, s, e):
        if c[0] in (0x09, 0x0A):
            sector(c[0], c[1], c[2])
    return w


def read_clump(b, s, e):
    m = {"tris": 0, "verts": 0, "geoms": 0, "atomics": 0, "tex": collections.Counter(), "radius": 0.0}
    st = child(b, s, e, 0x01)
    if st:
        m["atomics"] = u32(b, st[1])
    gl = child(b, s, e, 0x1A)
    if gl:
        for g in chunks(b, gl[1], gl[2]):
            if g[0] != 0x0F:
                continue
            m["geoms"] += 1
            gst = child(b, g[1], g[2], 0x01)
            if gst:
                fmt, nt, nv, nm = struct.unpack_from("<4I", b, gst[1])
                m["tris"] += nt
                m["verts"] += nv
                if fmt & 0x01000000 and gst[2] - gst[1] >= 32:
                    r = struct.unpack_from("<f", b, gst[1] + 16 + 12)[0]
                    m["radius"] = max(m["radius"], r)
            gml = child(b, g[1], g[2], 0x08)
            mats = read_matlist(b, gml[1], gml[2]) if gml else []
            ext = child(b, g[1], g[2], 0x03)
            if ext:
                flags, meshes = read_binmesh(b, ext[1], ext[2])
                for mat, cnt in meshes:
                    m["tex"][mats[mat] if mat < len(mats) else "mat%d" % mat] += tris_from(flags, cnt)
    return m


# ------------------------------------------------------------------------------------------------ Studio stream

def asset_header(p):
    """name, guid, type, path, data offset of an 0x716 asset payload."""
    hsize = u32(p, 0)
    o = 4
    nl = u32(p, o)
    name = read_string(p, o + 4, o + 4 + nl)
    o += 4 + nl
    guid = p[o:o + 16].hex()
    o += 16
    tl = u32(p, o)
    typ = read_string(p, o + 4, o + 4 + tl)
    o += 4 + tl
    pl = u32(p, o) if o + 4 <= hsize else 0
    path = read_string(p, o + 4, o + 4 + pl) if pl else ""
    return name, guid, typ, path, hsize + 8


def parse_entity(p):
    recs = []
    o = 4  # u32 0, then records (u32 size incl. 8-byte head, u32 tag, data)
    while o + 8 <= len(p):
        size, tag = struct.unpack_from("<2I", p, o)
        if size < 8 or o + size > len(p):
            break
        recs.append((tag, p[o + 8:o + size]))
        o += size
    ent = {"class": "", "guid": "", "refs": [], "pos": None, "name": ""}
    section = None
    for tag, d in recs:
        if tag == 0x20000000:
            ent["class"] = read_string(d, 0, len(d))
        elif tag == 0x40000000:
            ent["guid"] = d[:16].hex()
        elif tag == 0x80000000:
            section = read_string(d, 0, len(d))
        elif len(d) == 16:
            ent["refs"].append(d.hex())  # asset links (kept if they name an asset of this file)
        elif section == "CSystemCommands" and len(d) == 64 and ent["pos"] is None:
            ent["pos"] = struct.unpack_from("<3f", d, 48)
    return ent


class Member:
    def __init__(self, name, data):
        self.name = name
        self.assets = {}   # guid -> dict
        self.entities = {}
        self.order = []
        self.studio = False
        for cid, s, e, ver in chunks(data):
            p = data[s:e]
            if cid == 0x716:
                self.studio = True
                try:
                    an, guid, typ, path, off = asset_header(p)
                except struct.error:
                    continue
                a = {"name": an, "type": typ, "path": path, "size": len(p) - off, "guid": guid}
                rw = list(chunks(p, off))
                try:
                    if typ == "rwID_WORLD" and rw and rw[0][0] == 0x0B:
                        a["world"] = read_world(p, rw[0][1], rw[0][2])
                    elif typ == "rwID_CLUMP" and rw and rw[0][0] == 0x10:
                        a["clump"] = read_clump(p, rw[0][1], rw[0][2])
                    elif typ == "rwID_RWS":  # a nested stream; animated objects keep their models here
                        cl = [read_clump(p, c[1], c[2]) for c in rw if c[0] == 0x10]
                        if cl:
                            m = cl[0]
                            for x in cl[1:]:
                                for k in ("tris", "verts", "geoms", "atomics"):
                                    m[k] += x[k]
                                m["tex"].update(x["tex"])
                            a["clump"] = m
                except (struct.error, IndexError) as ex:
                    a["error"] = str(ex)
                self.assets[guid] = a
                self.order.append(guid)
            elif cid == 0x704:
                self.studio = True
                ent = parse_entity(p)
                if ent["guid"]:
                    self.entities[ent["guid"]] = ent
        for ent in self.entities.values():
            ent["refs"] = [r for r in ent["refs"] if r in self.assets]

    def label(self, guid):
        a = self.assets.get(guid)
        if not a:
            return None
        base = a["name"] or os.path.basename(a["path"].replace("\\", "/")) or guid[:8]
        return "%s %s" % (a["type"].replace("rwID_", ""), base)


# ------------------------------------------------------------------------------------------------ compare

def short_path(a):
    p = a["path"].replace("\\", "/")
    for cut in ("/Target Resources/", "/Art_Final/"):
        if cut in p:
            p = p.split(cut, 1)[1]
    return a["name"] or p


def fmt_pos(p):
    return "(%.1f %.1f %.1f)" % p if p else "(no position)"


TOL = 0.1        # metres: a point this close to the other version's surface counts as "there too"
MIN_POINTS = 10  # smaller leftovers are just edges that moved a little
MIN_SIZE = 0.3   # metres (largest side of the leftover's box)


def leftovers(pts, other_tris):
    """Groups of points (pos -> texture) that are not on the other version's surface."""
    if not other_tris:
        return None
    grid = TriGrid(other_tris)
    off = [(p, t) for p, t in pts.items() if not grid.near(p, TOL)]
    out = []
    for cl in clusters(off):
        lo = [min(q[0][j] for q in cl) for j in range(3)]
        hi = [max(q[0][j] for q in cl) for j in range(3)]
        out.append((len(cl), lo, hi, collections.Counter(q[1] for q in cl)))
    out.sort(key=lambda c: -c[0])
    return out


def fmt_cluster(c):
    n, lo, hi, tex = c
    return "%d points at (%.1f %.1f %.1f)-(%.1f %.1f %.1f), size %.1f x %.1f x %.1f m, textures %s" % (
        n, *lo, *hi, hi[0] - lo[0], hi[1] - lo[1], hi[2] - lo[2], ", ".join("%s %d" % kv for kv in tex.most_common(4)))


def big(c):
    ext = sorted(c[2][j] - c[1][j] for j in range(3))
    return c[0] >= MIN_POINTS and ext[2] >= MIN_SIZE and ext[1] >= 0.1  # a thin line is a moved edge, not a shape


def rebuilt_on_ps2(c, ps2_points, psp_points):
    """True when the PS2 has its own geometry inside the box of a PSP-only group (the prop was rebuilt, not dropped)."""
    n, lo, hi, tex = c
    m = [min(0.05, 0.25 * (hi[j] - lo[j])) for j in range(3)]
    inside = lambda p: all(lo[j] + m[j] <= p[j] <= hi[j] - m[j] for j in range(3))
    a = sum(1 for p in ps2_points if inside(p))
    b = sum(1 for p in psp_points if inside(p))
    return a >= max(5, 0.3 * b)


def compare_world(A, B, out, totals=None, kind="level mesh"):
    lines = []
    if A["tris"] != B["tris"] or A["verts"] != B["verts"]:
        lines.append("    triangles PS2 %d / PSP %d, vertices PS2 %d / PSP %d" % (A["tris"], B["tris"], A["verts"], B["verts"]))
    if str(A["box"]) != str(B["box"]):
        lines.append("    bounds PS2 %s / PSP %s" % (A["box"], B["box"]))
    for side, W in (("PS2", A), ("PSP", B)):
        if W["undecoded"]:
            lines.append("    %s: %d meshes could not be decoded (left out of the shape check)" % (side, W["undecoded"]))
    if not A["shape"] and not B["shape"]:
        return lines
    if not A["shape"] or not B["shape"]:
        lines.append("    shape check skipped (PS2 %d / PSP %d triangles decoded)" % (len(A["shape"]), len(B["shape"])))
        return lines
    only_psp = leftovers(B["points"], A["shape"]) or []
    only_ps2 = leftovers(A["points"], B["shape"]) or []
    bp, bs = [c for c in only_psp if big(c)], [c for c in only_ps2 if big(c)]
    rebuilt = [c for c in bp if rebuilt_on_ps2(c, A["points"], B["points"])]
    bp = [c for c in bp if c not in rebuilt]
    if bp:
        lines.append("    SHAPES ONLY ON PSP (%d):" % len(bp))
        lines += ["      " + fmt_cluster(c) for c in bp]
        if totals is not None:
            totals["shapes only on PSP (%s)" % kind] += len(bp)
    if rebuilt:
        lines.append("    PSP shapes the PS2 rebuilt in the same place (%d):" % len(rebuilt))
        lines += ["      " + fmt_cluster(c) for c in rebuilt]
        if totals is not None:
            totals["PSP shapes rebuilt on PS2 (%s)" % kind] += len(rebuilt)
    if bs:
        lines.append("    shapes only on PS2 (%d)%s:" % (len(bs), ", biggest 6" if len(bs) > 6 else ""))
        lines += ["      " + fmt_cluster(c) for c in bs[:6]]
        if totals is not None:
            totals["shapes only on PS2 (%s)" % kind] += len(bs)
    small = sum(c[0] for c in only_psp if not big(c))
    if small and lines:
        lines.append("    (plus %d PSP points in small bits under %d points / %.1f m)" % (small, MIN_POINTS, MIN_SIZE))
    return lines


def compare_clump(A, B):
    lines = []
    if abs(A["tris"] - B["tris"]) > max(4, 0.1 * max(A["tris"], B["tris"])):
        lines.append("    triangles PS2 %d / PSP %d, vertices PS2 %d / PSP %d" % (A["tris"], B["tris"], A["verts"], B["verts"]))
    for t in sorted(set(B["tex"]) - set(A["tex"])):
        lines.append("    texture only on PSP: %s (%d tris)" % (t, B["tex"][t]))
    for t in sorted(set(A["tex"]) - set(B["tex"])):
        lines.append("    texture only on PS2: %s (%d tris)" % (t, A["tex"][t]))
    return lines


MARKER_USERS = {"CMapItem", "CMapAnchorPoint", "CPointTrigger", "Waypoint", "CFmaCameraNode"}


def model_desc(m, g):
    x = m.assets[g]
    c = x.get("clump")
    if not c:
        return m.label(g)
    tex = ", ".join(t for t, _ in c["tex"].most_common(5))
    return "%s (%d tris%s)" % (m.label(g), c["tris"], ", " + tex if tex else "")


def match_assets(a, b):
    """Pairs (guid_a, guid_b) by GUID, then by type + name/path for the rest."""
    pairs = [(g, g) for g in a.order if g in b.assets]
    left_a = [g for g in a.order if g not in b.assets]
    left_b = [g for g in b.order if g not in a.assets]
    key = lambda m, g: (m.assets[g]["type"], short_path(m.assets[g]).lower())
    by_key = collections.defaultdict(list)
    for g in left_b:
        by_key[key(b, g)].append(g)
    rest_a = []
    for g in left_a:
        lst = by_key.get(key(a, g))
        if lst:
            pairs.append((g, lst.pop(0)))
        else:
            rest_a.append(g)
    rest_b = [g for lst in by_key.values() for g in lst]
    return pairs, rest_a, rest_b


GEOM_TYPES = ("rwID_WORLD", "rwID_CLUMP", "rwID_CBSP", "rwID_RWS")


def compare_member(name, a, b, out, totals):
    lines = []
    pairs, only_a, only_b = match_assets(a, b)
    for g in only_b:
        x = b.assets[g]
        if x["type"] == "rwID_RWS" and "clump" not in x:
            continue
        if x["type"] in GEOM_TYPES:
            desc = ""
            if "world" in x:
                desc = ", %d tris, %s, textures: %s" % (x["world"]["tris"], x["world"]["box"], " ".join(sorted(x["world"]["tex"])))
            if "clump" in x:
                desc = ", %d tris, textures: %s" % (x["clump"]["tris"], " ".join(sorted(x["clump"]["tex"])))
            users = [e for e in b.entities.values() if g in e["refs"]]
            where = "; used by %s" % ", ".join("%s at %s" % (e["class"], fmt_pos(e["pos"])) for e in users[:6]) if users else ""
            note = ""
            if users and all(e["class"] in MARKER_USERS for e in users) and "clump" in x and set(x["clump"]["tex"]) <= {"(untextured)"}:
                note = "  [untextured helper box for map/trigger markers]"
                totals["PSP-only helper boxes"] += 1
            elif users and all(e["guid"] in a.entities for e in users):
                note = "  [the PS2 file has these same entities; the model is just not stored in this file]"
                totals["PSP-only model copies (entities on both)"] += 1
            else:
                totals["geometry assets only on PSP"] += 1
            lines.append("  only on PSP: %s %s (%d bytes)%s%s%s" % (x["type"], short_path(x), x["size"], desc, where, note))
    seen_paths = collections.Counter(short_path(a.assets[g]) for g in a.order if a.assets[g]["type"] == "rwID_WORLD")
    for g in only_a:
        x = a.assets[g]
        if x["type"] == "rwID_RWS" and "clump" not in x:
            continue
        if x["type"] == "rwID_WORLD" and seen_paths[short_path(x)] > 1:
            totals["PS2 second copies of a level mesh"] += 1
            continue  # the PS2 keeps a 2nd copy of the zone's mesh (one untextured mesh); not a shape difference
        if x["type"] in GEOM_TYPES:
            desc = ""
            if "world" in x:
                desc = ", %d tris, %s" % (x["world"]["tris"], x["world"]["box"])
            if "clump" in x:
                desc = ", %d tris" % x["clump"]["tris"]
            lines.append("  only on PS2: %s %s (%d bytes)%s" % (x["type"], short_path(x), x["size"], desc))
            totals["geometry assets only on PS2"] += 1
    for ga, gb in pairs:
        x, y = a.assets[ga], b.assets[gb]
        sub = []
        if "world" in x and "world" in y:
            coll = all(v == "(collision)" for v in x["world"]["points"].values()) and x["world"]["points"]
            sub = compare_world(x["world"], y["world"], out, totals, "collision" if coll else "level mesh")
            sub = sub if any("SHAPES" in l or "shapes" in l or "bounds" in l for l in sub) else []
            if sub:
                totals["worlds that differ"] += 1
        elif "clump" in x and "clump" in y:
            sub = compare_clump(x["clump"], y["clump"])
            if sub:
                totals["models that differ"] += 1
        elif x["type"] == "rwID_CBSP" and abs(x["size"] - y["size"]) > max(256, 0.1 * max(x["size"], y["size"])):
            sub = ["    collision size PS2 %d / PSP %d bytes" % (x["size"], y["size"])]
            totals["collision that differs"] += 1
        if sub:
            lines.append("  %s %s:" % (x["type"], short_path(x)))
            lines += sub
    # entities
    ea, eb = a.entities, b.entities
    for g in sorted(set(eb) - set(ea), key=lambda g: eb[g]["class"]):
        e = eb[g]
        models = [model_desc(b, r) for r in e["refs"] if "clump" in b.assets[r] or b.assets[r]["type"] == "rwID_WORLD"]
        lines.append("  entity only on PSP: %s at %s%s" % (e["class"], fmt_pos(e["pos"]),
                                                          (" using " + ", ".join(models)) if models else ""))
        totals["entities only on PSP" + (" (with geometry)" if models else "")] += 1
    for g in sorted(set(ea) - set(eb), key=lambda g: ea[g]["class"]):
        e = ea[g]
        models = [model_desc(a, r) for r in e["refs"] if "clump" in a.assets[r] or a.assets[r]["type"] == "rwID_WORLD"]
        lines.append("  entity only on PS2: %s at %s%s" % (e["class"], fmt_pos(e["pos"]),
                                                          (" using " + ", ".join(models)) if models else ""))
        totals["entities only on PS2" + (" (with geometry)" if models else "")] += 1
    for g in sorted(set(ea) & set(eb)):
        pa, pb = ea[g]["pos"], eb[g]["pos"]
        if pa and pb and max(abs(pa[i] - pb[i]) for i in range(3)) > 0.05:
            lines.append("  entity moved: %s PS2 %s -> PSP %s" % (ea[g]["class"], fmt_pos(pa), fmt_pos(pb)))
            totals["entities moved"] += 1
    if lines:
        out.append("== %s" % name)
        out += lines
        out.append("")
        totals["files that differ"] += 1


def load(game, n):
    try:
        return Member(n, game.members[n]())
    except Exception as ex:  # keep going on odd files
        print("  can't read %s: %s" % (n, ex))
        return None


def main(argv):
    args = argv[1:]
    out_path = None
    if "-o" in args:
        i = args.index("-o")
        out_path = args[i + 1]
        del args[i:i + 2]
    only = None
    if "--only" in args:
        i = args.index("--only")
        only = [x.lower() for x in args[i + 1:]]
        del args[i:]
    if len(args) != 2:
        sys.exit(__doc__)
    A, B = aa.Game(args[0]), aa.Game(args[1])
    names_a = {n for n in A.members if "." not in n or n.startswith(("cenemybehaviour", "cplayerbehaviour", "cigc", "cinventoryitemdef", "cnpc"))}
    names_b = {n for n in B.members if "." not in n or n.startswith(("cenemybehaviour", "cplayerbehaviour", "cigc", "cinventoryitemdef", "cnpc"))}
    if only:
        names_a = {n for n in names_a if any(o in n for o in only)}
        names_b = {n for n in names_b if any(o in n for o in only)}
    out = ["PS2: %s\nPSP: %s\n" % (args[0], args[1])]
    totals = collections.Counter()
    oa, ob = sorted(names_a - names_b), sorted(names_b - names_a)
    stats_a, stats_b = collections.Counter(), collections.Counter()
    body = []
    for n in sorted(names_a & names_b):
        a, b = load(A, n), load(B, n)
        if not a or not b or not (a.studio and b.studio):
            continue
        for m, st in ((a, stats_a), (b, stats_b)):
            for x in m.assets.values():
                if "world" in x:
                    st["world triangles"] += x["world"]["tris"]
                    st["worlds"] += 1
                if "clump" in x:
                    st["model triangles"] += x["clump"]["tris"]
                    st["models"] += 1
            st["entities"] += len(m.entities)
        compare_member(A.names.get(n, n), a, b, body, totals)
    out.append("files only on PSP (%d): %s\n" % (len(ob), ", ".join(B.names.get(n, n) for n in ob)))
    out.append("files only on PS2 (%d): %s\n" % (len(oa), ", ".join(A.names.get(n, n) for n in oa)))
    out.append("whole game (files on both): " + ", ".join("%s PS2 %d / PSP %d" % (k, stats_a[k], stats_b[k]) for k in
                                                       ("worlds", "world triangles", "models", "model triangles", "entities")))
    out.append("totals: " + ", ".join("%s %d" % kv for kv in sorted(totals.items())) + "\n")
    out += body
    text = "\n".join(out) + "\n"
    if out_path:
        with open(out_path, "w", encoding="utf-8") as f:
            f.write(text)
        print("wrote %s (%d lines)" % (out_path, text.count("\n")))
        print("\n".join(out[:6]))
    else:
        sys.stdout.write(text)


if __name__ == "__main__":
    main(sys.argv)
