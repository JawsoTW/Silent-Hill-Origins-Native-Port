#!/usr/bin/env python3
"""Port 3040: the icons of sho.exe and launcher.exe, made from the game disc at configure time (nothing from the game
is kept in the patch). Pure Python, no Pillow (llvm-mingw's Python is enough).

  sho.ico       the Jocasta artifact (the inventory item CInventoryItemDef.Key_SA_MommasKey in SH.ARC's
                Inventory.arc): its RenderWare model and texture, drawn from above, ring top left, stem bottom right
  launcher.ico  the Flauros: the game's memory-card icon (MC_Icon.ico in SH.ARC, the pyramid the PS2 browser shows
                for the save), drawn from the front -- the old project's tools/recomp/make_icon.py (patch 0074)

usage: sho_icons.py <game dir (build/pc)> <out dir> [iso]
  The disc: the iso argument, else iso= in <game dir>/sho_pc.ini, else gamedata/Silent Hill Origins.iso, else any
  .iso in gamedata holding SH.ARC. Writes sho.ico / launcher.ico (+ sho.rc / launcher.rc naming them as GLFW_ICON,
  which raylib's GLFW also uses for the window) and a 256 px preview .png of each. Exit 2 (nothing written) without
  a disc: the build goes on without icons. Exit 1 on any error: CMake stops the build (port 3042).
  Only the standard library's builtin modules (math, os, struct, sys): no zlib (port 3042), so it runs on
  llvm-mingw's Python.
"""
import math, os, struct, sys

SEC = 2048


def log(text):
    pass


# ---------------------------------------------------------------- ISO 9660
def iso_files(f):
    f.seek(16 * SEC)
    pvd = f.read(SEC)
    if pvd[1:6] != b"CD001":
        raise ValueError("not an ISO 9660 image")
    out = {}

    def walk(lbn, size, prefix, depth):
        if depth > 16:
            return
        f.seek(lbn * SEC)
        d = f.read(size)
        pos = 0
        while pos < len(d):
            n = d[pos]
            if n == 0:
                pos = (pos // SEC + 1) * SEC
                continue
            r = d[pos:pos + n]
            pos += n
            ext, sz, flags, nl = struct.unpack_from("<I", r, 2)[0], struct.unpack_from("<I", r, 10)[0], r[25], r[32]
            name = r[33:33 + nl]
            if name in (b"\0", b"\1"):
                continue
            name = name.decode("latin-1").split(";")[0].rstrip(".").upper()
            full = prefix + name
            if flags & 2:
                walk(ext, sz, full + "/", depth + 1)
            else:
                out[full] = (ext * SEC, sz)

    root = pvd[156:190]
    walk(struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0], "", 0)
    return out

# ---------------------------------------------------------------- zlib without zlib (port 3042)
# llvm-mingw's Python (the one build.bat uses) has no zlib module, so the archives' zlib members are inflated here
# and the icons' PNGs are written with stored (uncompressed) deflate blocks.
_LBASE = [3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258]
_LEXT = [0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0]
_DBASE = [1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073,
          4097, 6145, 8193, 12289, 16385, 24577]
_DEXT = [0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13]


def _huff_table(lengths):
    """{(length, code): symbol} for canonical Huffman code lengths."""
    counts = [0] * 16
    for n in lengths:
        counts[n] += 1
    counts[0] = 0
    code, nxt = 0, [0] * 16
    for b in range(1, 16):
        code = (code + counts[b - 1]) << 1
        nxt[b] = code
    table = {}
    for sym, n in enumerate(lengths):
        if n:
            table[(n, nxt[n])] = sym
            nxt[n] += 1
    return table


class _Bits:
    def __init__(self, data, pos):
        self.d, self.p, self.buf, self.n = data, pos, 0, 0

    def get(self, k):
        while self.n < k:
            self.buf |= (self.d[self.p] if self.p < len(self.d) else 0) << self.n
            self.p += 1
            self.n += 8
        v = self.buf & ((1 << k) - 1)
        self.buf >>= k
        self.n -= k
        return v

    def sym(self, table):
        code = ln = 0
        while True:
            code = (code << 1) | self.get(1)
            ln += 1
            s = table.get((ln, code))
            if s is not None:
                return s
            if ln > 15:
                raise ValueError("bad deflate code")

    def align(self):
        self.buf, self.n = 0, 0


_FIXED_L = _huff_table([8] * 144 + [9] * 112 + [7] * 24 + [8] * 8)
_FIXED_D = _huff_table([5] * 30)


def inflate(data):
    """zlib stream (2-byte header) -> bytes."""
    if len(data) < 2 or (data[0] & 15) != 8 or ((data[0] << 8) | data[1]) % 31:
        raise ValueError("not a zlib stream")
    bits, out = _Bits(data, 2), bytearray()
    while True:
        final, kind = bits.get(1), bits.get(2)
        if kind == 0:
            bits.align()
            p = bits.p
            n = data[p] | data[p + 1] << 8
            out += data[p + 4:p + 4 + n]
            bits.p = p + 4 + n
        elif kind in (1, 2):
            if kind == 1:
                lt, dt = _FIXED_L, _FIXED_D
            else:
                hlit, hdist, hclen = bits.get(5) + 257, bits.get(5) + 1, bits.get(4) + 4
                order = [16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15]
                cl = [0] * 19
                for i in range(hclen):
                    cl[order[i]] = bits.get(3)
                ct = _huff_table(cl)
                lens = []
                while len(lens) < hlit + hdist:
                    s = bits.sym(ct)
                    if s < 16:
                        lens.append(s)
                    elif s == 16:
                        lens += [lens[-1]] * (3 + bits.get(2))
                    elif s == 17:
                        lens += [0] * (3 + bits.get(3))
                    else:
                        lens += [0] * (11 + bits.get(7))
                lt, dt = _huff_table(lens[:hlit]), _huff_table(lens[hlit:])
            while True:
                s = bits.sym(lt)
                if s < 256:
                    out.append(s)
                elif s == 256:
                    break
                else:
                    s -= 257
                    ln = _LBASE[s] + bits.get(_LEXT[s])
                    ds = bits.sym(dt)
                    dist = _DBASE[ds] + bits.get(_DEXT[ds])
                    start = len(out) - dist
                    if dist >= ln:
                        out += out[start:start + ln]
                    else:
                        for i in range(ln):
                            out.append(out[start + i])
        else:
            raise ValueError("bad deflate block")
        if final:
            return bytes(out)


_CRC = []
for _n in range(256):
    _c = _n
    for _k in range(8):
        _c = (0xEDB88320 ^ (_c >> 1)) if _c & 1 else _c >> 1
    _CRC.append(_c)


def crc32(b):
    c = 0xFFFFFFFF
    for x in b:
        c = _CRC[(c ^ x) & 0xFF] ^ (c >> 8)
    return c ^ 0xFFFFFFFF


def zlib_stored(raw):
    """raw as a zlib stream of stored deflate blocks."""
    out = bytearray(b"\x78\x01")
    for i in range(0, max(len(raw), 1), 65535):
        blk = raw[i:i + 65535]
        out += bytes((1 if i + 65535 >= len(raw) else 0,)) + struct.pack("<HH", len(blk), len(blk) ^ 0xFFFF) + blk
    a, b = 1, 0
    for i in range(0, len(raw), 5552):
        for x in raw[i:i + 5552]:
            a += x
            b += a
        a %= 65521
        b %= 65521
    return bytes(out) + struct.pack(">I", (b << 16) | a)


# ---------------------------------------------------------------- the game's .ARC archives ("A2.0")
def arc_entries(read, size):
    hdr = read(0, 20)
    if len(hdr) < 20:
        return []
    count, _, names_off, names_size = struct.unpack_from("<4I", hdr, 4)
    if not (0 < count < 2_000_000) or names_off + names_size > size:
        return []
    table = read(20, 16 * count)
    names = read(names_off, names_size)
    out = []
    for i in range(count):
        n_off, d_off, sz, raw = struct.unpack_from("<4I", table, 16 * i)
        end = names.find(b"\0", n_off)
        out.append((names[n_off:end].decode("latin-1"), d_off, sz, raw))
    return out


def arc_data(read, e):
    data = read(e[1], e[2])
    if data[:1] == b"\x78":
        try:
            return inflate(data)
        except (ValueError, IndexError, KeyError):
            pass
    return data


def find_icon(f, files):
    wanted = ("mc_icon.ico", "save.ico")
    found = []

    def search(read, size, where, depth):
        for e in arc_entries(read, size):
            low = e[0].lower().replace("\\", "/").split("/")[-1]
            if low in wanted:
                found.append((wanted.index(low), where + "/" + e[0], arc_data(read, e)))
            elif depth < 2 and low.endswith(".arc") and e[2] < 64 * 1024 * 1024:
                inner = arc_data(read, e)
                search(lambda o, n, b=inner: b[o:o + n], len(inner), where + "/" + e[0], depth + 1)

    log("disc files: %d (%s)" % (len(files), ", ".join(sorted(n for n in files if n.endswith(".ARC")))))
    for name, (off, size) in sorted(files.items()):
        if name.split("/")[-1].lower() in wanted:
            f.seek(off)
            found.append((wanted.index(name.split("/")[-1].lower()), name, f.read(size)))
        elif name.endswith(".ARC"):
            def read(o, n, base=off):
                f.seek(base + o)
                return f.read(n)
            n0 = len(found)
            entries = arc_entries(read, size)
            log("%s: %d entries, header %s" % (name, len(entries), read(0, 20).hex()))
            icos = [e[0] for e in entries if e[0].lower().endswith(".ico")]
            if icos:
                log("  .ico files: %s" % ", ".join(icos[:20]))
            search(read, size, name, 0)
            log("  found %d" % (len(found) - n0))
    if not found:
        raise ValueError("no MC_Icon.ico / save.ico on the disc")
    found.sort(key=lambda x: x[0])
    return found[0][1], found[0][2]


# ---------------------------------------------------------------- the PS2 icon model (.ico)
def parse_icon(b):
    magic, shapes, tex_type, _, nverts = struct.unpack_from("<IIIfI", b, 0)
    if magic != 0x010000 or not (1 <= shapes <= 64) or not (3 <= nverts <= 65535):
        raise ValueError("not a PS2 icon (header %08X %d %X %d)" % (magic, shapes, tex_type, nverts))
    pos = 20
    verts = []
    for _ in range(nverts):
        x, y, z, _w = struct.unpack_from("<4h", b, pos)  # the first shape
        pos += 8 * shapes
        pos += 8  # normal
        u, v = struct.unpack_from("<2h", b, pos)
        pos += 4
        r, g, bl, a = b[pos:pos + 4]
        pos += 4
        verts.append((x / 4096.0, y / 4096.0, z / 4096.0, u / 4096.0, v / 4096.0, (r, g, bl)))
    # animation section: header then frames and keys
    amagic, _flen, _speed, _off, nframes = struct.unpack_from("<IIfII", b, pos)
    pos += 20
    for _ in range(nframes):
        _sid, nkeys, _u1, _u2 = struct.unpack_from("<4I", b, pos)
        pos += 16 + 8 * nkeys
    # texture: 128x128 A1B5G5R5, RLE-compressed when bit 3 of the type is set
    tex = None
    if tex_type & 4:
        if tex_type & 8:
            csize = struct.unpack_from("<I", b, pos)[0]
            pos += 4
            src, end, px = pos, pos + csize, []
            while src + 2 <= end and len(px) < 128 * 128:
                code = struct.unpack_from("<H", b, src)[0]
                src += 2
                if code & 0x8000:
                    n = 0x10000 - code  # that many pixels as they are
                    for _ in range(n):
                        px.append(struct.unpack_from("<H", b, src)[0])
                        src += 2
                else:
                    c = struct.unpack_from("<H", b, src)[0]  # one pixel, repeated
                    src += 2
                    px.extend([c] * code)
            px = (px + [0] * (128 * 128))[:128 * 128]
        else:
            # uncompressed: the file ends with it (the animation data before it varies in layout)
            px = list(struct.unpack_from("<%dH" % (128 * 128), b, len(b) - 128 * 128 * 2))
        tex = [((c & 31) * 255 // 31, ((c >> 5) & 31) * 255 // 31, ((c >> 10) & 31) * 255 // 31) for c in px]
    return verts, tex


def render(verts, tex, size):
    """Front view (the PS2 browser's y points down), textured, z-buffered, 3x3 supersampled; RGBA rows."""
    ss = 3
    n = size * ss
    xs, ys = [v[0] for v in verts], [v[1] for v in verts]
    cx, cy = (min(xs) + max(xs)) / 2, (min(ys) + max(ys)) / 2
    extent = max(max(xs) - min(xs), max(ys) - min(ys)) or 1.0
    scale = n * 0.92 / extent
    sign = 1.0
    P = [((v[0] - cx) * scale * sign + n / 2, (v[1] - cy) * scale + n / 2, v[2] * sign, v[3], v[4], v[5]) for v in verts]
    color = [[None] * n for _ in range(n)]
    depth = [[1e30] * n for _ in range(n)]
    for t in range(0, len(P) - 2, 3):
        a, b2, c = P[t], P[t + 1], P[t + 2]
        den = (b2[1] - c[1]) * (a[0] - c[0]) + (c[0] - b2[0]) * (a[1] - c[1])
        if abs(den) < 1e-9:
            continue
        x0, x1 = max(0, int(min(a[0], b2[0], c[0]))), min(n - 1, int(max(a[0], b2[0], c[0])) + 1)
        y0, y1 = max(0, int(min(a[1], b2[1], c[1]))), min(n - 1, int(max(a[1], b2[1], c[1])) + 1)
        for y in range(y0, y1 + 1):
            py = y + 0.5
            for x in range(x0, x1 + 1):
                px = x + 0.5
                w0 = ((b2[1] - c[1]) * (px - c[0]) + (c[0] - b2[0]) * (py - c[1])) / den
                w1 = ((c[1] - a[1]) * (px - c[0]) + (a[0] - c[0]) * (py - c[1])) / den
                w2 = 1 - w0 - w1
                if w0 < 0 or w1 < 0 or w2 < 0:
                    continue
                z = a[2] * w0 + b2[2] * w1 + c[2] * w2
                if z >= depth[y][x]:
                    continue
                depth[y][x] = z
                if tex:
                    u = a[3] * w0 + b2[3] * w1 + c[3] * w2
                    v = a[4] * w0 + b2[4] * w1 + c[4] * w2
                    tx = min(127, max(0, int(u * 128)))
                    ty = min(127, max(0, int(v * 128)))
                    color[y][x] = tex[ty * 128 + tx]
                else:
                    color[y][x] = tuple(int(a[5][k] * w0 + b2[5][k] * w1 + c[5][k] * w2) for k in range(3))
    rows = []
    for y in range(size):
        row = bytearray()
        for x in range(size):
            r = g = bb = cov = 0
            for j in range(ss):
                for i in range(ss):
                    c = color[y * ss + j][x * ss + i]
                    if c:
                        r += c[0]; g += c[1]; bb += c[2]; cov += 1
            if cov:
                row += bytes((r // cov, g // cov, bb // cov, cov * 255 // (ss * ss)))
            else:
                row += b"\0\0\0\0"
        rows.append(bytes(row))
    return rows


def png(rows, size):
    raw = b"".join(b"\0" + r for r in rows)

    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", crc32(t + d))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0)) +
            chunk(b"IDAT", zlib_stored(raw)) + chunk(b"IEND", b""))


def ico(images):
    head = struct.pack("<HHH", 0, 1, len(images))
    offset = 6 + 16 * len(images)
    dirs, blobs = b"", b""
    for size, data in images:
        dirs += struct.pack("<BBBBHHII", size % 256, size % 256, 0, 0, 1, 32, len(data), offset + len(blobs))
        blobs += data
    return head + dirs + blobs



# ---------------------------------------------------------------- SH.ARC members
SIZES = (256, 128, 64, 48, 32, 24, 16)


def arc_member(f, files, member):
    off, size = files["SH.ARC"]

    def read(o, n):
        f.seek(off + o)
        return f.read(n)
    for e in arc_entries(read, size):
        if e[0].lower() == member.lower():
            return arc_data(read, e)
    raise ValueError("%s not in SH.ARC" % member)


# ---------------------------------------------------------------- the game's item models (RenderWare, PS2 native)
# sho.exe's icon: the Jocasta artifact (CInventoryItemDef.Key_SA_MommasKey in SH.ARC's Inventory.arc), drawn from
# above as the inventory shows it. The decoding is tools/psp's (geo_compare.chunks / asset_header, geo_port's PS2
# texture reader, geo_models' PS2 mesh reader), copied here so this script stands alone.

def rw_chunks(b, o=0, end=None):
    end = len(b) if end is None else end
    while o + 12 <= end:
        cid, size, ver = struct.unpack_from("<3I", b, o)
        if size > end - o - 12:
            return
        yield cid, o + 12, o + 12 + size
        o += 12 + size


def rw_kids(b, s, e, cid):
    return [(c, cs, ce) for c, cs, ce in rw_chunks(b, s, e) if c == cid]


def stream_assets(d):
    """[(name, type, RW data)] of an asset stream (0x716 chunks)."""
    out = []
    for cid, s, e in rw_chunks(d):
        if cid != 0x716:
            continue
        p = d[s:e]
        hsize = struct.unpack_from("<I", p, 0)[0]
        o = 4
        nl = struct.unpack_from("<I", p, o)[0]
        name = p[o + 4:o + 4 + nl].split(b"\0")[0].decode("latin-1")
        o += 4 + nl + 16
        tl = struct.unpack_from("<I", p, o)[0]
        typ = p[o + 4:o + 4 + tl].split(b"\0")[0].decode("latin-1")
        out.append((name, typ, p[hsize + 8:]))
    return out


def _swz(x, y, logw):
    X = lambda n: (x >> n) & 1
    Y = lambda n: (y >> n) & 1
    x ^= (Y(1) ^ Y(2)) << 2
    nx = (x & 7) | ((x >> 1) & ~7)
    ny = (y & 1) | ((y >> 1) & ~1)
    return (Y(1) | X(3) << 1) | nx << 2 | ny << (logw - 1 + 2)


def txd_images(d):
    """{texture name (lower case): (w, h, [(r, g, b, a)])} of the 4/8-bit PS2 native textures in a TXD."""
    out = {}
    if len(d) < 12 or struct.unpack_from("<I", d, 0)[0] != 0x16:
        return out
    for cid, s, e in rw_chunks(d, 12, 12 + struct.unpack_from("<I", d, 4)[0]):
        if cid != 0x15:
            continue
        ch = list(rw_chunks(d, s, e))
        if len(ch) < 4 or d[ch[0][1]:ch[0][1] + 4] != b"PS2\0":
            continue
        name = d[ch[1][1]:ch[1][2]].split(b"\0")[0].decode("latin-1").lower()
        sub = list(rw_chunks(d, ch[3][1], ch[3][2]))
        if len(sub) < 2 or sub[0][2] - sub[0][1] != 64:
            continue
        w, h, dep, fmt = struct.unpack_from("<3iH", d, sub[0][1])
        pixsize, palsize = struct.unpack_from("<2I", d, sub[0][1] + 48)
        if fmt not in (0x4504, 0x2504) or dep not in (4, 8):
            continue
        po = sub[1][1]
        img = d[po + 80:po + pixsize]
        raw = d[po + pixsize + 80:po + pixsize + palsize]
        logw = (w - 1).bit_length()
        mask = (1 << (logw + 2)) - 1
        n = 16 if dep == 4 else 256
        cols = [tuple(raw[4 * i:4 * i + 4]) for i in range(n)]
        if n == 256:
            cols = [cols[i ^ 0x18] if (i & 0x18) in (0x08, 0x10) else cols[i] for i in range(256)]
        cols = [(c[0], c[1], c[2], min(255, c[3] * 255 // 128)) if len(c) == 4 else (0, 0, 0, 0) for c in cols]
        px = []
        for y in range(h):
            y0 = y & ~3
            for x in range(w):
                i = (y0 << logw) + (_swz(x, y, logw) & mask)
                if dep == 8:
                    v = img[i] if i < len(img) else 0
                else:
                    v = img[i >> 1] if (i >> 1) < len(img) else 0
                    v = v >> 4 if i & 1 else v & 15
                px.append(cols[v])
        out[name] = (w, h, px)
    return out


def _unpack_len(cmd, num):
    vn, vl = (cmd >> 2) & 3, cmd & 3
    return ((num or 256) * (32 >> vl) * (vn + 1) + 31) // 32 * 4


def ps2_mesh_vertices(blob):
    """Strip vertices [(xyz bytes, uv bytes, rgba bytes, normal bytes)] of a PS2 native mesh's DMA chain."""
    q, batches, cur = 0, [], {}
    while True:
        tag = struct.unpack_from("<4I", blob, q * 16)
        tid, qwc, addr = (tag[0] >> 28) & 7, tag[0] & 0xFFFF, tag[1]
        if tid == 3:
            up = tag[3]
            cur[up & 0x3FF] = ((up >> 24) & 0x7F, (up >> 16) & 0xFF, blob[addr * 16:addr * 16 + qwc * 16])
            q += 1
            continue
        words = [tag[2], tag[3]] + list(struct.unpack_from("<%dI" % (qwc * 4), blob, (q + 1) * 16))
        i = 0
        while i < len(words):
            w = words[i]; i += 1
            cmd, num = (w >> 24) & 0x7F, (w >> 16) & 0xFF
            if cmd & 0x60 == 0x60:
                ln = _unpack_len(cmd, num) // 4
                cur[w & 0x3FF] = (cmd, num, struct.pack("<%dI" % ln, *words[i:i + ln])); i += ln
            elif cmd in (0x15, 0x17):
                batches.append(cur); cur = {}
        q += 1 + qwc
        if tid in (6, 7):
            break
    out = []
    for bi, b in enumerate(batches):
        n = b[0][1]
        cols = {}
        for slot, (cmd, num, data) in b.items():
            vn, vl = (cmd >> 2) & 3, cmd & 3
            per = (32 >> vl) * (vn + 1) // 8
            cols[slot] = [data[k * per:(k + 1) * per] for k in range(n)]
        vs = [tuple(cols[s][k] if s in cols else None for s in range(4)) for k in range(n)]
        out += vs if bi == 0 else vs[2:]
    return out


def clump_triangles(b):
    """[(3 x (xyz, uv, normal), texture name)] of an RW clump with PS2 native geometry, in world space."""
    (_, cs, ce), = [c for c in rw_chunks(b) if c[0] == 0x10][:1]
    fl = rw_kids(b, cs, ce, 0x0E)[0]
    fs = rw_kids(b, fl[1], fl[2], 0x01)[0][1]
    nfr = struct.unpack_from("<I", b, fs)[0]
    frames = [struct.unpack_from("<12fi", b, fs + 4 + 56 * i) for i in range(nfr)]
    ltm = {}

    def world(i):
        if i not in ltm:
            f = frames[i]
            r, p, par = f[:9], f[9:12], f[12]
            if par >= 0:
                pr, pp = world(par)
                r = [sum(r[a * 3 + k] * pr[k * 3 + c] for k in range(3)) for a in range(3) for c in range(3)]
                p = [pp[c] + sum(p[k] * pr[k * 3 + c] for k in range(3)) for c in range(3)]
            ltm[i] = (r, p)
        return ltm[i]
    gl = rw_kids(b, cs, ce, 0x1A)[0]
    geos = rw_kids(b, gl[1], gl[2], 0x0F)
    tris = []
    for _, as_, ae in rw_kids(b, cs, ce, 0x14):
        fi, gi = struct.unpack_from("<2I", b, rw_kids(b, as_, ae, 0x01)[0][1])
        _, gs, ge = geos[gi]
        ml = rw_kids(b, gs, ge, 0x08)[0]
        texnames = []
        for _, ms, me in rw_kids(b, ml[1], ml[2], 0x07):
            tx = rw_kids(b, ms, me, 0x06)
            names = rw_kids(b, tx[0][1], tx[0][2], 0x02) if tx else []
            texnames.append(b[names[0][1]:names[0][2]].split(b"\0")[0].decode("latin-1").lower() if names else None)
        ext = rw_kids(b, gs, ge, 0x03)[0]
        bm = rw_kids(b, ext[1], ext[2], 0x50E)[0][1]
        nmesh = struct.unpack_from("<I", b, bm + 4)[0]
        mats = [struct.unpack_from("<I", b, bm + 12 + 8 * i + 4)[0] for i in range(nmesh)]
        nat = rw_kids(b, ext[1], ext[2], 0x510)[0]
        o = nat[1] + 12 + 4  # struct chunk header, platform 4
        R, P = world(fi)
        for mi in range(nmesh):
            size = struct.unpack_from("<I", b, o)[0]
            vs = ps2_mesh_vertices(b[o + 8:o + 8 + size])
            o += 8 + size
            pts = []
            for xyz, uv, _rgba, nrm in vs:
                x, y, z = struct.unpack_from("<3f", xyz, 0)
                adc = len(xyz) == 16 and struct.unpack_from("<I", xyz, 12)[0] & 0x8000
                u, v = struct.unpack_from("<2f", uv, 0) if uv and len(uv) >= 8 else (0.0, 0.0)
                nx, ny, nz = [c / 127.0 for c in struct.unpack_from("<3b", nrm, 0)] if nrm else (0.0, 0.0, 1.0)
                w = tuple(P[c] + x * R[c] + y * R[3 + c] + z * R[6 + c] for c in range(3))
                n = tuple(nx * R[c] + ny * R[3 + c] + nz * R[6 + c] for c in range(3))
                pts.append((w, (u, v), n, adc))
            tex = texnames[mats[mi]] if mats[mi] < len(texnames) else None
            for i in range(len(pts) - 2):
                if not pts[i + 2][3]:
                    tris.append(((pts[i][:3], pts[i + 1][:3], pts[i + 2][:3]), tex))
    return tris


def render_model(tris, textures, size, yaw, pitch, ss=3):
    """Orthographic view (turned yaw about y, then pitch about x), textured, lit, z-buffered; RGBA rows."""
    n = size * ss
    cy, sy, cp, sp = math.cos(yaw), math.sin(yaw), math.cos(pitch), math.sin(pitch)

    def turn(p):
        x, y, z = p
        x, z = x * cy + z * sy, -x * sy + z * cy
        return x, y * cp - z * sp, y * sp + z * cp
    T = [([(turn(v[0]), v[1], turn(v[2])) for v in t[0]], t[1]) for t in tris]
    xs = [v[0][0] for t in T for v in t[0]]
    ys = [v[0][1] for t in T for v in t[0]]
    cx, cyy = (min(xs) + max(xs)) / 2, (min(ys) + max(ys)) / 2
    sc = n * 0.94 / max(max(xs) - min(xs), max(ys) - min(ys))
    L = (-0.4, 0.5, -0.75)
    ll = math.sqrt(sum(c * c for c in L))
    L = [c / ll for c in L]
    color = [[None] * n for _ in range(n)]
    depth = [[1e30] * n for _ in range(n)]
    for verts, tname in T:
        tex = textures.get(tname or "")
        a, b2, c = [((v[0][0] - cx) * sc + n / 2, -(v[0][1] - cyy) * sc + n / 2, v[0][2], v[1], v[2]) for v in verts]
        den = (b2[1] - c[1]) * (a[0] - c[0]) + (c[0] - b2[0]) * (a[1] - c[1])
        if abs(den) < 1e-9:
            continue
        x0, x1 = max(0, int(min(a[0], b2[0], c[0]))), min(n - 1, int(max(a[0], b2[0], c[0])) + 1)
        y0, y1 = max(0, int(min(a[1], b2[1], c[1]))), min(n - 1, int(max(a[1], b2[1], c[1])) + 1)
        for y in range(y0, y1 + 1):
            py = y + 0.5
            for x in range(x0, x1 + 1):
                px = x + 0.5
                w0 = ((b2[1] - c[1]) * (px - c[0]) + (c[0] - b2[0]) * (py - c[1])) / den
                w1 = ((c[1] - a[1]) * (px - c[0]) + (a[0] - c[0]) * (py - c[1])) / den
                w2 = 1 - w0 - w1
                if w0 < 0 or w1 < 0 or w2 < 0:
                    continue
                z = a[2] * w0 + b2[2] * w1 + c[2] * w2
                if z >= depth[y][x]:
                    continue
                if tex:
                    tw, th, tp = tex
                    u = a[3][0] * w0 + b2[3][0] * w1 + c[3][0] * w2
                    v = a[3][1] * w0 + b2[3][1] * w1 + c[3][1] * w2
                    p = tp[(int(v * th) % th) * tw + int(u * tw) % tw]
                    if p[3] < 64:
                        continue
                else:
                    p = (128, 128, 128)
                nv = [a[4][k] * w0 + b2[4][k] * w1 + c[4][k] * w2 for k in range(3)]
                nl = math.sqrt(sum(q * q for q in nv)) or 1.0
                shade = 0.42 + 0.62 * abs(sum(nv[k] / nl * L[k] for k in range(3)))
                depth[y][x] = z
                color[y][x] = tuple(min(255, int(p[k] * shade)) for k in range(3))
    rows = []
    for y in range(size):
        row = bytearray()
        for x in range(size):
            r = g = bb = cov = 0
            for j in range(ss):
                for i in range(ss):
                    c = color[y * ss + j][x * ss + i]
                    if c:
                        r += c[0]; g += c[1]; bb += c[2]; cov += 1
            row += bytes((r // cov, g // cov, bb // cov, cov * 255 // (ss * ss))) if cov else b"\0\0\0\0"
        rows.append(bytes(row))
    return rows


def jocasta_images(f, files):
    inv = arc_member(f, files, "Inventory.arc")
    item = None
    for e in arc_entries(lambda o, n: inv[o:o + n], len(inv)):
        if e[0] == "CInventoryItemDef.Key_SA_MommasKey":
            item = arc_data(lambda o, n: inv[o:o + n], e)
    if item is None:
        raise ValueError("CInventoryItemDef.Key_SA_MommasKey not in Inventory.arc")
    textures, clump = {}, None
    for name, typ, rw in stream_assets(item):
        if typ == "rwID_TEXDICTIONARY":
            textures.update(txd_images(rw))
        elif typ == "rwID_CLUMP" and clump is None and "shadow" not in name.lower():
            clump = rw
    tris = clump_triangles(clump)
    # seen from above, turned so the ring sits top left and the stem points to the bottom right
    return [(s, png(render_model(tris, textures, s, math.pi / 4, math.pi / 2), s)) for s in SIZES]


# ---------------------------------------------------------------- the disc
def find_iso(game_dir, given):
    cands = []
    if given:
        cands.append(given)
    ini = os.path.join(game_dir, "sho_pc.ini")
    if os.path.isfile(ini):
        for line in open(ini, encoding="utf-8", errors="replace"):
            k, _, v = line.partition("=")
            if k.strip().lower() == "iso" and v.strip():
                p = v.strip().strip('"')
                cands.append(p if os.path.isabs(p) else os.path.join(game_dir, p))
    gd = os.path.join(game_dir, "gamedata")
    cands.append(os.path.join(gd, "Silent Hill Origins.iso"))
    if os.path.isdir(gd):
        cands += [os.path.join(gd, n) for n in sorted(os.listdir(gd)) if n.lower().endswith(".iso")]
    for c in cands:
        if os.path.isfile(c):
            try:
                with open(c, "rb") as f:
                    if "SH.ARC" in iso_files(f):
                        return c
            except (OSError, ValueError, struct.error, IndexError):
                pass
    return None


def main(argv):
    if len(argv) < 3:
        sys.exit(__doc__)
    game_dir, out = argv[1], argv[2]
    iso = find_iso(game_dir, argv[3] if len(argv) > 3 else None)
    if not iso:
        print("icons: no PS2 disc image found (sho_pc.ini iso= or %s): sho.exe / launcher.exe get no icon"
              % os.path.join(game_dir, "gamedata"))
        return 2
    with open(iso, "rb") as f:
        files = iso_files(f)
        game = jocasta_images(f, files)
        where, data = find_icon(f, files)
        verts, tex = parse_icon(data)
        launcher = [(s, png(render(verts, tex, s), s)) for s in SIZES]
    os.makedirs(out, exist_ok=True)
    for name, images in (("sho", game), ("launcher", launcher)):
        with open(os.path.join(out, name + ".ico"), "wb") as o:
            o.write(ico(images))
        with open(os.path.join(out, name + "_icon.png"), "wb") as o:
            o.write(images[0][1])
        with open(os.path.join(out, name + ".rc"), "w") as o:
            o.write('GLFW_ICON ICON "%s.ico"\n' % name)
    print("icons: sho.ico (the Jocasta artifact, Key_SA_MommasKey) and launcher.ico (%s) from %s" % (where, iso))
    return 0


if __name__ == "__main__":
    try:
        code = main(sys.argv)
    except Exception as e:  # port 3042: CMake stops the build on exit code 1 (2 = no disc, the build goes on)
        import traceback
        traceback.print_exc()
        print("icons: FAILED (%s: %s)" % (type(e).__name__, e))
        code = 1
    sys.exit(code)
