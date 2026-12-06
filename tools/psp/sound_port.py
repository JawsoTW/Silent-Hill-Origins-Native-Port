#!/usr/bin/env python3
"""Sound fixes and the PSP's sound for the PS2 game (sho patches 0150, 0152, 0153). Offline; nothing is changed on
the disc image: the results are sound paks the runtime lays over the disc's SH.ARC.

Step A of porting the PSP's sound (see tools/psp/audio_audit.py and the 0148/0150 README entries):
  - every cue (sound) the PSP version plays from more clips than the PS2 one (46 cues: monsters' extra takes, e.g.
    Caliban's idle 3 clips vs 1) takes the PSP's clip list, and the clips the PS2 file lacks are copied in from the
    PSP version's file of the same name (the PS2's own clips stay as they are, at the PS2's rates);
  - a cue one of the file's own sound objects plays whose clip no PS2 wave dictionary has gets it from the PSP version:
    'door_wood' (cue ui_doorwoodo: the hospital lobby's wooden door; on the PS2 disc the same sound exists only as
    do_uidwo's 'ui_doorwoodo', played by name at zone transitions) and 'teleport' (cue ui_teleport: the theatre
    costume store; no PS2 copy at all).
Same data format on both (RenderWare Audio 0x1C020037, PS-ADPCM): a PSP clip is copied byte for byte.

Two sound paks (sho patch 0153; the runtime lays one over the disc's SH.ARC, see the README), next to the PS2 disc:
  python tools/psp/sound_port.py fixes <ps2 game>            sound/SH_fixes.pak: only the two bug fixes, from the
                                                                PS2's own clips (door_wood = do_uidwo's ui_doorwoodo;
                                                                teleport = ui_teleportstart as a stand-in, unless
                                                                --no-teleport-standin)
  python tools/psp/sound_port.py psp <ps2 game> <psp game>   sound/SH_psp.pak: the fixes from the PSP's clips, step A,
                                                                and every clip at the PSP's rate (step B, needs 0152)
  python tools/psp/sound_port.py auto [<psp game>]           what play.bat runs: finds the PS2 disc (build/pc/gamedata
                                                                or iso= in sho_pc.ini) and a PSP copy (an .iso in
                                                                build/pc/gamedata or build/pc/gamedata/psp, or a folder
                                                                there, or "PSP Data" in the project), and builds the
                                                                paks that are missing or out of date (--force: all)
  [-o <pak>] [--dry-run]
<game>: an .iso, a disc folder or an SH.ARC. PSP SOUNDS in PC SETTINGS picks SH_psp.pak (greyed out without it).
"""
import os, re, struct, sys, collections, zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import audio_audit as aa  # noqa: E402

RWA_VER = 0x1C020037


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


# ------------------------------------------------------------------ a member: top chunks, resources (0x716)

class Resource:
    """A 0x716 resource chunk: header (u32 length + that many bytes), u32 data length, data, any trailing bytes."""

    def __init__(self, body):
        hl = u32(body, 0)
        self.header = body[:4 + hl]
        dl = u32(body, 4 + hl)
        self.data = body[8 + hl:8 + hl + dl]
        self.tail = body[8 + hl + dl:]
        self.kind = aa.resource_kind(body)

    def body(self):
        return self.header + struct.pack("<I", len(self.data)) + self.data + self.tail


def chunk(cid, body, ver):
    return struct.pack("<III", cid, len(body), ver) + body


def split_top(d):
    out, o = [], 0
    while o + 12 <= len(d):
        cid, size, ver = struct.unpack_from("<III", d, o)
        if o + 12 + size > len(d):
            break
        out.append([cid, ver, d[o + 12:o + 12 + size]])
        o += 12 + size
    return out, d[o:]


# ------------------------------------------------------------------ cue sets

class CueSet:
    """rwID_AUDIOCUES data: a 0xF00 chunk; its body: prefix (... -3, count, 0), the cues, the rest."""

    def __init__(self, data):
        cid, size, self.ver = struct.unpack_from("<III", data, 0)
        if cid != 0xF00:
            raise ValueError("cue data isn't a 0xF00 chunk (0x%X)" % cid)
        body = data[12:12 + size]
        self.after = data[12 + size:]
        i = body.find(b"\xfd\xff\xff\xff")
        n = u32(body, i + 4)
        self.prefix = body[:i + 12]
        o = i + 12
        self.cues = []
        for _ in range(n):
            ln = u32(body, o)
            name = body[o + 4:o + 4 + ln]
            o += 4 + ln
            words = list(struct.unpack_from("<12I", body, o))
            o += 48
            waves = []
            for _ in range(words[11]):
                ln = u32(body, o)
                waves.append(body[o + 4:o + 4 + ln])
                o += 4 + ln
            self.cues.append([name, words, waves])
        self.rest = body[o:]

    def by_name(self):
        return {c[0].decode("latin-1").lower(): c for c in self.cues}

    def data(self):
        out = [self.prefix]
        for name, words, waves in self.cues:
            words = list(words)
            words[11] = len(waves)
            out.append(struct.pack("<I", len(name)) + name + struct.pack("<12I", *words))
            for w in waves:
                out.append(struct.pack("<I", len(w)) + w)
        body = b"".join(out) + self.rest
        return chunk(0xF00, body, self.ver) + self.after


# ------------------------------------------------------------------ wave dictionaries

class WaveDict:
    """rwaID_WAVEDICT data: 0x809 { 0x80A header, 0x80C { u32 count, 0x802 waves... } }."""

    def __init__(self, data):
        cid, size, self.ver = struct.unpack_from("<III", data, 0)
        if cid != 0x809:
            raise ValueError("wave dictionary data isn't a 0x809 chunk")
        body = data[12:12 + size]
        self.after = data[12 + size:]
        hid, hsize, hver = struct.unpack_from("<III", body, 0)
        self.head = body[:12 + hsize]
        o = 12 + hsize
        lid, lsize, self.lver = struct.unpack_from("<III", body, o)
        if lid != 0x80C:
            raise ValueError("no wave list (0x80C) in a wave dictionary")
        lbody = body[o + 12:o + 12 + lsize]
        self.list_after = body[o + 12 + lsize:]
        count = u32(lbody, 0)
        self.waves = []  # raw 0x802 chunks
        p = 4
        for _ in range(count):
            wid, wsize, wver = struct.unpack_from("<III", lbody, p)
            if wid != 0x802:
                raise ValueError("unexpected chunk 0x%X in a wave list" % wid)
            self.waves.append(lbody[p:p + 12 + wsize])
            p += 12 + wsize
        self.list_rest = lbody[p:]

    def names(self):
        return {wave_name(w).lower() for w in self.waves}

    def data(self):
        lbody = struct.pack("<I", len(self.waves)) + b"".join(self.waves) + self.list_rest
        body = self.head + chunk(0x80C, lbody, self.lver) + self.list_after
        return chunk(0x809, body, self.ver) + self.after


def wave_header(w802):
    o = 12
    while o + 12 <= len(w802):
        cid, size, ver = struct.unpack_from("<III", w802, o)
        if cid == 0x803:
            return w802[o + 12:o + 12 + size]
        o += 12 + size
    return b""


def wave_name(w802):
    h = wave_header(w802)
    return h[0x70:max(0x80, len(h) - 0x20)].split(b"\0")[0].decode("latin-1") if len(h) >= 0x80 else ""


def wave_info(w802):
    h = wave_header(w802)
    return (u32(h, 4), u32(h, 0xC)) if len(h) >= 0x10 else (0, 0)


# ------------------------------------------------------------------ a member file, editable

class Member:
    def __init__(self, data):
        self.top, self.tail = split_top(data)
        self.res = {}  # index in top -> Resource
        for i, (cid, ver, body) in enumerate(self.top):
            if cid == 0x716:
                k = aa.resource_kind(body)
                if k in ("rwID_AUDIOCUES", "rwaID_WAVEDICT"):
                    self.res[i] = Resource(body)
        self.cuesets = {i: CueSet(r.data) for i, r in self.res.items() if r.kind == "rwID_AUDIOCUES"}
        self.dicts = {i: WaveDict(r.data) for i, r in self.res.items() if r.kind == "rwaID_WAVEDICT"}

    def cues(self):
        out = {}
        for cs in self.cuesets.values():
            out.update(cs.by_name())
        return out

    def wave_names(self):
        s = set()
        for d in self.dicts.values():
            s |= d.names()
        return s

    def waves(self):
        out = {}
        for d in self.dicts.values():
            for w in d.waves:
                out.setdefault(wave_name(w).lower(), w)
        return out

    def build(self):
        out = []
        for i, (cid, ver, body) in enumerate(self.top):
            if i in self.cuesets:
                self.res[i].data = self.cuesets[i].data()
                body = self.res[i].body()
            elif i in self.dicts:
                self.res[i].data = self.dicts[i].data()
                body = self.res[i].body()
            out.append(chunk(cid, body, ver))
        return b"".join(out) + self.tail


# ------------------------------------------------------------------ the port

FIX_WAVES = ("door_wood", "teleport")  # PS2 data bugs: cues play these, no PS2 wave dictionary has them


def same_wave_id(src, ps2):
    """The PSP clip with the PS2 clip's own id: the 0x803 header's last 32 bytes (GUID and more) are kept from the
    PS2 copy when both headers are the same length, so anything that names the clip by id still finds it."""
    hs, hp = wave_header(src), wave_header(ps2)
    if len(hs) != len(hp) or len(hs) < 0x90 or hs[-32:] == hp[-32:]:
        return src
    o = 12
    while o + 12 <= len(src):
        cid, size, ver = struct.unpack_from("<III", src, o)
        if cid == 0x803:
            return src[:o + 12 + size - 32] + hp[-32:] + src[o + 12 + size:]
        o += 12 + size
    return src


def port_member(name, ps2_data, psp_data, psp_any_wave, log, full=False):
    """Returns the patched bytes, or None when nothing changes."""
    m = Member(ps2_data)
    if not m.cuesets and not (full and m.dicts):  # --full: also clip-only files (audioplayer: Travis's sounds)
        return None
    # cues this file's own sound objects name (CAudioLocatorBehaviour...): only those get the bug-fix clips
    used = {x.lower() for cls, strs in aa.scan_member(ps2_data)["objects"] for x in strs}
    p = Member(psp_data) if psp_data else None
    have = m.wave_names()
    psp_cues = p.cues() if p else {}
    psp_waves = p.waves() if p else {}
    changes = []
    need = collections.OrderedDict()  # wave name (lower) -> source 0x802
    for cs in m.cuesets.values():
        for cue in cs.cues:
            cname = cue[0].decode("latin-1").lower()
            mine = [w.decode("latin-1").lower() for w in cue[2]]
            theirs = psp_cues.get(cname)
            # 1) the PSP picks from more clips: take its list when it keeps every PS2 clip
            if theirs:
                tw = [w.decode("latin-1").lower() for w in theirs[2]]
                if len(tw) > len(mine) and set(mine) <= set(tw):
                    missing = [w for w in tw if w not in have and w not in need]
                    src = {w: psp_waves.get(w) or psp_any_wave.get(w) for w in missing}
                    if all(src.values()):
                        need.update(src)
                        cue[2] = list(theirs[2])
                        changes.append("cue %s: %d -> %d clips (+%s)" % (cue[0].decode("latin-1"), len(mine), len(tw),
                                                                     ", ".join(missing) or "clips already here"))
                        continue
            # 2) a clip the cue plays that this file doesn't have, for the known PS2 data bugs
            for w in mine:
                if w in FIX_WAVES and cname in used and w not in have and w not in need:
                    src = psp_waves.get(w) or psp_any_wave.get(w)
                    if src:
                        need[w] = src
                        changes.append("cue %s: clip '%s' (missing on the PS2 disc) added from the PSP" % (cue[0].decode("latin-1"), w))
    upgraded = 0
    if full:
        # step B: the PS2's own clips at the PSP's sample rate
        for d in m.dicts.values():
            for i, w in enumerate(d.waves):
                wn = wave_name(w).lower()
                src = psp_waves.get(wn) or psp_any_wave.get(wn)
                if src and wave_info(src)[0] > wave_info(w)[0]:
                    d.waves[i] = same_wave_id(src, w)
                    upgraded += 1
        if upgraded:
            changes.append("%d clips at the PSP's rate" % upgraded)
    if not need and not changes:
        return None
    if need:
        if not m.dicts:
            log("  %s: needs %d clips but has no wave dictionary: skipped" % (name, len(need)))
            return None
        d = m.dicts[min(m.dicts)]
        for w, src in need.items():
            d.waves.append(src)
    out = m.build()
    # check: it parses back, every cue's clips are present
    chk = Member(out)
    names = chk.wave_names()
    for w in need:
        if w not in names:
            raise RuntimeError("%s: clip %s missing after the rebuild" % (name, w))
    log("  %s: %s; %+d bytes" % (name, "; ".join(changes), len(out) - len(ps2_data)))
    return out


PAK_MAGIC = b"SHOP"  # a sound pak: what the runtime lays over the disc's SH.ARC (sho patch 0153)


def write_pak(base, replaced, out_path):
    """The changes to the disc's SH.ARC as a sound pak (sho patch 0153): the archive the game sees is the disc's
    SH.ARC with its 20-byte header + table (prefix) taken from the pak, and the replaced members (uncompressed,
    2048-aligned) appended after it. Layout: "SHOP", version 1, the disc SH.ARC's size, prefix size, where the
    appended part starts in the archive, its size, the archive's size, 4 reserved words; then the prefix, then the
    appended part. Returns the archive size."""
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
        # port 3301: stored zlib-compressed like every member on the disc. The game (OpenFile 0x205110) inflates any
        # member whose last table word (the full size) isn't 0; these used to be stored plain with that word set, so
        # inflate failed, the reads gave nothing and the hospital lobby's first load looped in ReadHandlerItem
        stored = zlib.compress(data, 9)
        pad = (-pos) % 2048
        blob += b"\0" * pad
        pos += pad
        struct.pack_into("<4I", table, 16 * i, u32(table, 16 * i), pos, len(stored), len(data))
        blob += stored
        pos += len(stored)
    prefix = hdr + bytes(table)
    # words: version, disc size, prefix, base, blob, archive size, archive size again (what ps2_iso.cpp's openPak
    # reads: h[6]), then 4 reserved (the first: content flags, see geo_port.py; 0 here)
    head = PAK_MAGIC + struct.pack("<7I4I", 1, disc_size, len(prefix), append_base, len(blob), append_base + len(blob),
                                   append_base + len(blob), 0, 0, 0, 0)
    tmp = out_path + ".part"
    with open(tmp, "wb") as w:
        w.write(head)
        w.write(prefix)
        w.write(blob)
    os.replace(tmp, out_path)
    return append_base + len(blob)


class PakView:
    """The archive a sound pak makes of the disc's SH.ARC, as a file (to read the result back)."""

    def __init__(self, disc_f, pak_path):
        self.d = disc_f
        self.p = open(pak_path, "rb")
        h = self.p.read(48)
        if h[:4] != PAK_MAGIC:
            raise ValueError("%s isn't a sound pak" % pak_path)
        (_, self.disc_size, self.prefix, self.base, self.blob, self.size) = struct.unpack_from("<6I", h, 4)
        self.pos = 0

    def seek(self, pos):
        self.pos = pos

    def read(self, n):
        out = bytearray()
        while n > 0 and self.pos < self.size:
            o = self.pos
            if o < self.prefix:
                k = min(n, self.prefix - o)
                self.p.seek(48 + o)
                b = self.p.read(k)
            elif o < self.disc_size:
                k = min(n, self.disc_size - o)
                self.d.seek(o)
                b = self.d.read(k)
            elif o < self.base:
                k = min(n, self.base - o)
                b = b"\0" * k
            else:
                k = min(n, self.size - o)
                self.p.seek(48 + self.prefix + (o - self.base))
                b = self.p.read(k)
            if not b:
                break
            out += b
            self.pos += len(b)
            n -= len(b)
        return bytes(out)


class ArcGame(aa.Game):
    """audio_audit.Game that keeps the SH.ARC it read (for writing the pak)."""

    def __init__(self, path):
        self.arc = None
        self.arc_size = 0
        orig = aa.Arc.__init__
        holder = self

        def keep(arc_self, f, size):
            orig(arc_self, f, size)
            holder.arc = arc_self
            holder.arc_size = size
        aa.Arc.__init__ = keep
        try:
            super().__init__(path)
        finally:
            aa.Arc.__init__ = orig


SKIP_EXT = (".txd", ".jpg", ".xml", ".png", ".lst")


def renamed_wave(w802, name):
    """A copy of a clip under another name (its 0x803 header's name field; its id's first byte changed so the copy
    doesn't share the original's id)."""
    o = 12
    while o + 12 <= len(w802):
        cid, size, ver = struct.unpack_from("<III", w802, o)
        if cid == 0x803:
            h = bytearray(w802[o + 12:o + 12 + size])
            end = max(0x80, len(h) - 0x20)
            nb = name.encode("latin-1")
            if len(nb) >= end - 0x70:
                raise ValueError("name %s too long for the clip header" % name)
            h[0x70:end] = nb + b"\0" * (end - 0x70 - len(nb))
            h[len(h) - 0x20] ^= 0x5A
            return w802[:o + 12] + bytes(h) + w802[o + 12 + size:]
        o += 12 + size
    raise ValueError("clip without a header")


def all_waves(game, log):
    """name (lower) -> 0x802 clip, over every sound file of a game, and name -> bytes of each sound file."""
    any_wave, data = {}, {}
    for n in sorted(game.members):
        if n.endswith(SKIP_EXT) or n.startswith("cinventoryitemdef"):
            continue
        d = game.members[n]()
        if b"rwaID_WAVEDICT" not in d and b"rwID_AUDIOCUES" not in d:
            continue
        data[n] = d
        try:
            for w, raw in Member(d).waves().items():
                any_wave.setdefault(w, raw)
        except (ValueError, struct.error) as e:
            log("  %s: can't read its sound data (%s)" % (n, e))
    return any_wave, data


def build(ps2_path, psp_path, out_path, dry, teleport_standin=True, log=print):
    """fixes (psp_path None): the PS2's two data bugs fixed from the PS2's own clips; psp: the fixes from the PSP's
    clips, plus the PSP's extra clips and cue lists (step A) and its full-rate clips (step B)."""
    ps2 = ArcGame(ps2_path)
    if ps2.arc is None:
        raise ValueError("no SH.ARC found in %s" % ps2_path)
    full = psp_path is not None
    ps2_any, ps2_data = all_waves(ps2, log)
    if full:
        psp = aa.Game(psp_path)
        log("PS2: %s (%d files)\nPSP: %s (%d files)" % (ps2_path, len(ps2.members), psp_path, len(psp.members)))
        if not any(n.startswith("cenemybehaviour.") for n in psp.members):
            raise ValueError("%s doesn't look like Silent Hill: Origins (no SH.ARC with its files)" % psp_path)
        psp_any, psp_data = all_waves(psp, log)
    else:
        log("PS2: %s (%d files); bug fixes from its own clips" % (ps2_path, len(ps2.members)))
        psp_data = {}
        psp_any = {}
        for fix, src in (("door_wood", "ui_doorwoodo"), ("teleport", "ui_teleportstart")):
            if fix == "teleport" and not teleport_standin:
                continue
            if src in ps2_any:
                psp_any[fix] = renamed_wave(ps2_any[src], fix)
            else:
                log("  no PS2 clip %s for %s: not fixed" % (src, fix))
    replaced = {}
    total = 0
    for n in sorted(ps2_data):
        d = ps2_data[n]
        if b"rwID_AUDIOCUES" not in d and not (full and b"rwaID_WAVEDICT" in d):
            continue
        try:
            out = port_member(n, d, psp_data.get(n), psp_any, log, full)
        except (ValueError, struct.error) as e:
            log("  %s: skipped, can't read its sound data (%s)" % (n, e))
            continue
        if out is not None:
            replaced[n] = out
            total += len(out) - len(d)
    log("%d files changed, %+d bytes in all" % (len(replaced), total))
    if dry or not replaced:
        return False
    os.makedirs(os.path.dirname(os.path.abspath(out_path)), exist_ok=True)
    size = write_pak(ps2, replaced, out_path)
    # read it back: every changed member comes out as built, an unchanged one as on the disc
    chk = aa.Arc(PakView(ps2.arc.f, out_path), size)
    got = {e[0].replace("\\", "/").split("/")[-1].lower(): e for e in chk.entries}
    bad = [n for n in replaced if chk.read(got[n]) != replaced[n]]
    sample = [n for n in sorted(ps2.members) if n not in replaced][:20]
    bad += [n for n in sample if chk.read(got[n]) != ps2.members[n]()]
    if bad:
        os.remove(out_path)
        raise RuntimeError("the sound pak doesn't read back right: %s" % ", ".join(bad[:10]))
    log("written %s (%.1f MB); read back OK" % (out_path, os.path.getsize(out_path) / 1e6))
    return True


# ------------------------------------------------------------------ auto: what play.bat runs

from psp_source import ROOT, find_ps2, find_psp, source_stamp  # noqa: E402  (shared with other PSP ports)


def auto(root, force=False, psp_override=None, log=print):
    """Builds sound\\SH_fixes.pak (from the PS2 disc) and, when a PSP copy is found, sound\\SH_psp.pak, next to the
    PS2 disc; only when missing or when their sources or this tool changed."""
    import json
    ps2 = find_ps2(root)
    if not ps2:
        log("[sound] no PS2 disc found (build\\pc\\gamedata, or iso= in sho_pc.ini): no sound paks built")
        return 1
    out_dir = os.path.join(os.path.dirname(os.path.abspath(ps2)), "sound")
    psp = psp_override or find_psp(root)
    jobs = [("SH_fixes.pak", {"ps2": ps2}, None)]
    if psp:
        jobs.append(("SH_psp.pak", {"ps2": ps2, "psp": psp if os.path.isfile(psp) else os.path.join(psp, ".")}, psp))
    rc = 0
    for name, srcs, psp_src in jobs:
        out = os.path.join(out_dir, name)
        st_path = out + ".stamp"
        try:
            want = source_stamp(os.path.abspath(__file__), {k: (v if os.path.isfile(v) else os.path.dirname(v)) for k, v in srcs.items()})
        except OSError as e:
            log("[sound] %s: %s" % (name, e))
            continue
        try:
            have = json.load(open(st_path))
        except (OSError, ValueError):
            have = None
        if not force and have is not None and {k: v for k, v in have.items() if k != "pak"} == want \
                and os.path.isfile(out) == bool(have.get("pak")):
            continue
        log("[sound] building %s from %s%s (once; takes a minute or two)" % (name, ps2, " + " + psp_src if psp_src else ""))
        try:
            if not build(ps2, psp_src, out, False, log=lambda s: None if s.startswith("  ") else log("[sound] " + s)):
                if os.path.isfile(out):
                    os.remove(out)  # nothing to change: no pak (the disc's SH.ARC as it is)
            os.makedirs(out_dir, exist_ok=True)
            want["pak"] = os.path.isfile(out)
            json.dump(want, open(st_path, "w"))
        except (ValueError, RuntimeError, OSError, struct.error) as e:
            log("[sound] %s not built: %s" % (name, e))
            rc = 1
    if not psp:
        log("[sound] no PSP copy found (a PSP .iso in build\\pc\\gamedata or build\\pc\\gamedata\\psp, or a \"PSP Data\" "
            "folder): PSP SOUNDS stays greyed out")
    for old in ("SH.ARC", "SH_stepA.ARC"):
        if os.path.isfile(os.path.join(out_dir, old)):
            log("[sound] sound\\%s is no longer used (the paks replace it): delete it to free %.0f MB"
                % (old, os.path.getsize(os.path.join(out_dir, old)) / 1e6))
    return rc


def main(argv):
    args = argv[1:]
    dry = "--dry-run" in args
    force = "--force" in args
    standin = "--no-teleport-standin" not in args
    args = [a for a in args if a not in ("--dry-run", "--force", "--no-teleport-standin")]
    out_path = None
    if "-o" in args:
        i = args.index("-o")
        out_path = args[i + 1]
        del args[i:i + 2]
    if args[:1] == ["auto"] and len(args) <= 2:
        # port 3304: the sound paks (SH_fixes.pak, SH_psp.pak) are gone: pak_v2.py builds the sound into
        # sound\SH_psp_v2.pak with build() below
        print("[sound] sound_port.py auto: the PSP data file is made by pak_v2.py now (port 3304); nothing to do")
        return 0
    if args[:1] == ["fixes"] and len(args) == 2:
        out = out_path or os.path.join(os.path.dirname(os.path.abspath(args[1])), "sound", "SH_fixes.pak")
        build(args[1], None, out, dry, standin)
        return 0
    if args[:1] == ["psp"] and len(args) == 3:
        out = out_path or os.path.join(os.path.dirname(os.path.abspath(args[1])), "sound", "SH_psp.pak")
        build(args[1], args[2], out, dry)
        return 0
    sys.exit(__doc__)


if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv))
    except (ValueError, RuntimeError) as e:
        sys.exit("error: %s" % e)
