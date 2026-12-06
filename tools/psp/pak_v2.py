#!/usr/bin/env python3
r"""PSP data in one file (pak v2, ports 3302-3303): every PSP option's changes to the disc's SH.ARC, built once, each
changed piece stored once (zstd), so any combination of the PSP settings is put together by the game as a file opens
(ps2_iso.cpp) with no rebuild when a setting changes.

Why not the 0153 paks: one pak per combination of settings (rebuilt by play.bat at every change), each holding whole
changed files, most of them the disc's own bytes again: 805 MB for the usual ones (2026-11-24); this file ~75 MB.

How it is made. The options ("dims") and their values:
    sound: 0 the disc's, 1 the bug fixes (sound_port.py fixes), 2 PSP sounds (sound_port.py psp, which has the fixes)
    geo:   0 none, 1 PSP GEOMETRY (props), 2 PSP ROOMS (their whole level meshes; replaces props)
    sky, items, chars, textures: off / on (PSP SKY DOMES, ITEM MODELS, CHARACTER MODELS, PSP TEXTURES)
    travis, monsters, anims: off / on (port 3307: TRAVIS MODEL, MONSTER MODELS, apart from CHARACTER MODELS, which
        keeps the cutscene people and the rooms' animated objects; port 3308: PSP ANIMATIONS)
Each option is built on its own over the plain disc (geo_port.build / sound_port.build, as the 0153 paks are), and
every pair the tools make differently together than stacked (see PAIRS) also as a pair. A file (SH.ARC member) is
split into pieces with an identity (split_member): top-level chunks -- an asset by its GUID, an entity by its GUID
(and its n-th time), others by chunk id and n-th time -- and texture dictionaries into their textures (by name and
n-th time). An option's copy of a file, against the disc's: pieces replaced, added (after the piece before them),
removed (merge). For a combination: start from the disc's pieces; each pair build that differs for this file and whose
two options are both on is merged first; then each single option on (in ORDER), unless one of its pairs was used.
The result is a list of byte runs: from the disc's file (unpacked) or from a stored piece ("blob"); the headers of
rebuilt containers (texture dictionaries and their assets) are small blobs too.

File (little endian), sound\SH_psp_v2.pak:
    head 96 bytes: "SHP2", u32 version 1, disc SH.ARC size, its entry count, compression (1 zstd, 2 zlib),
        members, recipes, runs, blobs, options present (bit n = ORDER[n] had changes), then u64 offsets of: members,
        recipes, runs, blobs, blob data; zeros to 96
    members: per changed file 8 + 4*slots bytes: u32 SH.ARC entry index, u16 dims it depends on (bit 0 sound,
        1 geo, 2 sky, 3 items, 4 chars, 5 textures, 6 travis, 7 monsters, 8 anims), u16 slots, then a recipe per
        combination of those dims (sound and geo 3 values, the others 2, the lowest dim fastest); 0xFFFFFFFF = the
        disc's file as it is
    recipes: u32 first run, u32 runs, u64 the file's size
    runs: u32 blob (0xFFFFFFFF = the disc's file, unpacked), u32 offset, u32 length
    blobs: u64 offset in the file, u32 stored size, u32 size
usage: pak_v2.py auto [<psp game>] [--force] [--check]   what Import PSP Files / play.bat run (see auto)
       pak_v2.py build <ps2 game> <psp game> -o <out> [--work <folder of option paks>] [--jobs N]
       pak_v2.py check <ps2 game> <v2 file> <reference pak> sound=N geo=N [sky] [items] [chars] [textures]
"""
import os, sys, struct, hashlib, collections, time, zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import audio_audit as aa  # noqa: E402
import geo_compare as gc  # noqa: E402
import sound_port as sp  # noqa: E402
import geo_port as gp  # noqa: E402

MAGIC = b"SHP2"
DIMS = ("sound", "geo", "sky", "items", "chars", "textures", "travis", "monsters", "anims")  # port 3307 / 3308: + 3
RADIX = (3, 3, 2, 2, 2, 2, 2, 2, 2)
ORDER = (("sound", 1), ("sound", 2), ("geo", 1), ("geo", 2), ("sky", 1), ("items", 1), ("chars", 1), ("textures", 1),
         ("travis", 1), ("monsters", 1), ("anims", 1))
# option builds: (dim, value) -> geo_port content / sound_port kind
SINGLES = {("sound", 1): "fixes", ("sound", 2): "psp", ("geo", 1): gp.CONTENT_PROPS, ("geo", 2): gp.CONTENT_ROOMS,
           ("sky", 1): gp.CONTENT_SKY, ("items", 1): gp.CONTENT_ITEMS, ("chars", 1): gp.CONTENT_CHARS,
           ("textures", 1): gp.CONTENT_TEXTURES, ("travis", 1): gp.CONTENT_TRAVIS,
           ("monsters", 1): gp.CONTENT_MONSTERS, ("anims", 1): gp.CONTENT_PSP_ANIMS}
PAIRS = ((("geo", 1), ("sky", 1)), (("geo", 2), ("sky", 1)), (("geo", 1), ("textures", 1)),
         (("geo", 2), ("textures", 1)), (("sky", 1), ("textures", 1)), (("items", 1), ("textures", 1)),
         (("chars", 1), ("textures", 1)), (("travis", 1), ("textures", 1)), (("monsters", 1), ("textures", 1)))


def _ext_zstd():
    for p in (os.path.join(gp.ROOT, ".tools", "pyzstd"),):
        if os.path.isdir(p) and p not in sys.path:
            sys.path.insert(0, p)
    try:
        import zstandard
        return zstandard
    except ImportError:
        return None


# ------------------------------------------------------------------------------------------------ pieces

def txd_split(d):
    """a plain texture dictionary: dict(ver, st (its struct chunk), items [(identity, bytes)], tail), or None"""
    if len(d) < 24 or struct.unpack_from("<I", d, 0)[0] != 0x16:
        return None
    ver = struct.unpack_from("<I", d, 8)[0]
    end = 12 + struct.unpack_from("<I", d, 4)[0]
    if end > len(d):
        return None
    names = {s: n.lower() for n, s, e in gp.txd_textures(d)}
    items, st, seen = [], None, collections.Counter()
    for cid, s, e, v in gc.chunks(d, 12, end):
        if cid == 0x01 and st is None:
            st = d[s - 12:e]
        elif cid == 0x15:
            nm = names.get(s - 12)
            seen[nm] += 1  # a dictionary can hold two textures of the same name (broken_pole)
            items.append((("tex", nm, seen[nm]), d[s - 12:e]))
        else:
            seen[("c", cid)] += 1
            items.append((("chunk", cid, seen[("c", cid)]), d[s - 12:e]))
    if st is None:
        return None
    return dict(ver=ver, st=st, items=items, tail=d[end:])


def split_member(name, d):
    """[(identity, kind, value)]: kind "raw" (bytes), "txd" (a .txd file: txd_split), "atxd" (a texture dictionary
    asset: (chunk id, version, asset header, txd_split))"""
    if name.endswith(".txd"):
        t = txd_split(d)
        return [(("txd",), "txd", t)] if t else [(("raw",), "raw", d)]
    out, seen = [], collections.Counter()
    top, tail = sp.split_top(d)
    o = 0
    for cid, ver, body in top:
        whole = d[o:o + 12 + len(body)]
        o += 12 + len(body)
        if cid == 0x716:
            try:
                an, g, typ, path, off = gc.asset_header(body)
            except struct.error:
                an = g = typ = None
            if typ == "rwID_TEXDICTIONARY":
                t = txd_split(body[off:])
                if t:
                    out.append((("asset", g), "atxd", (cid, ver, body[:off], t)))
                    continue
            if g is not None:
                seen[("asset", g)] += 1
                out.append((("asset", g, seen[("asset", g)]), "raw", whole))
                continue
        if cid == 0x704:
            gid = gc.parse_entity(body).get("guid")
            seen[("ent", gid)] += 1
            out.append((("ent", gid, seen[("ent", gid)]), "raw", whole))
        else:
            seen[cid] += 1
            out.append((("chunk", cid, seen[cid]), "raw", whole))
    if tail:
        out.append((("tail",), "raw", tail))
    return out


def txd_runs(t):
    """[bytes] of a texture dictionary: its header (with the texture count and size made right), then the parts"""
    n = sum(1 for k, _ in t["items"] if k[0] == "tex")
    st = bytearray(t["st"])
    struct.pack_into("<H", st, 12, n)
    body_len = len(st) + sum(len(b) for _, b in t["items"])
    return [struct.pack("<3I", 0x16, body_len, t["ver"]) + bytes(st)] + [b for _, b in t["items"]] + ([t["tail"]] if t["tail"] else [])


def member_runs(pieces):
    """[bytes] the file is made of, in order (join_member without joining)"""
    out = []
    for ident, kind, v in pieces:
        if kind == "raw":
            out.append(v)
        elif kind == "txd":
            out += txd_runs(v)
        else:
            cid, ver, head, t = v
            runs = txd_runs(t)
            rw_len = sum(len(r) for r in runs)
            head = head[:-4] + struct.pack("<I", rw_len)
            body_len = len(head) + rw_len
            out.append(struct.pack("<3I", cid, body_len, ver) + head)
            out += runs
    return out


def join_member(pieces):
    return b"".join(member_runs(pieces))


def merge(orig, cur, opt):
    """three-way, one level: what `opt` changed against `orig` (replaced, added, removed, moved), applied onto `cur`
    (what the options before made); lists of (identity, value). The result follows opt's order; what only cur added
    goes after the piece it follows in cur."""
    o = dict(orig)
    c = dict(cur)
    res = []
    for k, v in opt:
        if k in o and o[k] == v:
            if k in c:
                res.append((k, c[k]))
        else:
            res.append((k, v))
    have = {k for k, _ in res}
    for i, (k, v) in enumerate(cur):
        if k in o or k in have:
            continue
        at = 0
        if i:
            prev = cur[i - 1][0]
            pos = [j for j, (kk, _) in enumerate(res) if kk == prev]
            at = pos[0] + 1 if pos else len(res)
        res.insert(at, (k, v))
        have.add(k)
    return res


def merge_member(orig_p, cur_p, opt_p):
    def flat(ps):
        return [(ident, (kind, v)) for ident, kind, v in ps]
    o, c, p = flat(orig_p), flat(cur_p), flat(opt_p)
    od, cd = dict(o), dict(c)
    sub = {}
    for ident, (kind, v) in p:
        if kind in ("txd", "atxd") and ident in od and ident in cd and od[ident][0] == kind and cd[ident][0] == kind:
            tx = (lambda kv: kv[1]) if kind == "txd" else (lambda kv: kv[1][3])
            to, tc, tp = tx(od[ident]), tx(cd[ident]), tx((kind, v))
            if to["items"] == tp["items"] and to["st"] == tp["st"] and to["tail"] == tp["tail"]:
                sub[ident] = cd[ident]  # this option left the dictionary as it was
                continue
            nt = dict(tp, items=merge(to["items"], tc["items"], tp["items"]))
            sub[ident] = (kind, nt if kind == "txd" else (v[0], v[1], v[2], nt))
    p2 = [(ident, sub.get(ident, kv)) for ident, kv in p]
    return [(ident, kind, v) for ident, (kind, v) in merge(o, c, p2)]


# ------------------------------------------------------------------------------------------------ option builds

def pak_changed(ps2, pak):
    """{member: getter} of a 0153 pak's changed files"""
    v = sp.PakView(ps2.arc.f, pak)
    a = aa.Arc(v, v.size)
    out = {}
    for e0, e1 in zip(ps2.arc.entries, a.entries):
        if e0[1:] != e1[1:]:
            out[e1[0].replace("\\", "/").split("/")[-1].lower()] = (lambda e=e1, a=a: a.read(e))
    return out


def opt_name(o):
    return "%s%d" % o


def build_job(args):
    """one option (or pair) pak into the work folder, as the 0153 tools make it (run in its own process)"""
    ps2_path, psp_path, work, opts = args
    name = "+".join(opt_name(o) for o in opts)
    out = os.path.join(work, name + ".pak")
    if os.path.isfile(out):
        return name, "kept", 0.0
    t = time.time()
    tmp = out + ".building"
    if opts[0][0] == "sound":
        ok = sp.build(ps2_path, psp_path if SINGLES[opts[0]] == "psp" else None, tmp, False, log=lambda s: None)
    else:
        import geo_models as gm
        gm._TEMPLATES.clear()
        c = 0
        for o in opts:
            c |= SINGLES[o]
        ok = gp.build(ps2_path, psp_path, None, tmp, log=lambda s: None, content=c)
    if ok and os.path.isfile(tmp):
        os.replace(tmp, out)
        return name, "built", time.time() - t
    open(out + ".empty", "w").close()
    return name, "nothing", time.time() - t


def build_options(ps2_path, psp_path, work, jobs=4, log=print):
    """psp_path None (port 3304): the PS2 bug fixes alone"""
    os.makedirs(work, exist_ok=True)
    if not psp_path:
        todo = [(ps2_path, None, work, (("sound", 1),))]
    else:
        todo = [(ps2_path, psp_path, work, (o,)) for o in SINGLES] + [(ps2_path, psp_path, work, p) for p in PAIRS]
    todo.sort(key=lambda a: -{"geo2": 10, "geo1": 4, "textures1": 3}.get(opt_name(a[3][0]), 1) * len(a[3]))
    if jobs > 1:
        import multiprocessing as mp
        with mp.Pool(jobs) as pool:
            for name, what, secs in pool.imap_unordered(build_job, todo):
                log("[v2] %s: %s (%.0f s)" % (name, what, secs))
    else:
        for a in todo:
            log("[v2] %s: %s (%.0f s)" % build_job(a))


# ------------------------------------------------------------------------------------------------ recipes

def combos(dims_mask):
    """every combination of the dims in dims_mask, lowest dim fastest: [{dim: value}]"""
    ds = [i for i in range(len(DIMS)) if dims_mask >> i & 1]
    out = [{}]
    for i in ds:
        out = [dict(c, **{DIMS[i]: v}) for v in range(RADIX[i]) for c in out]
    # lowest dim fastest: rebuild in that order
    res = []
    total = 1
    for i in ds:
        total *= RADIX[i]
    for n in range(total):
        c, k = {}, n
        for i in ds:
            c[DIMS[i]] = k % RADIX[i]
            k //= RADIX[i]
        res.append(c)
    return res


class Builder:
    def __init__(self, ps2_path, work, log=print):
        self.log = log
        self.ps2 = sp.ArcGame(ps2_path)
        self.index = {e[0].replace("\\", "/").split("/")[-1].lower(): i for i, e in enumerate(self.ps2.arc.entries)}
        self.views = {}
        for o in SINGLES:
            p = os.path.join(work, opt_name(o) + ".pak")
            self.views[(o,)] = pak_changed(self.ps2, p) if os.path.isfile(p) else {}
        for pr in PAIRS:
            p = os.path.join(work, "+".join(opt_name(o) for o in pr) + ".pak")
            self.views[pr] = pak_changed(self.ps2, p) if os.path.isfile(p) else {}
        self.members = sorted(set().union(*[set(v) for v in self.views.values()]))

    def pieces_for(self, m, combo, cache):
        disc = self.ps2.members[m]()
        orig = split_member(m, disc)
        on = {(d, v) for d, v in combo.items() if v}

        def opt(key):
            if key not in cache:
                cache[key] = split_member(m, self.views[key][m]())
            return cache[key]
        cur, used = orig, set()
        for pr in PAIRS:
            if all(o in on for o in pr) and m in self.views[pr]:
                single = orig
                for o in ORDER:
                    if o in pr and m in self.views[(o,)]:
                        single = merge_member(orig, single, opt((o,)))
                pv = opt(pr)
                if ("pairdiff", pr) not in cache:
                    cache[("pairdiff", pr)] = join_member(single) != self.views[pr][m]()
                if cache[("pairdiff", pr)]:
                    cur = merge_member(orig, cur, pv)
                    used |= set(pr)
        for o in ORDER:
            if o in on and o not in used and m in self.views[(o,)]:
                cur = merge_member(orig, cur, opt((o,)))
        return disc, cur

    def dims_of(self, m):
        d = 0
        for key, v in self.views.items():
            if m in v:
                for o in key:
                    d |= 1 << DIMS.index(o[0])
        return d

    def build(self, out_path, level=19):
        zs = _ext_zstd()
        comp = 1 if zs else 2
        cz = zs.ZstdCompressor(level=level) if zs else None
        blobs, blob_id = [], {}
        recipes, recipe_id = [], {}
        runs = []
        members = []
        t0 = time.time()
        for n, m in enumerate(self.members):
            dims = self.dims_of(m)
            cache = {}
            slots = []
            disc_spans = None
            for combo in combos(dims):
                disc, pieces = self.pieces_for(m, combo, cache)
                rs = member_runs(pieces)
                data_len = sum(len(r) for r in rs)
                if disc_spans is None:
                    disc_spans = {}
                    o = 0
                    for r in member_runs(split_member(m, disc)):
                        disc_spans.setdefault(hashlib.sha1(r).digest(), o)
                        o += len(r)
                if b"".join(rs) == disc:
                    slots.append(0xFFFFFFFF)
                    continue
                seq = []
                for r in rs:
                    h = hashlib.sha1(r).digest()
                    if h in disc_spans:
                        off = disc_spans[h]
                        if seq and seq[-1][0] == 0xFFFFFFFF and seq[-1][1] + seq[-1][2] == off:
                            seq[-1] = (0xFFFFFFFF, seq[-1][1], seq[-1][2] + len(r))
                        else:
                            seq.append((0xFFFFFFFF, off, len(r)))
                    else:
                        if h not in blob_id:
                            blob_id[h] = len(blobs)
                            blobs.append(r)
                        seq.append((blob_id[h], 0, len(r)))
                key = (tuple(seq), data_len)
                if key not in recipe_id:
                    recipe_id[key] = len(recipes)
                    recipes.append((len(runs), len(seq), data_len))
                    runs += seq
                slots.append(recipe_id[key])
            if any(s != 0xFFFFFFFF for s in slots):
                members.append((self.index[m], dims, slots))
            if n % 100 == 0:
                self.log("[v2] %d of %d files (%.0f s)" % (n, len(self.members), time.time() - t0))
        # blob data
        tmp = out_path + ".part"
        with open(tmp, "wb") as w:
            w.write(b"\0" * 96)
            mem_off = w.tell()
            for idx, dims, slots in members:
                w.write(struct.pack("<IHH", idx, dims, len(slots)) + struct.pack("<%dI" % len(slots), *slots))
            rec_off = w.tell()
            for first, cnt, size in recipes:
                w.write(struct.pack("<IIQ", first, cnt, size))
            run_off = w.tell()
            for b, o, ln in runs:
                w.write(struct.pack("<3I", b, o, ln))
            blob_off = w.tell()
            w.write(b"\0" * (16 * len(blobs)))
            data_off = w.tell()
            index = []
            for b in blobs:
                c = cz.compress(b) if cz else zlib.compress(b, 9)
                index.append((w.tell(), len(c), len(b)))
                w.write(c)
            w.seek(blob_off)
            for o, s, ln in index:
                w.write(struct.pack("<QII", o, s, ln))
            w.seek(0)
            present = sum(1 << n for n, o in enumerate(ORDER) if self.views[(o,)])
            w.write(MAGIC + struct.pack("<9I5Q", 1, self.ps2.arc_size, len(self.ps2.arc.entries), comp, len(members),
                                        len(recipes), len(runs), len(blobs), present, mem_off, rec_off, run_off,
                                        blob_off, data_off))
        os.replace(tmp, out_path)
        self.log("[v2] wrote %s: %d files, %d recipes, %d pieces, %.1f MB (%s) (%.0f s)" % (
            out_path, len(members), len(recipes), len(blobs), os.path.getsize(out_path) / 1e6,
            "zstd" if comp == 1 else "zlib", time.time() - t0))


# ------------------------------------------------------------------------------------------------ reading (the C++ does the same)

class V2:
    def __init__(self, path):
        self.f = open(path, "rb")
        h = self.f.read(96)
        if h[:4] != MAGIC:
            raise ValueError("not a v2 PSP file")
        (self.ver, self.disc_size, self.count, self.comp, nm, nr, nrun, nb, self.present) = struct.unpack_from("<9I", h, 4)
        offs = struct.unpack_from("<5Q", h, 40)
        self.f.seek(offs[0])
        self.members = {}
        for _ in range(nm):
            idx, dims, ns = struct.unpack("<IHH", self.f.read(8))
            self.members[idx] = (dims, struct.unpack("<%dI" % ns, self.f.read(4 * ns)))
        self.f.seek(offs[1])
        self.recipes = [struct.unpack("<IIQ", self.f.read(16)) for _ in range(nr)]
        self.f.seek(offs[2])
        self.runs = [struct.unpack("<3I", self.f.read(12)) for _ in range(nrun)]
        self.f.seek(offs[3])
        self.blobs = [struct.unpack("<QII", self.f.read(16)) for _ in range(nb)]
        self._zs = _ext_zstd() if self.comp == 1 else None

    def recipe(self, idx, combo):
        if idx not in self.members:
            return None
        dims, slots = self.members[idx]
        k, mul = 0, 1
        for i in range(len(DIMS)):
            if dims >> i & 1:
                k += combo.get(DIMS[i], 0) * mul
                mul *= RADIX[i]
        r = slots[k]
        return None if r == 0xFFFFFFFF else self.recipes[r]

    def blob(self, b):
        o, s, ln = self.blobs[b]
        self.f.seek(o)
        c = self.f.read(s)
        d = self._zs.ZstdDecompressor().decompress(c, max_output_size=ln) if self.comp == 1 else zlib.decompress(c)
        assert len(d) == ln
        return d

    def assemble(self, idx, combo, disc):
        r = self.recipe(idx, combo)
        if r is None:
            return disc
        first, cnt, size = r
        out = bytearray()
        for b, o, ln in self.runs[first:first + cnt]:
            out += disc[o:o + ln] if b == 0xFFFFFFFF else self.blob(b)[o:o + ln]
        assert len(out) == size
        return bytes(out)


V2_NAME = "SH_psp_v2.pak"


def auto(root, force=False, psp_override=None, log=print, check=False, jobs=None):
    """What Import PSP Files and play.bat run: builds psp\\SH_psp_v2.pak next to the PS2 disc once, and again only
    when a disc or one of the tools changed (never for a setting). check=True: builds nothing; 0 = up to date (or
    nothing to build: no PSP copy), 3 = missing or out of date ("[v2] out of date: ...")."""
    import json
    import shutil
    from psp_source import find_ps2, find_psp, source_stamp, psp_dir, migrate
    migrate(root, log)  # port 3305
    ps2 = find_ps2(root)
    if not ps2:
        log("[v2] no PS2 disc found (build\\pc\\gamedata, or iso= in sho_pc.ini): the PSP data file isn't built")
        return 0
    psp = psp_override or find_psp(root)
    if not psp:  # port 3304: the PS2 bug fixes alone (they need no PSP copy; the old SH_fixes.pak is gone)
        log("[v2] no PSP copy found: the file holds the PS2 bug fixes only, the PSP options stay greyed out "
            "(import_psp.bat imports a PSP copy)")
    out_dir = psp_dir(ps2)  # port 3305: psp\ next to the disc (before: sound\)
    os.makedirs(out_dir, exist_ok=True)
    out = os.path.join(out_dir, V2_NAME)
    st_path = out + ".stamp"
    here = os.path.dirname(os.path.abspath(__file__))
    srcs = {"ps2": ps2, "psp": psp} if psp else {"ps2": ps2}
    for t in ("geo_port.py", "geo_models.py", "geo_compare.py", "sound_port.py"):
        srcs[t] = os.path.join(here, t)
    try:
        want = source_stamp(os.path.abspath(__file__), srcs)
    except OSError as e:
        log("[v2] %s" % e)
        return 1
    try:
        have = json.load(open(st_path))
    except (OSError, ValueError):
        have = None
    if not force and have == want and os.path.isfile(out):
        return 0
    if check:
        log("[v2] out of date: %s" % ("%s isn't built" % V2_NAME if not os.path.isfile(out) or have is None else
                                      "a disc or the tools changed"))
        return 3
    if not _ext_zstd():
        log("[v2] the Python zstandard module isn't there (.tools\\pyzstd): the file is made with zlib (bigger)")
    work = os.path.join(out_dir, "v2_work")
    if force or have != want:
        shutil.rmtree(work, ignore_errors=True)  # option builds from other tools / discs
    jobs = jobs or max(1, min(4, (os.cpu_count() or 2) // 2))
    log("[v2] building the PSP data file %s: %s" % (V2_NAME, "every PSP option, once (%d at a time; about 25 minutes)" % jobs
                                                    if psp else "the PS2 bug fixes (a few seconds)"))
    t = time.time()
    try:
        build_options(ps2, psp, work, jobs, log=log)
        Builder(ps2, work, log=log).build(out)
    except (ValueError, RuntimeError, OSError, struct.error) as e:
        log("[v2] %s not built: %s" % (V2_NAME, e))
        return 1
    json.dump(want, open(st_path, "w"))
    shutil.rmtree(work, ignore_errors=True)  # the option builds (about 2.6 GB) aren't needed any more
    log("[v2] done in %.0f min" % ((time.time() - t) / 60))
    return 0


def main(argv):
    import argparse
    if argv[:1] == ["auto"]:
        rest = [a for a in argv[1:] if not a.startswith("--")]
        return auto(gp.ROOT, force="--force" in argv, psp_override=rest[0] if rest else None, check="--check" in argv)
    if argv[:1] == ["build"]:
        ap = argparse.ArgumentParser()
        ap.add_argument("ps2")
        ap.add_argument("psp")
        ap.add_argument("-o", "--out", required=True)
        ap.add_argument("--work", help="folder for the option builds (default: next to the output)")
        ap.add_argument("--jobs", type=int, default=4)
        ap.add_argument("--level", type=int, default=19)
        a = ap.parse_args(argv[1:])
        work = a.work or os.path.join(os.path.dirname(os.path.abspath(a.out)), "v2_work")
        build_options(a.ps2, a.psp, work, a.jobs)
        Builder(a.ps2, work).build(a.out, a.level)
        return 0
    if argv[:1] == ["check"]:
        ps2_path, v2_path, ref = argv[1:4]
        combo = {d: 0 for d in DIMS}
        for x in argv[4:]:
            k, _, v = x.partition("=")
            combo[k] = int(v or 1)
        ps2 = sp.ArcGame(ps2_path)
        v2 = V2(v2_path)
        want = pak_changed(ps2, ref) if ref != "-" else {}
        same = bad = 0
        badl = []
        for i, e in enumerate(ps2.arc.entries):
            key = e[0].replace("\\", "/").split("/")[-1].lower()
            if i not in v2.members and key not in want:
                continue
            disc = ps2.members[key]()
            got = v2.assemble(i, combo, disc)
            exp = want[key]() if key in want else disc
            if got == exp:
                same += 1
            else:
                bad += 1
                badl.append(key)
        print("%s %s: %d files as the reference, %d differ %s" % (os.path.basename(ref), combo, same, bad, badl[:8]))
        return 0 if not bad else 1
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
