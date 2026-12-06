#!/usr/bin/env python3
"""Import the PSP version's files (sho patch 0153; port 3010 in sho-origins-native: tools/psp, import_psp.bat): runs
pak_v2.py, then the other PSP ports in tools/psp (light_port.py, movie_port.py, room_light_port.py) in their 'auto'
mode, which build what they add from the PSP copy into build/pc/gamedata/psp/ (port 3305: SH_psp_v2.pak,
psp_lighting.txt, movies/, psp_room_light.bin) when missing or out of date.

  python tools/psp/psp_import.py                 the PSP copy found by psp_source.find_psp (psp_iso= in sho_pc.ini, ...)
  python tools/psp/psp_import.py <psp .iso|folder>   that one: checked, saved as psp_iso= in sho_pc.ini, then imported
  [--force]                                         rebuild everything
  --check                                           build nothing; exit 3 when the PSP data file (pak_v2.py,
                                                    psp/SH_psp_v2.pak, port 3302) is missing or older than a disc or
                                                    the tools ("[v2] out of date: ..."), else 0
  --quick                                           what play.bat runs before each start: port 3302 / 3304: builds
                                                    the PSP data file (psp/SH_psp_v2.pak) when it's missing or
                                                    older than a disc or the tools: with a PSP copy every option
                                                    (about 25 minutes), without one the PS2 bug fixes (seconds). A
                                                    PSP setting never needs a rebuild (only a restart). Nothing else.
  --find [<psp .iso|folder>]                        port 3010 (import_psp.bat's first step): checks that one (or finds
                                                    the PSP copy as above), saves it as psp_iso=, prints both discs;
                                                    exit 4 when there's no PSP copy, 2 when it isn't the PSP version

The launcher's Import PSP Files button runs this with the .iso picked. Nothing on either disc image is changed.
"""
import glob
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from psp_source import ROOT, _disc_kind  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
INI = os.path.join(ROOT, "build", "pc", "sho_pc.ini")


def set_ini(key, value):
    """Sets key=value in sho_pc.ini, keeping every other line (the game keeps psp_iso= when it saves)."""
    try:
        lines = open(INI, encoding="utf-8", errors="replace").read().splitlines()
    except OSError:
        lines = []
    out, done = [], False
    for line in lines:
        k, eq, _ = line.partition("=")
        if eq and not line.lstrip().startswith("#") and k.strip() == key:
            if not done:
                out.append("%s=%s" % (key, value))
            done = True
        else:
            out.append(line)
    if not done:
        out.append("%s=%s" % (key, value))
    os.makedirs(os.path.dirname(INI), exist_ok=True)
    open(INI, "w", encoding="utf-8", newline="\n").write("\n".join(out) + "\n")


def ports():
    # port 3304: pak_v2.py (the sound, the bug fixes and every geometry option, built with sound_port.py and
    # geo_port.py) first, then the other ports in name order (light, movies, room light)
    rest = [p for p in sorted(glob.glob(os.path.join(HERE, "*_port.py")))
            if os.path.basename(p) not in ("sound_port.py", "geo_port.py")]
    return [os.path.join(HERE, "pak_v2.py")] + rest


def check_or_quick(quick):
    """--check / --quick (see the top)."""
    from psp_source import migrate
    migrate(ROOT)  # port 3305: older PSP files into psp\ (once)
    from psp_source import find_ps2
    # port 3302: the PSP data file (pak_v2.py) holds every PSP option, so a setting never needs a rebuild: it is
    # built only when it isn't there yet, or a disc or the tools changed (before: geo_port.py's pak for the settings)
    v2 = os.path.join(HERE, "pak_v2.py")
    if not os.path.isfile(v2):
        return 0
    r = subprocess.run([sys.executable, "-u", v2, "auto", "--check"], cwd=ROOT)
    if r.returncode == 3 and quick:
        from psp_source import find_psp
        # port 3304: without a PSP copy too: then it holds the PS2 bug fixes (a few seconds)
        print("[import] building the PSP data file (once, or after a tools update; %s)"
              % ("about 25 minutes" if find_psp(ROOT) else "the PS2 bug fixes only: no PSP copy imported"), flush=True)
        subprocess.run([sys.executable, "-u", v2, "auto"], cwd=ROOT)
    return 0 if quick else r.returncode


def find(args):
    """--find (port 3010, see the top)."""
    from psp_source import migrate
    migrate(ROOT)  # port 3305: a PSP .iso in gamedata goes to gamedata\psp\ first
    from psp_source import find_ps2, find_psp
    ps2 = find_ps2(ROOT)
    print("[import] PS2 disc: %s" % (ps2 or "none found (build\\pc\\gamedata, or iso= in sho_pc.ini)"), flush=True)
    if args:
        psp = os.path.abspath(args[0])
        kind = _disc_kind(psp)
        if kind != "psp":
            print("%s is %s, not the PSP version (an .iso with PSP_GAME, or its folder)"
                  % (psp, "the PS2 disc" if kind == "ps2" else "not a game disc"), flush=True)
            return 2
    else:
        psp = find_psp(ROOT)
        if not psp:
            print("[import] no PSP copy found (psp_iso= in sho_pc.ini, or a PSP .iso in build\\pc\\gamedata)", flush=True)
            return 4
    set_ini("psp_iso", psp)
    print("[import] PSP copy: %s (saved as psp_iso= in sho_pc.ini)" % psp, flush=True)
    return 0 if ps2 else 1


def main(argv):
    args = argv[1:]
    force = "--force" in args
    check, quick = "--check" in args, "--quick" in args
    args = [a for a in args if a not in ("--force", "--check", "--quick")]
    if check or quick:
        return check_or_quick(quick)
    if "--find" in args:
        return find([a for a in args if a != "--find"])
    if len(args) > 1:
        sys.exit(__doc__)
    psp = None
    if args:
        psp = os.path.abspath(args[0])
        kind = _disc_kind(psp)
        if kind != "psp":
            print("%s is %s, not the PSP version (an .iso with PSP_GAME, or its folder)"
                  % (psp, "the PS2 disc" if kind == "ps2" else "not a game disc"), flush=True)
            return 2
        set_ini("psp_iso", psp)
        print("[import] PSP copy: %s (saved as psp_iso= in sho_pc.ini)" % psp, flush=True)
    rc = 0
    for p in ports():
        cmd = [sys.executable, "-u", p, "auto"] + ([psp] if psp else []) + (["--force"] if force else [])
        print("[import] %s" % os.path.basename(p), flush=True)
        r = subprocess.run(cmd, cwd=ROOT)
        if r.returncode:
            print("[import] %s ended with %d" % (os.path.basename(p), r.returncode), flush=True)
            rc = 1
    print("[import] done" if rc == 0 else "[import] done, with errors (above)", flush=True)
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv))
