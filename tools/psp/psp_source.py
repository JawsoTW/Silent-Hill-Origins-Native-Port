#!/usr/bin/env python3
"""Where the PS2 disc and the PSP version are (shared by the PSP ports: sound_port.py, sho patch 0153, and others).

  find_ps2(root)  the PS2 disc: iso= in build/pc/sho_pc.ini, build/pc/gamedata/Silent Hill Origins.iso, or any PS2
                  .iso in build/pc/gamedata
  find_psp(root)  the PSP version: psp_iso= in build/pc/sho_pc.ini (the launcher's Import PSP Files), an .iso (or a disc folder) in build/pc/gamedata/psp, a PSP .iso in
                  build/pc/gamedata, or the folder "PSP Data" in the project; None if there's none
  source_stamp(tool, {key: path})  what a built file was made from (the tool, audio_audit.py, each source's path,
                  size and date), to rebuild only when one changes
  psp_dir(ps2)    port 3305: where every PSP-made file goes: psp/ next to the PS2 disc (SH_psp_v2.pak,
                  psp_lighting.txt, psp_room_light.bin, movies/STAT*.PSS, and the PSP .iso itself)
  migrate(root)   port 3305: moves those files from where older tools left them (next to the disc, sound/, movies/;
                  a PSP .iso in gamedata) into psp/ once, their stamps pointing at the new places (nothing rebuilt)
Run on its own it prints what it finds.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import audio_audit as aa  # noqa: E402

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))


def _ini_get(path, key):
    try:
        for line in open(path, encoding="utf-8", errors="replace"):
            k, eq, v = line.partition("=")
            if eq and k.strip() == key and not line.lstrip().startswith("#"):
                c = v.find("  #")
                return (v if c < 0 else v[:c]).strip()
    except OSError:
        pass
    return ""


def _disc_kind(path):
    """'ps2', 'psp' or None for an .iso or a folder."""
    try:
        if os.path.isdir(path):
            names = {x.upper() for x in os.listdir(path)}
            if "PSP_GAME" in names or "UMD_DATA.BIN" in names:
                return "psp"
            if "SYSTEM.CNF" in names:
                return "ps2"
            return "psp" if any(x.upper() == "SH.ARC" for _, _, fs in os.walk(path) for x in fs) else None
        files = aa.Iso(path).files
        tops = {k.split("/")[0] for k in files}
        if "PSP_GAME" in tops or "UMD_DATA.BIN" in tops:
            return "psp"
        if "SYSTEM.CNF" in tops:
            return "ps2"
    except Exception:
        pass
    return None


def source_stamp(tool, paths):
    import hashlib
    h = hashlib.sha256()
    for p in [tool, os.path.join(os.path.dirname(os.path.abspath(__file__)), "audio_audit.py")]:
        h.update(open(p, "rb").read())
    out = {"tool": h.hexdigest()}
    for k, p in paths.items():
        st = os.stat(p)
        out[k] = [os.path.abspath(p), st.st_size, int(st.st_mtime)]
    return out


def find_ps2(root):
    gd = os.path.join(root, "build", "pc", "gamedata")
    iso = _ini_get(os.path.join(root, "build", "pc", "sho_pc.ini"), "iso")
    cands = ([iso] if iso else []) + [os.path.join(gd, "Silent Hill Origins.iso")] + \
        sorted(os.path.join(gd, x) for x in (os.listdir(gd) if os.path.isdir(gd) else []) if x.lower().endswith(".iso"))
    for c in cands:
        if c and os.path.isfile(c) and _disc_kind(c) == "ps2":
            return c
    return None


def psp_dir(ps2):
    """port 3305: the folder for everything PSP-made, next to the PS2 disc image"""
    return os.path.join(os.path.dirname(os.path.abspath(ps2)), "psp")


MIGRATE = [("sound/SH_psp_v2.pak", "SH_psp_v2.pak"), ("sound/SH_psp_v2.pak.stamp", "SH_psp_v2.pak.stamp"),
           ("psp_lighting.txt", "psp_lighting.txt"), ("psp_lighting.txt.stamp", "psp_lighting.txt.stamp"),
           ("psp_room_light.bin", "psp_room_light.bin"), ("psp_room_light.bin.stamp", "psp_room_light.bin.stamp")] + \
          [("movies/" + n, "movies/" + n) for n in ("STATGN.PSS", "STATGW.PSS", "STATBN.PSS", "STATBW.PSS", "STATUN.PSS",
                                                     "STATUW.PSS", "movies.stamp")]


def migrate(root, log=print):
    """port 3305 (see the top). Returns the number of files moved."""
    import json
    ps2 = find_ps2(root)
    if not ps2:
        return 0
    disc_dir = os.path.dirname(os.path.abspath(ps2))
    new = psp_dir(ps2)
    moved = []
    # the PSP .iso when it lies in gamedata next to the PS2 disc (psp_iso= in sho_pc.ini is followed if it pointed there)
    ini = os.path.join(root, "build", "pc", "sho_pc.ini")
    for x in sorted(os.listdir(disc_dir)):
        p = os.path.join(disc_dir, x)
        if x.lower().endswith(".iso") and os.path.isfile(p) and _disc_kind(p) == "psp":
            to = os.path.join(new, x)
            if not os.path.exists(to):
                os.makedirs(new, exist_ok=True)
                os.replace(p, to)
                moved.append((p, to))
                if os.path.normcase(os.path.abspath(_ini_get(ini, "psp_iso") or "")) == os.path.normcase(p):
                    _ini_set(ini, "psp_iso", to)
    for a, b in MIGRATE:
        src, dst = os.path.join(disc_dir, *a.split("/")), os.path.join(new, *b.split("/"))
        if os.path.isfile(src) and not os.path.exists(dst):
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            os.replace(src, dst)
            moved.append((src, dst))
    # stamps that name a moved file (the PSP .iso) name its new place: same file, same size and date, no rebuild
    if moved:
        renames = {os.path.normcase(a): b for a, b in moved}
        for b in [x[1] for x in MIGRATE if x[1].endswith(".stamp")]:
            st = os.path.join(new, *b.split("/"))
            try:
                d = json.load(open(st))
            except (OSError, ValueError):
                continue
            changed = False
            for k, v in d.items():
                if isinstance(v, list) and v and isinstance(v[0], str) and os.path.normcase(v[0]) in renames:
                    v[0] = renames[os.path.normcase(v[0])]
                    changed = True
            if changed:
                json.dump(d, open(st, "w"))
        for a, b in moved:
            log("[psp] moved %s to %s (port 3305: every PSP file in %s)" % (a, b, new))
        if os.path.isdir(os.path.join(disc_dir, "movies")) and not os.listdir(os.path.join(disc_dir, "movies")):
            os.rmdir(os.path.join(disc_dir, "movies"))
    return len(moved)


def _ini_set(path, key, value):
    try:
        lines = open(path, encoding="utf-8").read().splitlines()
    except OSError:
        return
    for i, l in enumerate(lines):
        if l.split("=", 1)[0].strip() == key:
            rest = l.split("#", 1)
            lines[i] = "%s=%s%s" % (key, value, ("  #" + rest[1]) if len(rest) > 1 else "")
    open(path, "w", encoding="utf-8").write("\n".join(lines) + "\n")


def find_psp(root):
    gd = os.path.join(root, "build", "pc", "gamedata")
    imported = _ini_get(os.path.join(root, "build", "pc", "sho_pc.ini"), "psp_iso")  # the launcher's Import PSP Files
    cands = [imported] if imported else []
    for d in (os.path.join(gd, "psp"), gd):
        if os.path.isdir(d):
            cands += sorted(os.path.join(d, x) for x in os.listdir(d)
                            if x.lower().endswith(".iso") or (d.endswith("psp") and os.path.isdir(os.path.join(d, x))))
    cands.append(os.path.join(root, "PSP Data"))
    for c in cands:
        if os.path.exists(c) and _disc_kind(c) == "psp":
            return c
    return None


if __name__ == "__main__":
    print("PS2 disc:", find_ps2(ROOT))
    print("PSP version:", find_psp(ROOT))
