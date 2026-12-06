#!/usr/bin/env python3
r"""PSP models for the PS2 version (sho patch 0161, PC SETTINGS > PSP > PSP MODELS): the PSP's character and item
models (skinned or not) turned into PS2 native geometry, for geo_port.py (which puts them in the geometry pak).

PS2 model meshes (RW PS2 native, platform 4): per mesh a DMA chain; skinned ones per batch a REF to the vertex
weights (V4-32, the bone in the low 10 bits of each weight: (bone+1)*4, 0 for bone 0 / no weight) + a CNT with
xyz V3-32, uv V2-32, rgba V4-8, normal V3-8 (the last batch's tag a RET), the weights after the chain; unskinned
ones one RET block with all batches. ps2 decode/encode below reproduce the disc's meshes byte for byte (but for
padding bytes). PSP model meshes (platform 10): GE vertex types (u8 weights, up to 8 per vertex, k-th weight = the
k-th bone of the mesh's runs in the skin's split data), unindexed strips.

A clump is converted only when both versions have the same skeleton (frame count, bone count, inverse bind
matrices within 1 cm / 1%); each PS2 geometry takes the PSP geometry on the same frame when that one is native and
has what the PS2 mesh layout needs (normals, weights for skinned ones). The PS2's inverse matrices, plugins and
frames are kept; the PSP's materials, mesh split, bounding sphere and per-bone bounds (0x1101) are used. Weights:
the PSP's 4 biggest, made to add up to 1.
"""
import collections
import struct
NOP, STMOD0, FLUSH, MSCAL0, MSCNT = 0, 0x05000000, 0x11000000, 0x15000000, 0x17000000


def ps2_meshes_of(nat):
    b = nat[12:]
    assert struct.unpack_from("<I", b, 0)[0] == 4
    o, out = 4, []
    while o + 8 <= len(b):
        size, flags = struct.unpack_from("<2I", b, o); o += 8
        out.append((flags, b[o:o + size])); o += size
    return out


def ps2_unpack_len(cmd, num):
    vn, vl = (cmd >> 2) & 3, cmd & 3
    return ((num or 256) * (32 >> vl) * (vn + 1) + 31) // 32 * 4


def ps2_decode(blob):
    """[batch] with batch = {slot: (cmd, num, data)} (slot = unpack addr & 0x3ff), the batch sizes, the end qw of
    the DMA chain and of the referenced data."""
    q, batches, cur, refend = 0, [], {}, 0
    while True:
        tag = struct.unpack_from("<4I", blob, q * 16)
        tid, qwc, addr = (tag[0] >> 28) & 7, tag[0] & 0xFFFF, tag[1]
        if tid == 3:
            up = tag[3]
            cmd, num = (up >> 24) & 0x7F, (up >> 16) & 0xFF
            cur[up & 0x3FF] = (cmd, num, blob[addr * 16:addr * 16 + qwc * 16])
            refend = max(refend, addr + qwc)
            q += 1
            continue
        words = [tag[2], tag[3]] + list(struct.unpack_from("<%dI" % (qwc * 4), blob, (q + 1) * 16))
        i = 0
        while i < len(words):
            w = words[i]; i += 1
            cmd, num = (w >> 24) & 0x7F, (w >> 16) & 0xFF
            if cmd & 0x60 == 0x60:
                ln = ps2_unpack_len(cmd, num) // 4
                cur[w & 0x3FF] = (cmd, num, struct.pack("<%dI" % ln, *words[i:i + ln])); i += ln
            elif cmd in (0x15, 0x17):
                batches.append(cur); cur = {}
        q += 1 + qwc
        if tid in (6, 7):
            return batches, q, refend


# attribute slots: 0 xyz, 1 uv, 2 rgba, 3 normal, 4 skin weights (float, bone code in the low 10 bits)
def ps2_vertices(batches):
    """Strip vertices [(xyz, uv, rgba bytes, normal int8x3, (w0..w3 as u32))] of a mesh (batch overlap removed)."""
    out = []
    for bi, b in enumerate(batches):
        n = b[0][1]
        cols = {}
        for slot, (cmd, num, data) in b.items():
            vn, vl = (cmd >> 2) & 3, cmd & 3
            per = (32 >> vl) * (vn + 1) // 8
            cols[slot] = [data[k * per:(k + 1) * per] for k in range(n)]
        vs = [tuple(cols[s][k] if s in cols else None for s in range(5)) for k in range(n)]
        out += vs if bi == 0 else vs[2:]
    return out


def _attr_data(cols, vn, vl):
    data = b"".join(cols)
    return data + b"\0" * (-len(data) % 4)


def ps2_encode(verts, layout, pad=126):
    """Mesh blob (without its size/flags words) for strip vertices, in a template's layout:
    layout = {'skinned': bool, 'batch': B, 'stcycl': word, 'units': {slot: (cmd, addrbits)}}."""
    B = layout["batch"]
    st = layout["stcycl"]
    units = layout["units"]
    batches, i = [], 0
    while True:
        batches.append(verts[i:i + B])
        if i + B >= len(verts):
            break
        i += B - 2
    inline = [s for s in sorted(units) if s != 4] if layout["skinned"] else sorted(units)

    def payload(bi, bv, last):
        w = []
        for s in inline:
            while len(w) % 4:
                w.append(NOP)
            cmd, ab = units[s]
            w += [NOP, STMOD0, st, (cmd << 24) | ((len(bv) & 0xFF) << 16) | ab]
            data = _attr_data([v[s] for v in bv], 0, 0)
            w += list(struct.unpack("<%dI" % (len(data) // 4), data))
        while len(w) % 4:
            w.append(NOP)
        w += [0x04000000 | len(bv), MSCAL0 if bi == 0 else MSCNT] + ([FLUSH, FLUSH] if last else [NOP, NOP])
        return w
    out = []
    if layout["skinned"]:
        # chain: per batch REF(weights) + CNT(0) + CNT/RET(payload); the weights after the chain
        sizes = [3 + len(payload(bi, bv, bi == len(batches) - 1)) // 4 for bi, bv in enumerate(batches)]
        refbase = sum(sizes)
        cmd, ab = units[4]
        for bi, bv in enumerate(batches):
            last = bi == len(batches) - 1
            p = payload(bi, bv, last)
            out += [0x30000000 | len(bv), refbase + bi * (B - 2), st, (cmd << 24) | ((len(bv) & 0xFF) << 16) | ab]
            out += [0x10000000, 0, 0, 0]
            out += [(0x60000000 if last else 0x10000000) | (len(p) // 4), 0, NOP, NOP] + p
        blob = struct.pack("<%dI" % len(out), *out) + b"".join(v[4] for v in verts)
    else:
        for bi, bv in enumerate(batches):
            out += payload(bi, bv, bi == len(batches) - 1)
        blob = struct.pack("<4I", 0x60000000 | (len(out) // 4), 0, FLUSH, FLUSH) + struct.pack("<%dI" % len(out), *out)
    return blob + b"\xe5" * pad


def ps2_layout_of(blob):
    """The layout of an existing mesh blob (to build new meshes like it)."""
    bs, q, re = ps2_decode(blob)
    b0 = bs[0]
    units = {}
    # the unpack words: find them again with their address bits
    words = struct.unpack_from("<%dI" % (len(blob) // 4), blob)
    stc = None
    for w in words[:4 * q]:
        cmd = (w >> 24) & 0x7F
        if cmd == 0x01 and stc is None:
            stc = w
        if cmd & 0x60 == 0x60 and (w & 0x3FF) in b0 and (w & 0x3FF) not in units and ((w >> 16) & 0xFF) == b0[w & 0x3FF][1]:
            units[w & 0x3FF] = (cmd, w & 0xFFFF)
    return {"skinned": re > 0, "batch": b0[0][1], "stcycl": stc, "units": units}

SIZES = {1: 1, 2: 2, 3: 4}


def vtype_layout(vt):
    """[(name, offset, count, comp size, kind)] and the vertex size of a GE vertex type."""
    tc, col, nrm, pos = vt & 3, (vt >> 2) & 7, (vt >> 5) & 3, (vt >> 7) & 3
    wt, idx, nw = (vt >> 9) & 3, (vt >> 11) & 3, ((vt >> 14) & 7) + 1
    if (vt >> 18) & 7 or vt & (1 << 23):  # morphing or 2D: not read (indexed: psp_meshes)
        return None, 0
    parts = []
    if wt:
        parts.append(("w", SIZES[wt], nw, wt))
    if tc:
        parts.append(("uv", SIZES[tc], 2, tc))
    if col:
        if col != 7:
            return None, 0
        parts.append(("rgba", 4, 1, 7))
    if nrm:
        parts.append(("n", SIZES[nrm], 3, nrm))
    if pos:
        parts.append(("p", SIZES[pos], 3, pos))
    o, big, out = 0, 1, []
    for name, sz, cnt, kind in parts:
        al = 4 if name == "rgba" else sz
        o = (o + al - 1) // al * al
        out.append((name, o, cnt, sz, kind))
        o += sz * cnt
        big = max(big, al)
    return out, (o + big - 1) // big * big


def _read(b, o, cnt, sz, kind, signed=True):
    if kind == 3:
        return struct.unpack_from("<%df" % cnt, b, o)
    if sz == 1:
        return struct.unpack_from("<%d%s" % (cnt, "b" if signed else "B"), b, o)
    return struct.unpack_from("<%d%s" % (cnt, "h" if signed else "H"), b, o)


def psp_meshes(nat, nmeshes, nverts=None):
    """[(vertex list, nweights)] per mesh; vertex = dict(p, uv, n, rgba, w). Indexed meshes (sho patch 0167: GE index
    bits; record word 6 = the mesh's index list, the geometry's nverts vertices shared after all index lists, word 2
    of the first record = where they end) come back as their strips' vertices."""
    if struct.unpack_from("<I", nat, 12)[0] != 0x0A:
        return None
    data0 = 16
    out = []
    recs = [struct.unpack_from("<8I", nat, 24 + 32 * i) for i in range(nmeshes)]
    shared = None
    if any((r[4] >> 11) & 3 for r in recs):
        if nverts is None or not all((r[4] >> 11) & 3 for r in recs) or len({r[4] for r in recs}) != 1:
            return None
        isz = {1: 1, 2: 2}.get((recs[0][4] >> 11) & 3)
        if isz is None:
            return None
        lay, stride = vtype_layout(recs[0][4])
        if lay is None:
            return None
        iend = max(r[6] + r[5] * isz for r in recs)
        # the shared vertices end where the first record's word 2 says (they start 8- or 16-aligned after the
        # index lists, sometimes later)
        vbase = recs[0][2] - nverts * stride if recs[0][2] != 0xFFFFFFFF else (iend + 7) // 8 * 8
        if vbase < iend or data0 + vbase + nverts * stride > len(nat):
            return None
        shared = (vbase, isz)
    for i in range(nmeshes):
        r = recs[i]
        vt, cnt, off = r[4], r[5], r[7]
        lay, stride = vtype_layout(vt)
        if lay is None:
            return None
        if shared:
            fmt = "<%d%s" % (cnt, "B" if shared[1] == 1 else "H")
            order = struct.unpack_from(fmt, nat, data0 + r[6])
            if max(order) >= nverts:
                return None
            off = shared[0]
        else:
            order = range(cnt)
        if r[3] == 3:  # a triangle list (GE prim 3): as one strip, the triangles joined by repeated vertices
            strip = []
            for t in range(0, len(order) - 2, 3):
                a, b, c = order[t], order[t + 1], order[t + 2]
                if strip:
                    strip += [strip[-1], a]
                    if len(strip) % 2:
                        strip.append(a)
                strip += [a, b, c]
            order = strip
        elif r[3] != 4:
            return None
        vs = []
        for k in order:
            o = data0 + off + stride * k
            v = {"_k": k}
            for name, po, c, sz, kind in lay:
                if name == "rgba":
                    v[name] = nat[o + po:o + po + 4]
                elif name == "w":
                    v[name] = _read(nat, o + po, c, sz, kind, signed=False)
                elif name == "uv" and kind != 3:
                    v[name] = tuple(x / (128.0 if sz == 1 else 32768.0) for x in _read(nat, o + po, c, sz, kind, False))
                elif kind != 3:
                    v[name] = tuple(x / (127.0 if sz == 1 else 32767.0) for x in _read(nat, o + po, c, sz, kind))
                else:
                    v[name] = _read(nat, o + po, c, sz, kind)
            vs.append(v)
        out.append((vs, ((vt >> 14) & 7) + 1 if (vt >> 9) & 3 else 0, vt))
    if shared and not (recs[0][4] >> 9) & 3 and recs[0][2] != 0xFFFFFFFF:
        # sho patch 0167: indexed skinned meshes are skinned on the CPU on the PSP: after the shared vertices, per
        # vertex 24 bytes (normal s8 x3 + 1, position f32 x3, weights u8 x4 adding up to 255, bones u8 x4 -- the
        # skeleton's own bone numbers); the positions must be the vertices' own
        sb = data0 + recs[0][2]
        if sb + 24 * nverts <= len(nat):
            pos = [x for x in vtype_layout(recs[0][4])[0] if x[0] == "p"]
            skin = []
            for k in range(nverts):
                q = sb + 24 * k
                skin.append((struct.unpack_from("<3f", nat, q + 4), tuple(nat[q + 16:q + 20]), tuple(nat[q + 20:q + 24])))
            good = bool(pos) and pos[0][4] == 3
            for vs, _, _ in out:
                for v in vs:
                    if not good or max(abs(a - b) for a, b in zip(skin[v["_k"]][0], v["p"])) > 1e-5 or \
                            sum(skin[v["_k"]][1]) not in (254, 255, 256):
                        good = False
                        break
            if good:
                for vs, _, _ in out:
                    for v in vs:
                        v["w"], v["bones"] = skin[v["_k"]][1], skin[v["_k"]][2]
                out = [(vs, 4, vt) for vs, _, vt in out]
    return out


def psp_skin(sk):
    """PSP skin plugin (0x116 payload): bones, inverse matrices, per-mesh bone palettes [[bone for weight k]]."""
    b = sk[12:]
    if struct.unpack_from("<I", b, 0)[0] != 10:
        return None
    nb = b[4]
    inv = [struct.unpack_from("<16f", b, 8 + 64 * i) for i in range(nb)]
    o0 = 8 + 64 * nb
    for extra in (20, 16, 24, 12):  # the counts before the split data (5 words seen on the PSP)
        o = o0 + extra
        if o + 12 > len(b):
            continue
        bl, nm, nr = struct.unpack_from("<3i", b, o)
        if 0 <= nm < 256 and 0 <= nr < 256 and o + 12 + (nb + 2 * (nm + nr) if nm else 0) == len(b):
            break
    else:
        return None
    o += 12
    pal = []
    if nm:
        remap = list(b[o:o + nb]); o += nb
        rc = [tuple(b[o + 2 * i:o + 2 * i + 2]) for i in range(nm)]; o += 2 * nm
        rle = [tuple(b[o + 2 * i:o + 2 * i + 2]) for i in range(nr)]
        # weight k of a mesh's vertices goes with the k-th bone of its runs (checked against the PS2's weights:
        # the remap table is not the order)
        for start, size in rc:
            pal.append([sb + j for sb, n in rle[start:start + size] for j in range(n)])
    return dict(nb=nb, inv=inv, pal=pal, bonelimit=bl)


# ------------------------------------------------------------------------------------------------ clumps

def _gp():
    import geo_port
    return geo_port


def _node_class():
    gp = _gp()

    class MNode(gp.Node):
        CONTAINERS = gp.Node.CONTAINERS | {0x10, 0x0E, 0x1A, 0x0F, 0x14}
    return MNode


def _atomics(clump):
    """[(frame index, geometry index)] of the clump's atomics, in order."""
    return [struct.unpack_from("<2I", a.find(0x01).data) for a in clump.kids if a.cid == 0x14]


def _pairs(c2, c1):
    """(PS2 geometry, PSP geometry) index pairs: atomics on the same frame, in their order there."""
    left = {}
    for fi, gi in _atomics(c1):
        left.setdefault(fi, []).append(gi)
    out = []
    for fi, gi in _atomics(c2):
        if left.get(fi):
            out.append((gi, left[fi].pop(0)))
    return out


def _geoms(clump):
    return [k for k in clump.find(0x1A).kids if k.cid == 0x0F]


def _ps2_skin(sk):
    b = sk[12:]
    if struct.unpack_from("<I", b, 0)[0] != 4:
        return None
    nb, nu, nw = b[4], b[5], b[6]
    inv = [struct.unpack_from("<16f", b, 8 + nu + 64 * i) for i in range(nb)]
    return dict(nb=nb, inv=inv, head=sk[:12])


def _frames(clump):
    return struct.unpack_from("<I", clump.find(0x0E).find(0x01).data)[0]


def _f32(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


def ps2_skin_chunk(head12, inv, used, nweights, counts):
    """PS2 native skin plugin data (0x116 payload, its struct chunk header first)."""
    body = struct.pack("<I4B", 4, len(inv), len(used), nweights, 0) + bytes(used)
    body += b"".join(struct.pack("<16f", *m) for m in inv)
    body += struct.pack("<4I", *counts[:4]) + struct.pack("<3i", 0, 0, 0)
    return struct.pack("<3I", 0x01, len(body), struct.unpack_from("<I", head12, 8)[0]) + body


def _affine_inv(m):
    """inverse of an RW frame matrix (rows right, up, at, pos; row vectors)"""
    a = [r[:3] for r in m[:3]]
    det = (a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
           a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]))
    if abs(det) < 1e-12:
        return None
    c = [[(a[(j + 1) % 3][(i + 1) % 3] * a[(j + 2) % 3][(i + 2) % 3] -
           a[(j + 1) % 3][(i + 2) % 3] * a[(j + 2) % 3][(i + 1) % 3]) / det for j in range(3)] for i in range(3)]
    t = [-sum(m[3][k] * c[k][j] for k in range(3)) for j in range(3)]
    return [c[0] + [0.0], c[1] + [0.0], c[2] + [0.0], t + [1.0]]


def _xf_point(p, m):
    return tuple(sum(p[k] * m[k][j] for k in range(3)) + m[3][j] for j in range(3))


def _xf_normal(n, m):  # (the inverse transpose; the frames seen are scaled uniformly or only turned)
    v = [sum(n[k] * m[k][j] for k in range(3)) for j in range(3)]
    ln = sum(x * x for x in v) ** 0.5
    return tuple(x / ln for x in v) if ln > 1e-9 else tuple(n)


def convert_geometry(g2, g1, log, name, inv=None, full=False, single_bone=None, bone_map=None, xform=None):
    """g2 (PS2 geometry node) rebuilt from g1 (PSP geometry node), in place. True when done. inv: the inverse bind
    matrices to write (the PSP's own skeleton, sho patch 0167); None = the PS2's, after checking the bind pose.
    bone_map (port 3306): PSP bone index -> the PS2 skeleton's, for a PSP mesh put on the PS2's skeleton.
    xform (port 3310): a matrix the PSP's vertices are moved by first (rigid meshes whose PSP frame sits otherwise)."""
    e2, e1 = g2.find(0x03), g1.find(0x03)
    n2, n1 = e2.find(0x510), e1.find(0x510)
    if n2 is None or n1 is None:
        log("  %s: not converted (no native mesh on both)" % name)
        return False
    bm1 = e1.find(0x50E).data
    nm1 = struct.unpack_from("<I", bm1, 4)[0]
    mats1 = [struct.unpack_from("<2I", bm1, 12 + 8 * i) for i in range(nm1)]
    ms = psp_meshes(n1.data, nm1, struct.unpack_from("<I", g1.find(0x01).data, 8)[0])
    if ms is None:
        log("  %s: a PSP mesh with a vertex type not read, kept the PS2's" % name)
        return False
    if xform is not None:  # port 3310
        for vs, _, _ in ms:
            for v in vs:
                if "p" in v:
                    v["p"] = _xf_point(v["p"], xform)
                if "n" in v:
                    v["n"] = _xf_normal(v["n"], xform)
    old = ps2_meshes_of(n2.data)
    if not old:
        log("  %s: not converted (no PS2 mesh to copy the layout from)" % name)
        return False
    lay = ps2_layout_of(old[0][1])
    flags0 = old[0][0]
    sk2, sk1 = e2.find(0x116), e1.find(0x116)
    skinned = lay["skinned"]
    if full and skinned != (sk1 is not None):
        log("  %s: not converted (skinned on one disc only)" % name)
        return False
    if skinned and (sk2 is None or sk1 is None):
        log("  %s: not converted (no skin plugin)" % name)
        return False
    pal = None
    if skinned:
        s1, s2 = psp_skin(sk1.data), _ps2_skin(sk2.data)
        if s1 is None or s2 is None:
            log("  %s: not converted (skin plugin not read)" % name)
            return False
        pal = s1["pal"]
        if single_bone is not None and not pal and all(not nw for _, nw, _ in ms):
            # a skinned PSP mesh without weights (the M1911): every vertex on the one bone the PS2's mesh uses
            for vs, _, _ in ms:
                for v in vs:
                    v["w"] = (1,)
            ms = [(vs, 1, vt) for vs, _, vt in ms]
            pal = [[single_bone]] * len(ms)
        # the bones the PSP mesh uses must sit where the PS2's do (inverse bind matrices within 1 cm / 1%)
        bones = {b for mi, (vs, nw, vt) in enumerate(ms) for v in vs for k, x in enumerate(v.get("w", ()))
                 if x and mi < len(pal) and k < len(pal[mi]) for b in [pal[mi][k]]}
        for b in (bones if not full else ()):
            if b >= len(s2["inv"]) or max(abs(x - y) / max(1.0, abs(x)) for x, y in zip(s1["inv"][b], s2["inv"][b])) > 0.01:
                log("  %s: bone %d's bind pose differs from the PS2's, kept the PS2's mesh" % (name, b))
                return False
        if ms and all(vs and "bones" in vs[0] for vs, _, _ in ms):
            pal = None  # the vertices name their bones themselves (CPU-skinned indexed meshes)
        elif len(pal) != nm1:
            pal = None
            if nm1 > 1 or any(nw > 1 for _, nw, _ in ms):
                log("  %s: PSP skin split data doesn't fit its meshes, kept the PS2's" % name)
                return False
    # the PS2's own rgba (models: all the same, lit at run time)
    rgba = ps2_vertices(ps2_decode(old[0][1])[0])[0][2]
    used, counts, maxw = [], [0, 0, 0, 0], 1
    seen = {}
    blobs = []
    for mi, (vs, nw, vt) in enumerate(ms):
        if "p" not in vs[0] if vs else True:
            log("  %s: not converted (a mesh without positions)" % name)
            return False
        if 3 in lay["units"] and "n" not in vs[0] and not full:
            log("  %s: PSP mesh without normals, kept the PS2's" % name)
            return False
        if skinned and not nw:
            log("  %s: not converted (a skinned mesh without weights)" % name)
            return False
        out = []
        for v in vs:
            p, uv, nrm = v["p"], v.get("uv", (0.0, 0.0)), v.get("n", (0.0, 0.0, 0.0))
            a = [struct.pack("<3f", *p), struct.pack("<2f", *uv), rgba,
                 bytes((max(-127, min(127, int(round(x * 127)) if x == x else 0)) & 0xFF) for x in nrm), None]
            if skinned:
                ws = sorted(((x, k) for k, x in enumerate(v["w"]) if x), reverse=True)[:4]
                tot = float(sum(x for x, _ in ws)) or 1.0
                words = []
                for x, k in ws:
                    if "bones" in v:
                        bone = v["bones"][k]
                    else:
                        bone = pal[mi][k] if pal and k < len(pal[mi]) else (pal[mi][0] if pal and pal[mi] else 0)
                    if bone_map is not None:
                        if bone >= len(bone_map) or bone_map[bone] is None:
                            log("  %s: not converted (a vertex on PSP bone %d, which the PS2's skeleton lacks)" % (name, bone))
                            return False
                        bone = bone_map[bone]
                    if bone not in seen:
                        seen[bone] = len(used)
                        used.append(bone)
                    code = ((bone + 1) << 2) if bone else 0
                    words.append((_f32(x / tot) & ~0x3FF) | code)
                words += [0] * (4 - len(words))
                a[4] = struct.pack("<4I", *words)
                key = (a[0], a[4])
                if key not in seen:
                    seen[key] = 1
                    counts[len(ws) - 1] += 1
                maxw = max(maxw, len(ws))
            out.append(tuple(a))
        blobs.append((flags0, ps2_encode(out, lay)))
    # native data, binmesh, struct counts, materials, skin, per-bone bounds
    inner = struct.pack("<I", 4) + b"".join(struct.pack("<2I", len(b), f) + b for f, b in blobs)
    n2.data = struct.pack("<3I", 0x01, len(inner), struct.unpack_from("<I", n2.data, 8)[0]) + inner
    bmf = struct.unpack_from("<I", e2.find(0x50E).data)[0]
    e2.find(0x50E).data = struct.pack("<3I", bmf, nm1, sum(c for c, _ in mats1)) + \
        b"".join(struct.pack("<2I", c, m) for c, m in mats1)
    st2, st1 = bytearray(g2.find(0x01).data), g1.find(0x01).data
    st2[4:12] = st1[4:12]          # triangles, vertices
    st2[16:32] = st1[16:32]        # bounding sphere
    if xform is not None:  # port 3310: moved and scaled as the vertices
        sx, sy, sz, sr = struct.unpack_from("<4f", st2, 16)
        sc = max(sum(x * x for x in xform[r][:3]) ** 0.5 for r in range(3))
        st2[16:32] = struct.pack("<4f", *(_xf_point((sx, sy, sz), xform) + (sr * sc,)))
    g2.find(0x01).data = bytes(st2)
    g2.kids[[k.cid for k in g2.kids].index(0x08)] = g1.find(0x08)
    if skinned:
        e2.kids[[k.cid for k in e2.kids].index(0x116)].data = ps2_skin_chunk(
            sk2.data[:12], _ps2_skin(sk2.data)["inv"] if inv is None else inv, used, maxw, counts)
    b1 = e1.find(0x1101)
    if b1 is not None and e2.find(0x1101) is not None:
        e2.find(0x1101).data = b1.data
    return True


def same_skeleton(c2, c1):
    if _frames(c2) != _frames(c1):
        return "frames %d / PSP %d" % (_frames(c2), _frames(c1))
    for g2 in _geoms(c2):
        sk2 = g2.find(0x03).find(0x116)
        if sk2 is None:
            continue
        s2 = _ps2_skin(sk2.data)
        for g1 in _geoms(c1):
            sk1 = g1.find(0x03).find(0x116)
            if sk1 is None:
                continue
            s1 = psp_skin(sk1.data)
            if s1 is None or s2 is None:
                return "skin not read"
            if s1["nb"] != s2["nb"]:
                return "bones %d / PSP %d" % (s2["nb"], s1["nb"])
            return None
    return None


def convert_clump(rw2, rw1, log, name):
    """New PS2 clump bytes with the PSP's geometry, or None (and why)."""
    N = _node_class()
    c2, c1 = N.parse(rw2, 0, len(rw2))[0], N.parse(rw1, 0, len(rw1))[0]
    if c2.cid != 0x10 or c1.cid != 0x10:
        return None, "not a clump"
    why = same_skeleton(c2, c1)
    if why:
        return None, "other skeleton (%s)" % why
    g2s, g1s = _geoms(c2), _geoms(c1)
    done = 0
    # port 3310: a rigid PSP mesh whose frame sits otherwise than the PS2's (the golden egg: the PSP's mesh 29 times
    # the PS2's size on a frame scaled by 0.035; on the PS2's frame it came out 29 times too big in the hospital door
    # and the inventory) is moved into the PS2's frame: vertex x PSP frame x inverse(PS2 frame), both in the rest pose
    fw2, fw1 = _bind_worlds(c2), _bind_worlds(c1)
    fr_of2 = {gi: fi for fi, gi in _atomics(c2)}
    fr_of1 = {gi: fi for fi, gi in _atomics(c1)}
    for gi, gj in _pairs(c2, c1):
        if gi >= len(g2s) or gj >= len(g1s):
            continue
        xf = None
        w2, w1 = fw2[fr_of2[gi]], fw1[fr_of1[gj]]
        if g1s[gj].find(0x03).find(0x116) is None and                 max(abs(w1[r][q] - w2[r][q]) for r in range(4) for q in range(3)) > 1e-4:
            i2 = _affine_inv(w2)
            if i2 is None:
                continue
            xf = _mm(w1, i2)
            log("  %s: geometry %d moved into the PS2's frame (PSP frame scale %.3f)" % (
                name, gi, sum(x * x for x in w1[0][:3]) ** 0.5))
        try:
            if convert_geometry(g2s[gi], g1s[gj], log, name, xform=xf):
                done += 1
        except (struct.error, IndexError, KeyError, ValueError) as e:
            log("  %s: geometry %d not converted (%s)" % (name, gi, e))
    if not done:
        return None, "no geometry to convert"
    return c2.bytes(), "%d of %d geometries" % (done, len(g2s))


def material_textures(rw):
    """Texture names the materials of a clump use."""
    N = _node_class()
    c = N.parse(rw, 0, len(rw))[0]
    out = set()
    import geo_compare as gc
    for g in _geoms(c):
        for m in (k for k in g.find(0x08).kids if k.cid == 0x07):
            t = m.find(0x06)
            if t is not None:
                s = [k for k in t.kids if k.cid == 0x02]
                if s:
                    out.add(s[0].data.split(b"\0")[0].decode("latin-1"))
            # MatFX (env map) textures: a texture chunk inside the 0x120 data
            fx = m.find(0x03).find(0x120) if m.find(0x03) is not None and m.find(0x03).kids is not None else None
            if fx is not None:
                d = fx.data
                o = d.find(b"\x06\x00\x00\x00")
                while 0 <= o <= len(d) - 12:
                    sz = struct.unpack_from("<I", d, o + 4)[0]
                    if o + 12 + sz <= len(d):
                        for cid, cs, ce, v in gc.chunks(d, o + 12, o + 12 + sz):
                            if cid == 0x02:
                                nm = d[cs:ce].split(b"\0")[0].decode("latin-1")
                                if nm:
                                    out.add(nm)
                                break
                    o = d.find(b"\x06\x00\x00\x00", o + 4)
    return out


# assets that go with the PSP's skeleton (sho patch 0167): its skeletal and face animations and the animation state
# machine that names them; collision capsules / skeletons are the same bytes on both discs, effects stay the PS2's
FULL_TYPES = ("rwID_HANIMANIMATION", "rwID_DMORPHANIMATION", "rwID_STATETRANSITION")
FULL_TYPES_3306 = ("rwID_DMORPHANIMATION",)  # port 3306: the PS2's skeletal animations and state machines are kept


def convert_member(name, ps2_data, psp_data, ps2_lib, psp_lib, log, full=False):
    """New PS2 member bytes with the PSP's models (and their textures added to its texture dictionary), or None.
    full (sho patch 0167, PSP ANIMATIONS): the PSP's whole models, skeletons and animations; a member is done whole
    or not at all (models and animations must match), else as without full."""
    global LAST_FULL, LAST_TEXTURES
    LAST_FULL = False
    LAST_TEXTURES = set()
    if full:
        out = _convert_member(name, ps2_data, psp_data, ps2_lib, psp_lib, log, True)
        if out is not None:
            LAST_FULL = True
            return out
    return _convert_member(name, ps2_data, psp_data, ps2_lib, psp_lib, log, False)


LAST_FULL = False  # the last convert_member gave the PSP's whole models and animations
LAST_TEXTURES = set()  # sho patch 0183: (lower) names of the textures the last converted models use


def _convert_member(name, ps2_data, psp_data, ps2_lib, psp_lib, log, full):
    gp = _gp()
    import geo_compare as gc
    a, b = gc.Member(name, ps2_data), gc.Member(name, psp_data)
    if not (a.studio and b.studio):
        return None
    psp_clumps = {}
    for g in b.order:
        if b.assets[g]["type"] == "rwID_CLUMP":
            psp_clumps.setdefault(gc.short_path(b.assets[g]).lower(), g)
    new_payloads, textures, notes = {}, set(), []
    for g in a.order:
        x = a.assets[g]
        if x["type"] != "rwID_CLUMP":
            continue
        key = gc.short_path(x).lower()
        if key not in psp_clumps:
            continue
        hdr, rw2 = gp.psp_payload(ps2_data, g)
        rw1 = gp.psp_payload(psp_data, psp_clumps[key])[1]
        try:
            if full:  # port 3306: on the PS2's skeleton (the PS2 game doesn't play the PSP's animations right)
                nb, why = convert_clump_full(rw2, rw1, log, "%s %s" % (name, gc.short_path(x)), onto_ps2=True)
            else:
                nb, why = convert_clump(rw2, rw1, log, "%s %s" % (name, gc.short_path(x)))
        except (struct.error, IndexError, KeyError, ValueError, AttributeError, AssertionError) as e:
            nb, why = None, "%s: %s" % (type(e).__name__, e)
        notes.append("%s: %s" % (gc.short_path(x), why))
        if nb is None:
            if full:
                log("  %s: not the PSP's whole models (%s), trying the PSP meshes alone" % (name, notes[-1]))
                return None
            continue
        new_payloads[g] = hdr + nb
        textures |= material_textures(nb)
    if full and new_payloads:  # port 3306: the face morphs alone (they go with the PSP's face), with a model only
        by_guid = {b.assets[g]["guid"]: g for g in b.order}
        n_anim, missing_anim = 0, []
        for g in a.order:
            x = a.assets[g]
            if x["type"] not in FULL_TYPES_3306:
                continue
            y = by_guid.get(x["guid"])
            if y is None or b.assets[y]["type"] != x["type"]:
                missing_anim.append(x["name"] or x["guid"])
                continue
            new_payloads[g] = gp.psp_payload(ps2_data, g)[0] + gp.psp_payload(psp_data, y)[1]
            n_anim += 1
        if missing_anim:  # (cutscene extras the PSP doesn't have): the PS2's kept
            notes.append("%d with no PSP copy kept the PS2's (%s)" % (len(missing_anim), ", ".join(missing_anim[:3])))
        notes.append("%d animations / state machines the PSP's" % n_anim)
    if not new_payloads:
        log("  %s: no model converted (%s)" % (name, "; ".join(notes)))
        return None
    # textures: the member's own dictionary gets the ones it lacks
    td = next((g for g in a.order if a.assets[g]["type"] == "rwID_TEXDICTIONARY"), None)
    tdb = next((g for g in b.order if b.assets[g]["type"] == "rwID_TEXDICTIONARY"), None)
    if td is not None:
        hdr, txd = gp.psp_payload(ps2_data, td)
        have = {n.lower() for n, s, e in gp.txd_textures(txd)}
        psp_txd = gp.psp_payload(psp_data, tdb)[1] if tdb is not None else b""
        psp_own = {n.lower(): (s, e) for n, s, e in gp.txd_textures(psp_txd)}
        add, missing = [], []
        for t in sorted(textures):
            if t.lower() in have:
                continue
            if t.lower() in ps2_lib.by_name:
                add.append(ps2_lib.chunk(t.lower()))
                have.add(t.lower())
                continue
            pt = None
            if t.lower() in psp_own:
                pt = gp.psp_texture(psp_txd, *psp_own[t.lower()])
            elif t.lower() in psp_lib.by_name:
                src = psp_lib.by_name[t.lower()]
                pt = gp.psp_texture(psp_lib.members[src[0]](), src[1], src[2])
            tmpl = ps2_lib.template(pt["w"], pt["h"], pt["depth"]) if pt else None
            if pt and tmpl is None and pt["depth"] == 4:
                tmpl = ps2_lib.template(pt["w"], pt["h"], 8)
                if tmpl:
                    pt = dict(pt, depth=8, pal=pt["pal"] + [(0, 0, 0, 0)] * 240)
            if tmpl is None:
                missing.append(t)
                continue
            add.append(gp.ps2_texture_chunk(pt, t, tmpl))
            have.add(t.lower())
        if missing:
            log("  %s: textures not found or not convertible: %s" % (name, ", ".join(missing)))
        if add:
            new_payloads[td] = hdr + gp.txd_add(txd, add)
    log("  %s: %s" % (name, "; ".join(notes)))
    global LAST_TEXTURES
    LAST_TEXTURES = {t.lower() for t in textures}  # 0183: geo_port gives them the PSP's pictures where laid out differently
    return gp.rebuild_stream(ps2_data, new_payloads)


# ------------------------------------------------------------------------------------------------ the PSP's own skeleton
# sho patch 0167: the whole PSP character -- its clump (frames, HAnim hierarchy, atomics, materials, geometries) and
# its animations -- in place of the PS2's, for models whose skeleton differs (Travis: 54 frames on the PS2, 44 on the
# PSP). The animations come over as they are: both games register the same keyframe scheme 0x1101 (keyframe size
# 0x24, custom data 0x14, the same stream reader; PS2 0x1E2618 / PSP 0xE1B78), the PS2's own animations just use
# its 0x1103 scheme. Native meshes are rebuilt as PS2 meshes in the layout of a PS2 mesh of the same kind (skinned or
# not), with the PSP's inverse bind matrices; generic (non-native) geometries such as Travis's face, with its delta
# morphs, are read by the PS2's RW as they are.

_TEMPLATES = {}  # 'skinned' / 'rigid' -> (geometry bytes) of a PS2 native geometry, for mesh layout and chunk headers
# atomic "right to render" (0x1F): the PSP's pipeline -> the PS2's (from the same atomics on both discs)
# (PSP skinned: 0x116 1 / with MatFX 0x116 2; rigid with MatFX: 0x120 0; rigid without: none, as on the PS2)
RTR = {(0x116, 1): (0x131, 0x11002), (0x116, 2): (0x131, 0x11013), (0x120, 0): (0x131, 0x1100D)}


def _native(g):
    e = g.find(0x03)
    n = e.find(0x510) if e is not None else None
    return n is not None and len(n.data) >= 16


def remember_templates(clump, into=None):
    """Keep a skinned and a rigid PS2 native geometry of a PS2 clump as layout templates (into: a dict of one's own,
    port 3302; else the shared _TEMPLATES)."""
    into = _TEMPLATES if into is None else into
    for g in _geoms(clump):
        if not _native(g):
            continue
        try:
            ms = ps2_meshes_of(g.find(0x03).find(0x510).data)
            if not ms:
                continue
            lay = ps2_layout_of(ms[0][1])
        except (struct.error, IndexError, KeyError, AssertionError):
            continue
        kind = "skinned" if lay["skinned"] else "rigid"
        if kind == "skinned" and g.find(0x03).find(0x116) is None:
            continue
        into.setdefault(kind, g.bytes())


def convert_clump_full(rw2, rw1, log, name, own_templates=False, onto_ps2=False):
    """The PSP clump with its native meshes rebuilt as PS2 meshes, or None (and why). onto_ps2 (port 3306): the PSP
    meshes put on the PS2's own skeleton (its frames and HAnim hierarchy; skin bones, inverse matrices, per-bone
    bounds and atomics' frames renumbered), so the PS2's own animations drive them. Clumps without a skeleton on
    both (rigid items) are converted as before."""
    N = _node_class()
    c2, c1 = N.parse(rw2, 0, len(rw2))[0], N.parse(rw1, 0, len(rw1))[0]
    if c2.cid != 0x10 or c1.cid != 0x10:
        return None, "not a clump"
    rt = None
    if onto_ps2 and (_skeleton(c2) is not None or _skeleton(c1) is not None):
        rt = skeleton_map(c2, c1)
        if isinstance(rt, str):
            return None, rt
        rt["loose"] = LOOSE_JOINTS.get(name.split(" ")[0].lower(), {})  # port 3310
    # port 3302: the mesh layout (and the vertex colour models keep) of this PS2 clump's own skinned / rigid mesh;
    # only a kind it has none of comes from the shared ones (geo_port.seed_templates: the same for every combination
    # of options; before, the first file converted gave every later one its layout). own_templates (the sky domes):
    # this clump's alone.
    tset = {}
    remember_templates(c2, tset)
    if not own_templates:
        for k, b in _TEMPLATES.items():
            tset.setdefault(k, b)
    gs = _geoms(c1)
    # PSP geometries whose PS2 twin (same frame) is skinned to one bone only
    single = {}
    g2s = _geoms(c2)
    for gi2, gj in _pairs(c2, c1):
        sk = g2s[gi2].find(0x03).find(0x116) if gi2 < len(g2s) else None
        if sk is not None and _native(g2s[gi2]):
            b = sk.data[12:]
            if struct.unpack_from("<I", b, 0)[0] == 4 and b[5] == 1:
                single[gj] = b[8]
    for gi, g1 in enumerate(gs):
        e1 = g1.find(0x03)
        e1.kids = [k for k in e1.kids if k.cid != 0x511]  # a PSP-only plugin (4 bytes)
        if not _native(g1):
            sk = e1.find(0x116)
            if sk is not None:
                fix_generic_skin(sk, g1)
            continue
        kind = "skinned" if e1.find(0x116) is not None else "rigid"
        if kind not in tset:
            return None, "no PS2 %s mesh to copy the layout from" % kind
        tmpl = N.parse(tset[kind], 0, len(tset[kind]))[0]
        inv = None
        sb = single.get(gi)
        if kind == "skinned":
            s1 = psp_skin(e1.find(0x116).data)
            if s1 is None:
                return None, "geometry %d: PSP skin not read" % gi
            inv = s1["inv"]
            if rt:
                if rt["inv2"] is None:
                    return None, "no PS2 skin to take the skeleton's matrices from"
                inv = list(rt["inv2"])
                if sb is not None:  # the PS2 twin's one bone, as the PSP's number (mapped back in convert_geometry)
                    back = {v: k for k, v in enumerate(rt["bones"]) if v is not None}
                    if sb not in back:
                        return None, "geometry %d: its bone is a PS2-only one" % gi
                    sb = back[sb]
        if not convert_geometry(tmpl, g1, log, "%s geometry %d" % (name, gi), inv=inv, full=True,
                                single_bone=sb, bone_map=rt["bones"] if rt else None):
            return None, "geometry %d not converted" % gi
        if rt and kind == "skinned":  # the bones its vertices use (the skin's used list, PS2 numbers)
            b = tmpl.find(0x03).find(0x116).data[12:]
            back = {v: k for k, v in enumerate(rt["bones"]) if v is not None}
            why = bind_fits(rt, s1["inv"], {back[x] for x in b[8:8 + b[5]]} | ({sb} if sb is not None else set()))
            if why:
                return None, "geometry %d: %s" % (gi, why)
        et = tmpl.find(0x03)
        for cid in (0x510, 0x50E, 0x116):
            if et.find(cid) is not None and e1.find(cid) is not None:
                e1.kids[[k.cid for k in e1.kids].index(cid)] = et.find(cid)
        # the binmesh's own flag word (strips) stays the PSP's: the PS2 template's is the same kind
    for a in (k for k in c1.kids if k.cid == 0x14):
        ea = a.find(0x03)
        if ea is None:
            continue
        r = ea.find(0x1F)
        if r is not None and len(r.data) >= 8:
            pid, sub = struct.unpack_from("<2I", r.data)
            if (pid, sub) not in RTR:
                return None, "atomic pipeline 0x%X %d not known" % (pid, sub)
            r.data = struct.pack("<2I", *RTR[(pid, sub)])
    if rt:
        why = put_on_ps2_skeleton(c2, c1, rt)
        if why:
            return None, why
        return c1.bytes(), "the PSP's model on the PS2's skeleton (%d geometries)" % len(gs)
    return c1.bytes(), "the PSP's whole model (%d frames, %d geometries)" % (_frames(c1), len(gs))


# ------------------------------------------------------------------------------------------------ port 3306
# The PSP's HAnim animations (keyframe scheme 0x1101 with flag 0x80, a packed stream the PS2's own never use; the
# PS2's are 0x1103) are not played right by the PS2 game: with CHARACTER MODELS on (3301 onward) Travis wasn't drawn
# and wasn't where the map put him. CHARACTER MODELS now puts the PSP's meshes (and face) on the PS2's own skeleton
# and keeps the PS2's skeletal animations and state machines; the PSP's skeletons use the same node IDs with the same
# parents (Travis: the PS2's 53 nodes less 10 finger bones, IDs 36-45), so it is a renumbering. A character whose
# PSP skeleton has a bone the PS2's lacks (or another parent) keeps the PS2's model whole.

def _hanim(ext):
    """(node id, [(id, index, flags)] when it is the hierarchy root) of a frame's extension, or None"""
    if ext is None:
        return None
    h = ext.find(0x11E)
    if h is None or len(h.data) < 12:
        return None
    ver, nid, n = struct.unpack_from("<3I", h.data, 0)
    nodes = [struct.unpack_from("<3I", h.data, 20 + 12 * k) for k in range(n)] if n else []
    return nid, nodes


def _skeleton(clump):
    """dict(frames: [(parent, node id or None)], nodes: [node id by node index]) or None (no hierarchy)"""
    fl = clump.find(0x0E)
    st = fl.find(0x01).data
    n = struct.unpack_from("<I", st, 0)[0]
    exts = [k for k in fl.kids if k.cid == 0x03]
    frames, nodes = [], None
    for k in range(n):
        parent = struct.unpack_from("<i", st, 4 + 56 * k + 48)[0]
        h = _hanim(exts[k] if k < len(exts) else None)
        frames.append((parent, h[0] if h else None))
        if h and h[1]:
            nodes = [None] * len(h[1])
            for nid, idx, fl_ in h[1]:
                if idx >= len(nodes):
                    return None
                nodes[idx] = nid
    if nodes is None or None in nodes:
        return None
    return dict(frames=frames, nodes=nodes)


def skeleton_map(c2, c1):
    """dict(bones: PSP node index -> PS2 node index, frames: PSP frame -> PS2 frame, inv2: the PS2 skin's inverse
    matrices, nb: PS2 node count), or why not (a str)"""
    k2, k1 = _skeleton(c2), _skeleton(c1)
    if k2 is None or k1 is None:
        return "no HAnim hierarchy on both"
    idx2 = {nid: i for i, nid in enumerate(k2["nodes"])}
    if len(idx2) != len(k2["nodes"]):
        return "PS2 node IDs not unique"
    fr2 = {nid: i for i, (par, nid) in enumerate(k2["frames"]) if nid is not None}
    roots2 = [i for i, (par, nid) in enumerate(k2["frames"]) if nid is None]
    roots1 = [i for i, (par, nid) in enumerate(k1["frames"]) if nid is None]
    if len(roots2) != 1 or len(roots1) != 1:
        return "frames without a bone"
    fmap = []
    for i, (par, nid) in enumerate(k1["frames"]):  # a PSP-only frame (helper nodes such as 10004 / 10005): None,
        fmap.append(roots2[0] if nid is None else fr2.get(nid))  # fine as long as nothing hangs on it
    for i, (par, nid) in enumerate(k1["frames"]):  # the same parents
        if fmap[i] is not None and par >= 0 and k2["frames"][fmap[i]][0] != fmap[par]:
            return "bone %s has another parent" % nid
    inv2 = None
    worlds = _bind_worlds(c2)
    for g in _geoms(c2):
        sk = g.find(0x03).find(0x116)
        if sk is None:
            continue
        s = _ps2_skin(sk.data) if _native(g) else _generic_skin(sk.data, g)
        if s and s["nb"] == len(k2["nodes"]):
            inv2 = s["inv"]
            break
    node_frame = {idx2[nid]: fr2[nid] for nid in k2["nodes"] if nid in fr2}
    return dict(bones=[idx2.get(nid) for nid in k1["nodes"]], frames=fmap, inv2=inv2, nb=len(k2["nodes"]), ids2=k2["nodes"],
                worlds=[worlds[node_frame[j]] if j in node_frame else None for j in range(len(k2["nodes"]))],
                frame_worlds2=worlds, frame_worlds1=_bind_worlds(c1))


def _mm(a, b):
    return [[sum(a[i][k] * b[k][j] for k in range(4)) for j in range(4)] for i in range(4)]


def _bind_worlds(clump):
    """each frame's world matrix in the clump's rest pose (RW rows: right, up, at, pos)"""
    st = clump.find(0x0E).find(0x01).data
    n = struct.unpack_from("<I", st, 0)[0]
    out = []
    for k in range(n):
        v = struct.unpack_from("<12fi", st, 4 + 56 * k)
        m = [[v[0], v[1], v[2], 0.0], [v[3], v[4], v[5], 0.0], [v[6], v[7], v[8], 0.0], [v[9], v[10], v[11], 1.0]]
        out.append(_mm(m, out[v[12]]) if 0 <= v[12] < k else m)
    return out


BIND_TOL = 0.03  # m: how far a PSP joint may be from the PS2's
# port 3310: joints a member's PSP mesh may have further from the PS2's ({member: {node ID: metres}}). The mirror's
# Travis (room 205's reflection, cigccharacter.travismirror) is the PSP's Travis with the torch bone (node 27) put on
# the other side of the chest (24 cm across, not turned) so the reflection holds it on the mirrored side; the PS2's
# mirror Travis keeps it where Travis has it. The torch only rides on that bone (it hangs on the chest and turns with
# it), so the PSP's mesh is kept where the PSP has it (the torch drawn on the mirrored side) and moves with the PS2's
# bone. Before, the whole mirror model fell back to the PS2's, so GRAPHICS MODE PSP showed a PS2 Travis in the mirror
# -- and the bridge, which binds a material's texture by name from the newest dictionary, gave the PSP Travis's face
# the mirror's PS2 Travis_Face picture (laid out for the PS2 head) in that room.
LOOSE_JOINTS = {"cigccharacter.travismirror": {27: 0.30}}


def bind_fits(rt, psp_inv, bones, tol=BIND_TOL):
    """The PSP mesh is skinned with the PS2's inverse matrices: its vertices stay as the PSP has them in its bind pose
    and move with the PS2's bones. A bone turned another way on the PSP doesn't matter then (Travis's head and wrists,
    up to 6 degrees; other costumes more); its joint (the point the mesh turns about) does: every bone the mesh's
    vertices use must have it where the PS2's is (within 3 cm), else why not."""
    for k in sorted(bones):
        if k >= len(psp_inv) or k >= len(rt["bones"]) or rt["bones"][k] is None:
            return "PSP skin bone %d not on the PS2's skeleton" % k
        w = rt["worlds"][rt["bones"][k]]
        if w is None:
            return "bone %d has no frame" % k
        m = psp_inv[k]
        inv = [list(m[r * 4:r * 4 + 3]) + [1.0 if r == 3 else 0.0] for r in range(4)]
        p = _mm(w, inv)
        lim = rt.get("loose", {}).get(rt["ids2"][rt["bones"][k]], tol) if rt.get("ids2") else tol  # port 3310
        if max(abs(p[3][q]) for q in range(3)) > max(tol, lim):
            return "bone %d's joint is %.0f cm from the PS2's" % (k, 100 * max(abs(p[3][q]) for q in range(3)))
    return None


def _generic_skin(d, g):
    """a generic (non-native) skin plugin's parts, or None"""
    if len(d) < 4:
        return None
    nb, nu, mw = d[0], d[1], d[2]
    nv = struct.unpack_from("<I", g.find(0x01).data, 8)[0]
    o = 4 + nu + nv * 20
    if o + nb * 64 > len(d):
        return None
    return dict(nb=nb, nu=nu, mw=mw, nv=nv, used=list(d[4:4 + nu]), idx=d[4 + nu:4 + nu + nv * 4],
                w=d[4 + nu + nv * 4:o], inv=[struct.unpack_from("<16f", d, o + 64 * i) for i in range(nb)],
                tail=d[o + nb * 64:])


def put_on_ps2_skeleton(c2, c1, rt):
    """c1 (the converted PSP clump) given c2's frames and hierarchy; generic skins, per-bone bounds (0x1101) and the
    atomics' frames renumbered. None, or why not."""
    bm = rt["bones"]
    for gi, g in enumerate(_geoms(c1)):
        e = g.find(0x03)
        sk = e.find(0x116)
        if sk is not None and not _native(g):
            s = _generic_skin(sk.data, g)
            if s is None or rt["inv2"] is None:
                return "geometry %d: generic skin not read" % gi
            if any(b >= len(bm) or bm[b] is None for b in set(s["used"])) or max(s["idx"], default=0) >= len(bm):
                return "geometry %d: generic skin bone not on the PS2's skeleton" % gi
            why = bind_fits(rt, s["inv"], set(s["used"]))
            if why:
                return "geometry %d: %s" % (gi, why)
            inv = list(rt["inv2"])
            used = sorted({bm[b] for b in s["used"]})
            sk.data = struct.pack("<4B", rt["nb"], len(used), s["mw"], sk.data[3]) + bytes(used) + \
                bytes(bm[b] if bm[b] is not None else 0 for b in s["idx"]) + s["w"] + b"".join(struct.pack("<16f", *m) for m in inv) + s["tail"]
        b = e.find(0x1101)
        if b is not None and len(b.data) >= 48:  # u32 1, box (6 floats), sphere (4), count, (bone, radius) each
            d = bytearray(b.data)
            n = struct.unpack_from("<I", d, 44)[0]
            if 48 + 8 * n != len(d):
                return "geometry %d: per-bone bounds not read" % gi
            pairs = []
            for k in range(n):
                bone, rad = struct.unpack_from("<If", d, 48 + 8 * k)
                if bone >= len(bm):
                    return "geometry %d: per-bone bounds bone out of range" % gi
                if bm[bone] is not None:  # a PSP-only bone (no vertices on it): left out
                    pairs.append(struct.pack("<If", bm[bone], rad))
            b.data = bytes(d[:44]) + struct.pack("<I", len(pairs)) + b"".join(pairs)
    c1.kids[[k.cid for k in c1.kids].index(0x0E)] = c2.find(0x0E)
    for a in (k for k in c1.kids if k.cid == 0x14):
        st = a.find(0x01)
        fi = struct.unpack_from("<I", st.data, 0)[0]
        if fi >= len(rt["frames"]) or rt["frames"][fi] is None:
            return "an atomic on PSP frame %d, which the PS2's skeleton lacks" % fi
        if fi != 0:  # a model on a bone's frame: that frame must sit where the PS2's does
            w1, w2 = rt["frame_worlds1"][fi], rt["frame_worlds2"][rt["frames"][fi]]
            if max(abs(w1[r][q] - w2[r][q]) for r in range(4) for q in range(3)) > BIND_TOL:
                return "an atomic on frame %d, placed otherwise than the PS2's" % fi
        st.data = struct.pack("<I", rt["frames"][fi]) + st.data[4:]
    return None


def fix_generic_skin(sk, g):
    """Generic skin plugin data (non-native geometry): the split data (PSP matrix palettes) cleared to the PS2's
    empty form (12 zero bytes)."""
    d = sk.data
    nb, nu = d[0], d[1]
    nv = struct.unpack_from("<I", g.find(0x01).data, 8)[0]
    end = 4 + nu + nv * 20 + nb * 64
    if end + 12 <= len(d):
        sk.data = d[:end] + b"\0" * 12


# ------------------------------------------------------------------------------------------------ port 3308
# PSP ANIMATIONS: the PSP's skeletal animations played on the PS2's skeletons. The PSP's (keyframe scheme 0x1101,
# flag 0x80: a packed u16 stream, per channel a position range) are decoded as its BOOT.BIN (0xE0CB4) and the PS2's
# DecodeQuatKeys (0x1E0D70) do, their channels moved from the PSP's node numbers to the PS2's by node ID, and written
# again in the PS2's own scheme 0x1103 (what every PS2 animation uses: 20-byte keys, a 12-bit quaternion, positions as
# u16 in one range per animation; ReadKeyBlock 0x1E0B18 / UnpackKeyPair 0x1E1760). Nodes the PSP's skeleton lacks
# (Travis's 10 finger bones) keep the PS2 animation's own track, stretched to the PSP's length. An animation whose
# channels aren't the whole skeleton on either disc (the upper-body "_SUB" layers) stays the PS2's.

def _q12(v):
    return max(1, min(4095, int(round(v * 2047.0)) + 2048))


def decode_anim_1103(p):
    """(duration, [(prev offset word, time, [x y z w], [x y z])], channels) of a PS2 0x1103 animation chunk, or None"""
    if len(p) < 56:
        return None
    ver, scheme, nk, flags, dur = struct.unpack_from("<4If", p, 12)
    if scheme != 0x1103 or len(p) < 56 + 20 * nk:
        return None
    mn = struct.unpack_from("<3f", p, 32)
    sc = struct.unpack_from("<3f", p, 44)
    pre = [struct.unpack_from("<If", p, 56 + 8 * i) for i in range(nk)]
    o = 56 + 8 * nk
    keys = []
    for i in range(nk):
        w, c, hx, hy, hz = struct.unpack_from("<I4H", p, o + 12 * i)
        parts = [(w >> 20) & 0xFFF, (w >> 8) & 0xFFF, ((w & 0xFF) << 4) | (c >> 12), c & 0xFFF]
        keys.append((pre[i][0], pre[i][1], [(x - 2048) / 2047.0 for x in parts],
                     [h / 65535.0 * sc[k] + mn[k] for k, h in enumerate((hx, hy, hz))]))
    n = next((i for i in range(1, nk) if keys[i][0] == 0x14 * i), None)
    if n is None:
        return None
    return dur, keys, n


def anim_tracks_1103(keys, n):
    """{channel: [(time, q, pos)]} (prev = i - offset / 20), or None"""
    node = []
    for i, k in enumerate(keys):
        if i < n:
            node.append(i)
            continue
        if k[0] % 0x14:
            return None
        prev = i - k[0] // 0x14
        if not 0 <= prev < i:
            return None
        node.append(node[prev])
    tr = {}
    for (off, t, q, p), c in zip(keys, node):
        tr.setdefault(c, []).append((t, q, p))
    return tr


def decode_anim_1101(p):
    """(duration, {channel: [(time, q, pos)]}, channels) of a PSP 0x1101 (flag 0x80) animation chunk, or None"""
    if len(p) < 52:
        return None
    ver, scheme, nk, flags, dur = struct.unpack_from("<4If", p, 12)
    if scheme != 0x1101:
        return None
    total, nch, s1, s2 = struct.unpack_from("<4I", p, 32)
    o = 52
    if nch > 100 or s1 != 24 * nch or o + s1 + s2 > len(p):
        return None
    ranges = [struct.unpack_from("<6f", p, o + 24 * k) for k in range(nch)]
    b = p[o + s1:o + s1 + s2]
    at = [0]

    def rd(fmt):
        v = struct.unpack_from(fmt, b, at[0])[0]
        at[0] += 2
        return v
    recs = [[None, 0, 0, 0, 0, 0, 0] for _ in range(100)]
    tr = {}
    t, dist = 0.0, 0
    for i in range(nk):
        fl = rd("<H")
        if fl & 1:
            tt = rd("<H")
            t = dur if tt == 0xFFFF else tt / 65535.0 * dur
        if fl & 2:
            dist = rd("<h")
        if i < nch:
            r = i
        else:
            r = next((k for k in range(100) if recs[k][0] == i - dist), None)
            if r is None:
                return None
        R = recs[r]
        R[0] = i
        for bit, slot, fmt in ((4, 1, "<h"), (8, 2, "<h"), (0x10, 3, "<h"), (0x40, 4, "<H"), (0x80, 5, "<H"), (0x100, 6, "<H")):
            if fl & bit:
                R[slot] = rd(fmt)
        x, y, z = R[1] / 32767.0, R[2] / 32767.0, R[3] / 32767.0
        w = (max(0.0, 1.0 - x * x - y * y - z * z)) ** 0.5
        if fl & 0x20:
            w = -w
        ln = (x * x + y * y + z * z + w * w) ** 0.5 or 1.0
        rg = ranges[r] if r < nch else (0.0,) * 6
        tr.setdefault(r, []).append((t, [x / ln, y / ln, z / ln, w / ln], [R[4 + c] / 65535.0 * rg[3 + c] + rg[c] for c in range(3)]))
    return dur, tr, nch


def encode_anim_1103(head12, dur, tracks, n, first_words):
    """a 0x1103 animation chunk (its 12-byte chunk header's id and version from head12) of tracks {channel: [(time,
    q, pos)]} for channels 0..n-1; first_words: the prev words of the first n keys (kept as the PS2's)"""
    allp = [p for c in range(n) for _, _, p in tracks[c]]
    mn = [min(p[k] for p in allp) for k in range(3)]
    sc = [(max(p[k] for p in allp) - mn[k]) or 1.0 for k in range(3)]
    order = [(c, 0) for c in range(n)] + [(c, 1) for c in range(n)]
    rest = []
    for c in range(n):
        for j in range(2, len(tracks[c])):
            rest.append((tracks[c][j - 1][0], c, j))
    rest.sort()
    order += [(c, j) for _, c, j in rest]
    index = {}
    keys = []
    for i, (c, j) in enumerate(order):
        index[(c, j)] = i
        t, q, p = tracks[c][j]
        if j == 0:
            word = first_words[c] if c < len(first_words) else 0
        else:
            word = 0x14 * (i - index[(c, j - 1)])
        keys.append((word, t, q, p))
    body = struct.pack("<4If", 0x100, 0x1103, len(keys), 0, dur) + struct.pack("<6f", *(mn + sc))
    body += b"".join(struct.pack("<If", w, t) for w, t, q, p in keys)
    for w, t, q, p in keys:
        a, b_, c_, d = [_q12(v) for v in q]
        word = (a << 20) | (b_ << 8) | (c_ >> 4)
        half = ((c_ & 0xF) << 12) | d
        hs = [max(0, min(65535, int(round((p[k] - mn[k]) / sc[k] * 65535.0)))) for k in range(3)]
        body += struct.pack("<I4H", word, half, *hs)
    cid, _, ver = struct.unpack_from("<3I", head12, 0)
    return struct.pack("<3I", cid, len(body), ver) + body


def _span(tr, dur):
    """a track with keys at 0 and at the duration (RW needs both)"""
    tr = sorted(tr, key=lambda k: k[0])
    if tr[0][0] > 0:
        tr.insert(0, (0.0, tr[0][1], tr[0][2]))
    if tr[-1][0] < dur:
        tr.append((dur, tr[-1][1], tr[-1][2]))
    return [(min(max(t, 0.0), dur), q, p) for t, q, p in tr]


def retarget_anim(p2, p1, ids2, ids1):
    """The PSP animation p1 (0x1101) on the PS2 skeleton as a 0x1103 chunk, or (None, why). ids2 / ids1: node IDs by
    node index of the PS2's / the PSP's skeleton."""
    a = decode_anim_1103(p2)
    if a is None:
        return None, "PS2 animation not read"
    dur2, keys2, n2 = a
    if n2 != len(ids2):
        return None, "PS2 animation on %d of the skeleton's %d nodes" % (n2, len(ids2))
    tr2 = anim_tracks_1103(keys2, n2)
    b = decode_anim_1101(p1)
    if b is None or tr2 is None:
        return None, "PSP animation not read"
    dur1, tr1, n1 = b
    if n1 != len(ids1) or len(tr1) != n1:
        return None, "PSP animation on %d of the skeleton's %d nodes" % (n1, len(ids1))
    k1 = {nid: i for i, nid in enumerate(ids1)}
    out = {}
    for j, nid in enumerate(ids2):
        if nid in k1:
            out[j] = _span(tr1[k1[nid]], dur1)
        else:  # a node only the PS2 has (fingers): its own track, stretched to the PSP's length
            f = dur1 / dur2 if dur2 > 0 else 1.0
            out[j] = _span([(t * f, q, p) for t, q, p in tr2[j]], dur1)
    return encode_anim_1103(p2[:12], dur1, out, n2, [k[0] for k in keys2[:n2]]), None


def _skeleton_ids(data):
    """node IDs by node index of the member's first clump with an HAnim hierarchy, or None"""
    gp = _gp()
    import geo_compare as gc
    m = gc.Member("x", data)
    N = _node_class()
    for g in m.order:
        if m.assets[g]["type"] != "rwID_CLUMP":
            continue
        rw = gp.psp_payload(data, g)[1]
        try:
            sk = _skeleton(N.parse(rw, 0, len(rw))[0])
        except (struct.error, IndexError, KeyError, ValueError, AttributeError):
            sk = None
        if sk:
            return sk["nodes"]
    return None


def convert_anims(name, ps2_data, psp_data, log):
    """New member bytes with the PSP's skeletal animations on the PS2's skeleton (port 3308), or None"""
    gp = _gp()
    import geo_compare as gc
    ids2, ids1 = _skeleton_ids(ps2_data), _skeleton_ids(psp_data)
    if not ids2 or not ids1:
        return None
    if any(nid not in ids2 for nid in ids1):
        log("  %s: animations kept the PS2's (the PSP's skeleton has bones the PS2's lacks)" % name)
        return None
    a, b = gc.Member(name, ps2_data), gc.Member(name, psp_data)
    by_guid = {b.assets[g]["guid"]: g for g in b.order if b.assets[g]["type"] == "rwID_HANIMANIMATION"}
    new, kept = {}, collections.Counter()
    for g in a.order:
        if a.assets[g]["type"] != "rwID_HANIMANIMATION":
            continue
        y = by_guid.get(a.assets[g]["guid"])
        if y is None:
            kept["no PSP copy"] += 1
            continue
        hdr, p2 = gp.psp_payload(ps2_data, g)
        p1 = gp.psp_payload(psp_data, y)[1]
        try:
            nb, why = retarget_anim(p2, p1, ids2, ids1)
        except (struct.error, IndexError, KeyError, ValueError, ZeroDivisionError) as e:
            nb, why = None, "%s: %s" % (type(e).__name__, e)
        if nb is None:
            kept[why] += 1
            continue
        new[g] = hdr + nb
    if not new:
        return None
    log("  %s: %d animations the PSP's%s" % (name, len(new), "".join("; %d kept (%s)" % (v, k) for k, v in kept.items())))
    return gp.rebuild_stream(ps2_data, new)
