#!/usr/bin/env python3
"""Sound data audit for Silent Hill: Origins (sho patch 0148). Offline: reads the game's files, runs nothing.

Every zone (area) file in SH.ARC carries its own sound data: a cue set (rwID_AUDIOCUES: cue name -> wave names,
volume, pitch...) and usually a wave dictionary (rwaID_WAVEDICT: the samples, ADPCM). The zone's objects name the
cues they play (CAudioLocatorBehaviour, CAudioLocatorBehaviour2D, MusicTrigger with its .rws music stream, the
IGC cutscene triggers with their .ads sound). A cue that isn't in any cue set, or whose wave isn't in any wave
dictionary, plays nothing.

  python tools/psp/audio_audit.py report  <ps2 game>              [-o report.txt]
  python tools/psp/audio_audit.py compare <ps2 game> <psp game>   [-o compare.txt]

<game> is a disc image (.iso), a folder with the disc's files (SH.ARC somewhere inside), an SH.ARC, or a folder
of files extracted from SH.ARC. The PSP version is read the same way (its UMD image or its PSP_GAME folder).

report:  per zone, cues the zone's objects use that no cue set has, cue waves no wave dictionary has, music
         streams and cutscene sound files not on the disc; and the waves that sit in a dictionary unused.
compare: per zone (matched by name), the cues and waves the PSP version has that the PS2 version lacks (and
         back), wave length/rate differences, sound objects only on one side, and disc sound files only on one.
"""
import os, re, struct, sys, zlib, collections

RW_VERSIONS = None  # any: the PSP build may stamp other RenderWare versions


# ---------------------------------------------------------------------------------------------- files

class Iso:
    """Minimal ISO 9660 reader (PS2 DVD / PSP UMD images)."""

    def __init__(self, path):
        self.f = open(path, "rb")
        self.f.seek(16 * 2048)
        pvd = self.f.read(2048)
        if pvd[1:6] != b"CD001":
            raise ValueError("%s is not an ISO 9660 image" % path)
        root = pvd[156:190]
        self.files = {}  # "DIR/NAME.EXT" (upper case, '/') -> (lba, size)
        self._walk(struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0], "", 0)

    def _walk(self, lba, size, prefix, depth):
        if depth > 16:
            return
        self.f.seek(lba * 2048)
        data = self.f.read(size)
        o = 0
        while o < len(data):
            n = data[o]
            if n == 0:
                o = (o // 2048 + 1) * 2048
                continue
            rec = data[o:o + n]
            o += n
            name_len = rec[32]
            name = rec[33:33 + name_len]
            if name in (b"\0", b"\1"):
                continue
            name = name.decode("latin-1").split(";")[0].upper()
            elba, esize, flags = struct.unpack_from("<I", rec, 2)[0], struct.unpack_from("<I", rec, 10)[0], rec[25]
            if flags & 2:
                self._walk(elba, esize, prefix + name + "/", depth + 1)
            else:
                self.files[prefix + name] = (elba, esize)

    def read(self, key):
        lba, size = self.files[key]
        self.f.seek(lba * 2048)
        return self.f.read(size)

    def open_member(self, key):
        lba, size = self.files[key]
        return _Slice(self.f, lba * 2048, size)


class _Slice:
    def __init__(self, f, start, size):
        self.f, self.start, self.size, self.pos = f, start, size, 0

    def seek(self, pos):
        self.pos = pos

    def read(self, n):
        n = max(0, min(n, self.size - self.pos))
        self.f.seek(self.start + self.pos)
        self.pos += n
        return self.f.read(n)


class Arc:
    """An Origins .ARC: "A2.0", count, ?, names offset, names size; 16-byte entries (name, data, size, raw size)."""

    def __init__(self, f, size):
        self.f = f
        f.seek(0)
        h = struct.unpack("<5I", f.read(20))
        count, names_off, names_size = h[1], h[3], h[4]
        if not (0 < count < 2_000_000) or names_off + names_size > size:
            raise ValueError("not an Origins archive")
        raw = f.read(16 * count)
        f.seek(names_off)
        names = f.read(names_size)
        self.entries = []
        for i in range(count):
            n_off, d_off, sz, extra = struct.unpack_from("<4I", raw, 16 * i)
            end = names.find(b"\0", n_off)
            self.entries.append((names[n_off:end if end >= 0 else None].decode("latin-1"), d_off, sz, extra))

    def read(self, e):
        self.f.seek(e[1])
        data = self.f.read(e[2])
        if data[:1] == b"\x78" and e[3]:  # port 3301: as the game, a full size given = packed (even if the same)
            try:
                return zlib.decompress(data)
            except zlib.error:
                pass
        return data


class Game:
    """The files of one version: SH.ARC members by bare name, and the disc's other file names."""

    def __init__(self, path):
        self.path = path
        self.members = {}   # bare name (lower) -> callable returning bytes
        self.disc = set()   # every disc file, "DIR/NAME" upper case
        arc = None
        if os.path.isfile(path) and path.lower().endswith((".iso", ".img", ".bin")):
            iso = Iso(path)
            self.disc = set(iso.files)
            key = next((k for k in iso.files if k.split("/")[-1] == "SH.ARC"), None)
            if key:
                arc = Arc(iso.open_member(key), iso.files[key][1])
        elif os.path.isfile(path):
            arc = Arc(open(path, "rb"), os.path.getsize(path))
        elif os.path.isdir(path):
            found = None
            for root, _, files in os.walk(path):
                for fn in files:
                    rel = os.path.relpath(os.path.join(root, fn), path).replace("\\", "/").upper()
                    self.disc.add(rel)
                    if fn.upper() == "SH.ARC" and not found:
                        found = os.path.join(root, fn)
            if found:
                arc = Arc(open(found, "rb"), os.path.getsize(found))
            else:  # a folder of files extracted from SH.ARC (no disc to check against)
                self.disc = set()
                for root, _, files in os.walk(path):
                    for fn in files:
                        p = os.path.join(root, fn)
                        self.members[fn.lower()] = (lambda p=p: open(p, "rb").read())
        else:
            raise ValueError("can't read %s" % path)
        if arc:
            for e in arc.entries:
                self.members[e[0].replace("\\", "/").split("/")[-1].lower()] = (lambda e=e, a=arc: a.read(e))
        self.names = {n.lower(): n for n in self.members}

    def disc_has(self, name):
        """A disc file by bare name or path tail (case-insensitive)."""
        name = name.replace("\\", "/").upper()
        return any(k == name or k.endswith("/" + name) or k.split("/")[-1] == name.split("/")[-1] for k in self.disc)


# ---------------------------------------------------------------------------------------------- sound data

def top_chunks(d):
    o = 0
    while o + 12 <= len(d):
        cid, size, ver = struct.unpack_from("<III", d, o)
        if o + 12 + size > len(d):
            return
        yield o, cid, d[o + 12:o + 12 + size]
        o += 12 + size


def resource_kind(body):
    m = re.search(rb"rwa?ID_[A-Z0-9_]+", body[:80])
    return m.group().decode() if m else None


def parse_cues(body):
    """rwID_AUDIOCUES: ... -3, count, 0, then per cue: name, 12 words (the last = wave count), wave names."""
    i = body.find(b"\xfd\xff\xff\xff")
    if i < 0:
        return []
    n = struct.unpack_from("<I", body, i + 4)[0]
    o = i + 12
    cues = []
    try:
        for _ in range(n):
            ln = struct.unpack_from("<I", body, o)[0]
            name = body[o + 4:o + 4 + ln].decode("latin-1")
            o += 4 + ln
            words = struct.unpack_from("<12I", body, o)
            o += 48
            waves = []
            for _ in range(words[11]):
                ln = struct.unpack_from("<I", body, o)[0]
                waves.append(body[o + 4:o + 4 + ln].decode("latin-1"))
                o += 4 + ln
            floats = struct.unpack("<12f", struct.pack("<12I", *words))
            cues.append({"name": name, "waves": waves, "words": words, "floats": floats})
    except struct.error:
        pass
    return cues


def wave_dicts(d):
    """Every wave dictionary (chunk 0x809) in a buffer: [(dict name, [(wave name, rate, bytes)])]."""
    out = []
    for m in re.finditer(rb"\x09\x08\x00\x00", d):
        o = m.start()
        if o + 24 > len(d):
            continue
        size, ver = struct.unpack_from("<II", d, o + 4)
        if (ver >> 16) != 0x1C02 or o + 12 + size > len(d):
            continue
        if struct.unpack_from("<I", d, o + 12)[0] != 0x80A:
            continue
        hsize = struct.unpack_from("<I", d, o + 16)[0]
        hdr = d[o + 24:o + 24 + hsize]
        nm = re.findall(rb"[\x20-\x7e]{4,}", hdr)
        dname = nm[0].decode() if nm else "?"
        waves = []
        _waves_in(d, o, o + 12 + size, waves)
        out.append((dname, waves))
    return out


def _waves_in(d, o, end, out):
    while o + 12 <= end:
        cid, size, ver = struct.unpack_from("<III", d, o)
        if (ver >> 16) != 0x1C02:
            return
        b = d[o + 12:o + 12 + size]
        if cid == 0x803 and len(b) >= 0x80:
            name = b[0x70:max(0x80, len(b) - 0x20)].split(b"\0")[0].decode("latin-1")
            rate, _, nbytes = struct.unpack_from("<III", b, 4)
            out.append((name, rate, nbytes))
        if cid in (0x809, 0x802):
            _waves_in(d, o + 12, o + 12 + size, out)
        elif cid == 0x80C:
            _waves_in(d, o + 16, o + 12 + size, out)
        o += 12 + size


AUDIO_CLASSES = ("CAudioLocatorBehaviour", "CAudioLocatorBehaviour2D", "MusicTrigger", "CIGCTrigger",
                 "AudioGroup", "AudioGlobalMixer", "AudioReverb", "AudioSound3D", "AudioStream", "CAudioTransitions",
                 "CAudioUI")


def entity_strings(body):
    return [s.decode("latin-1") for s in re.findall(rb"[\x20-\x7e]{3,}", body)]


def scan_member(data):
    """Sound facts in one SH.ARC member."""
    info = {"cues": {}, "dicts": [], "objects": [], "zone": False}
    for o, cid, body in top_chunks(data):
        if cid == 0x71C:
            info["zone"] = True
        k = resource_kind(body) if cid == 0x716 else None
        if k == "rwID_AUDIOCUES":
            for c in parse_cues(body):
                info["cues"][c["name"].lower()] = c
        if cid == 0x704:
            s = entity_strings(body)
            cls = next((x.strip() for x in s[:3] if x.strip() in AUDIO_CLASSES), None)
            if cls:
                info["objects"].append((cls, s))
    info["dicts"] = wave_dicts(data)
    return info


def scan_game(game, log=print):
    zones, other = {}, {}
    names = sorted(game.members)
    for i, n in enumerate(names):
        if n.endswith((".txd", ".jpg", ".xml", ".png", ".lst")) or n.startswith("cinventoryitemdef"):
            continue
        try:
            data = game.members[n]()
        except Exception as e:  # a member that can't be read is reported, not fatal
            log("  can't read %s: %s" % (n, e))
            continue
        if b"rwID_AUDIOCUES" not in data and b"rwaID_WAVEDICT" not in data and b"Audio" not in data:
            continue
        info = scan_member(data)
        (zones if info["zone"] else other)[n] = info
    return zones, other


def cue_refs(info, all_cues):
    """Cue names the zone's sound objects use (strings of theirs that are a cue name somewhere)."""
    refs = []
    for cls, s in info["objects"]:
        for x in s:
            if x.lower() in all_cues or x.lower() in info["cues"]:
                refs.append((cls, x))
    return refs


def stream_refs(info):
    out = []
    for cls, s in info["objects"]:
        for x in s:
            if re.search(r"\.(rws|ads|vag|pss|at3)$", x, re.I):
                out.append((cls, x))
    return out


def object_label(cls, s):
    """A sound object's own strings minus the framework's (its messages and the cue it plays)."""
    skip = {"CBaseBehaviour", "CSystemCommands", cls}
    return [x for x in s if x not in skip and re.fullmatch(r"[A-Za-z0-9_./\\%-]{3,}", x)][:6]


# ---------------------------------------------------------------------------------------------- reports

def report(path, out):
    g = Game(path)
    w = out.write
    w("Sound data audit: %s\n%d SH.ARC files, %d disc files\n\n" % (path, len(g.members), len(g.disc)))
    zones, other = scan_game(g, lambda s: w(s + "\n"))
    all_cues = {}
    all_waves = {}  # every wave in any file's dictionary
    for n, info in list(zones.items()) + list(other.items()):
        all_cues.update(info["cues"])
        for dn, ws in info["dicts"]:
            for wv in ws:
                all_waves.setdefault(wv[0].lower(), []).append((n, dn))
    w("%d zones with sound data, %d other files with sound data (%s)\n" % (len(zones), len(other), ", ".join(sorted(other)) or "-"))
    w("%d different cues, %d different waves\n\n" % (len(all_cues), len(all_waves)))
    used_anywhere = {wv.lower() for c in all_cues.values() for wv in c["waves"]}
    problems = 0
    for n in sorted(zones):
        info = zones[n]
        zw = {wv[0].lower() for _, ws in info["dicts"] for wv in ws}
        lines = []
        for cls, cue in cue_refs(info, all_cues):
            c = info["cues"].get(cue.lower())
            if not c:
                where = "another file's cue set" if cue.lower() in all_cues else "no cue set at all"
                lines.append("  cue '%s' (%s) is not in this file's cue set (found in %s)" % (cue, cls, where))
                continue
            for wv in c["waves"]:
                if wv.lower() in all_waves:
                    continue
                streamed = wv.lower().startswith("movie") and any(f.lower().endswith(".ads") for _, f in stream_refs(info))
                lines.append("  cue '%s' (%s) plays wave '%s', which is in no wave dictionary%s" %
                             (cue, cls, wv, " (a cutscene's: streamed with its .ads, fine)" if streamed else ""))
                if streamed:
                    lines.pop()
        for cls, f in stream_refs(info):
            if g.disc and not g.disc_has(f.split("/")[-1]):
                lines.append("  %s file '%s' (%s) is not on the disc" % (f.rsplit(".", 1)[-1].upper(), f, cls))
        unused = sorted(zw - used_anywhere)
        problems += len(lines)
        w("%s: %d cues, %d waves in %s, %d sound objects\n" % (
            g.names.get(n, n), len(info["cues"]), len(zw), ", ".join(dn for dn, _ in info["dicts"]) or "no wave dictionary",
            len(info["objects"])))
        for ln in lines:
            w(ln + "\n")
        if unused:
            w("  waves loaded that no cue (in any file) plays: %s\n" % ", ".join(unused))
    # cues the game's code plays (characters, monsters, menus) aren't named by objects: check every cue's waves
    nowhere = collections.defaultdict(set)
    for n, info in list(zones.items()) + list(other.items()):
        for c in info["cues"].values():
            for wv in c["waves"]:
                if wv.lower() not in all_waves and not wv.lower().startswith("movie"):
                    nowhere[g.names.get(n, n)].add("%s -> %s" % (c["name"], wv))
    if nowhere:
        w("\ncues whose wave is in no wave dictionary in SH.ARC (may be streamed from a disc file, or missing):\n")
        for n in sorted(nowhere):
            w("  %s: %s\n" % (n, ", ".join(sorted(nowhere[n]))))
    w("\n%d problems found in the zones' own objects\n" % problems)


def compare(ps2_path, psp_path, out):
    w = out.write
    a, b = Game(ps2_path), Game(psp_path)
    za, oa = scan_game(a, lambda s: w(s + "\n"))
    zb, ob = scan_game(b, lambda s: w(s + "\n"))
    w("PS2: %s (%d zones with sound)\nPSP: %s (%d zones with sound)\n\n" % (ps2_path, len(za), psp_path, len(zb)))
    only_b = sorted(set(zb) - set(za))
    only_a = sorted(set(za) - set(zb))
    if only_b:
        w("zones only on PSP: %s\n" % ", ".join(only_b))
    if only_a:
        w("zones only on PS2: %s\n" % ", ".join(only_a))

    def waves(info):
        return {wv[0].lower(): wv for _, ws in info["dicts"] for wv in ws}

    def all_waves(zs, os_):
        r = {}
        for info in list(zs.values()) + list(os_.values()):
            r.update(waves(info))
        return r

    wa_all, wb_all = all_waves(za, oa), all_waves(zb, ob)
    totals = collections.Counter()
    for n in sorted(set(za) & set(zb)):
        A, B = za[n], zb[n]
        lines = []
        ca, cb = set(A["cues"]), set(B["cues"])
        for c in sorted(cb - ca):
            lines.append("  cue only on PSP: %s -> %s" % (B["cues"][c]["name"], ", ".join(B["cues"][c]["waves"])))
            totals["cues only on PSP"] += 1
        for c in sorted(ca - cb):
            lines.append("  cue only on PS2: %s" % A["cues"][c]["name"])
            totals["cues only on PS2"] += 1
        for c in sorted(ca & cb):
            x, y = A["cues"][c], B["cues"][c]
            if [s.lower() for s in x["waves"]] != [s.lower() for s in y["waves"]]:
                lines.append("  cue %s: PS2 waves %s, PSP waves %s" % (x["name"], x["waves"], y["waves"]))
                totals["cues with other waves"] += 1
            elif x["words"] != y["words"]:
                diff = [i for i in range(12) if x["words"][i] != y["words"][i]]
                lines.append("  cue %s: settings differ at %s (PS2 %s / PSP %s)" % (
                    x["name"], diff, [round(x["floats"][i], 3) if abs(x["floats"][i]) < 1e6 and x["words"][i] > 0xFFFF else x["words"][i] for i in diff],
                    [round(y["floats"][i], 3) if abs(y["floats"][i]) < 1e6 and y["words"][i] > 0xFFFF else y["words"][i] for i in diff]))
                totals["cues with other settings"] += 1
        wa, wb = waves(A), waves(B)
        for k in sorted(set(wb) - set(wa)):
            elsewhere = " (PS2 has it in another file)" if k in wa_all else ""
            lines.append("  wave only on PSP: %s (%d Hz, %d bytes)%s" % (wb[k][0], wb[k][1], wb[k][2], elsewhere))
            totals["waves only on PSP" + (" (moved on PS2)" if elsewhere else "")] += 1
        for k in sorted(set(wa) - set(wb)):
            lines.append("  wave only on PS2: %s" % wa[k][0])
            totals["waves only on PS2"] += 1
        for k in sorted(set(wa) & set(wb)):
            if wa[k][1] != wb[k][1] or abs(wa[k][2] - wb[k][2]) > max(64, wb[k][2] // 10):
                lines.append("  wave %s: PS2 %d Hz %d bytes, PSP %d Hz %d bytes" % (wa[k][0], wa[k][1], wa[k][2], wb[k][1], wb[k][2]))
                totals["waves at another rate/length"] += 1
        la = collections.Counter(c for c, _ in A["objects"])
        lb = collections.Counter(c for c, _ in B["objects"])
        for cls in sorted(set(la) | set(lb)):
            if la[cls] != lb[cls]:
                lines.append("  sound objects %s: PS2 %d, PSP %d" % (cls, la[cls], lb[cls]))
                totals["zones with other sound objects"] += 1
        sa = {x.lower() for cls, s in A["objects"] for x in object_label(cls, s)}
        for cls, s in B["objects"]:
            lab = object_label(cls, s)
            if lab and not any(x.lower() in sa for x in lab):
                lines.append("  PSP-only %s: %s" % (cls, " ".join(lab)))
        if lines:
            w("%s\n" % a.names.get(n, n))
            for ln in lines:
                w(ln + "\n")
    da = {k.split("/")[-1] for k in a.disc}
    db = {k.split("/")[-1] for k in b.disc}
    snd = re.compile(r"\.(RWS|ADS|VAG|AT3|VB|VH|BD|HD|SFX|PSS|PMF)$")
    ob_ = sorted(x for x in db - da if snd.search(x))
    oa_ = sorted(x for x in da - db if snd.search(x))
    if ob_:
        w("\nsound/movie files only on the PSP disc (%d): %s\n" % (len(ob_), ", ".join(ob_)))
    if oa_:
        w("sound/movie files only on the PS2 disc (%d): %s\n" % (len(oa_), ", ".join(oa_)))
    w("\nsummary: %s\n" % (", ".join("%s %d" % kv for kv in sorted(totals.items())) or "no differences"))
    w("waves in all: PS2 %d, PSP %d; only on PSP: %d\n" % (len(wa_all), len(wb_all), len(set(wb_all) - set(wa_all))))


def main(argv):
    args = [x for x in argv[1:]]
    out_path = None
    if "-o" in args:
        i = args.index("-o")
        out_path = args[i + 1]
        del args[i:i + 2]
    if len(args) < 2 or args[0] not in ("report", "compare") or (args[0] == "compare" and len(args) < 3):
        sys.exit(__doc__)
    out = open(out_path, "w", encoding="utf-8") if out_path else sys.stdout
    if args[0] == "report":
        report(args[1], out)
    else:
        compare(args[1], args[2], out)
    if out_path:
        out.close()
        print("written to %s" % out_path)


if __name__ == "__main__":
    try:
        main(sys.argv)
    except ValueError as e:
        sys.exit("error: %s" % e)
