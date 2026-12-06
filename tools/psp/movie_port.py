#!/usr/bin/env python3
"""PSP CUTSCENES (sho patch 0163): the PSP version's longer ending pictures, made into PS2 movies.

The PS2 and PSP versions have the same story cutscenes (same cut, same length; the PS2's are sharper and have
uncompressed sound), except the picture shown after each ending: the PSP's (SHO_GD / SHO_BAD / SHO_UFO.PMF, 24 s,
more animation) are twice as long as the PS2's (MOVIES\\S\\STATGN/BN/UN.PSS, 10-12 s). Neither has sound.

This turns the three PSP clips (H.264, 480x272) into the PS2's own movie format so the game plays them as its own:
MPEG-2 512x448 at 29.97, the picture in the PS2's 512x380 band at line 34, two copies like the disc (..W = 16:9, the
whole picture; ..N = 4:3, its middle three quarters), muxed like the disc's .PSS (16 KB packs of 4 PES packets).
They go to <PS2 disc's folder>\\movies\\STAT{G,B,U}{N,W}.PSS; with PC SETTINGS > PSP > PSP CUTSCENES on, the game
reads those in place of the disc's (ps2_iso.cpp, Support.h). Nothing on either disc is changed.

  python tools/psp/movie_port.py auto [<psp game>] [--force]   (psp_import.py / the launcher's Import PSP Files)
  python tools/psp/movie_port.py make <psp game> <out folder>  just make the six files

Needs ffmpeg: PS2X_FFMPEG, ffmpeg on PATH, or the one the build downloads (.tools\\runtime\\build*\\ThirdParty\\
ffmpeg*-prefix\\src\\ffmpeg_external\\bin\\ffmpeg.exe).
"""
import glob
import json
import os
import shutil
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from psp_source import find_ps2, find_psp, source_stamp, ROOT, psp_dir, migrate  # noqa: E402
import audio_audit as aa  # noqa: E402

# PSP clip -> the PS2 movie it stands in for (MOVIES\S\<name>N.PSS / <name>W.PSS)
CLIPS = (("SHO_GD", "STATG"), ("SHO_BAD", "STATB"), ("SHO_UFO", "STATU"))
OUT_NAMES = [ps2 + v + ".PSS" for _, ps2 in CLIPS for v in "NW"]

# the PS2's frame: 512x448, picture 512x380 from line 34 (the disc's movies, cropdetect); the PSP's: 480x272,
# picture 480x232 from line 20
PS2_W, PS2_H, PS2_PIC_H, PS2_PIC_Y = 512, 448, 380, 34
PSP_PIC_W, PSP_PIC_H, PSP_PIC_Y = 480, 232, 20

PACK = 16384        # the disc's .PSS: a pack header every 16 KB ...
PES_MAX = 4096      # ... and PES packets of at most 4096 bytes (4 to a pack)
PES_HDR = 19        # start code, length, 0x83 flags + 10 bytes of header data (PTS/DTS + stuffing), as on the disc
MUX_RATE = 7500     # x 50 bytes/s = 3 Mbit/s (the disc's)
FRAME = 3003        # 90 kHz ticks per frame at 29.97
PTS_BASE = 11700    # the disc's first PTS (0.13 s)


def find_ffmpeg(root):
    cands = [os.environ.get("PS2X_FFMPEG", ""), shutil.which("ffmpeg") or ""]
    for pat in (".tools/runtime/build*/ThirdParty/ffmpeg*-prefix/src/ffmpeg_external/bin/ffmpeg*",
                "build/*/ThirdParty/ffmpeg*-prefix/src/ffmpeg_external/bin/ffmpeg*"):
        cands += sorted(glob.glob(os.path.join(root, pat)))
    for c in cands:
        if c and os.path.isfile(c) and os.path.basename(c).lower() in ("ffmpeg", "ffmpeg.exe"):
            return c
    return None


def psp_clip(psp, name):
    """The clip's MPEG program stream (the .PMF without its PSMF header) from a PSP .iso or folder."""
    rel = "PSP_GAME/USRDIR/MOVIES/%s.PMF" % name
    if os.path.isdir(psp):
        p = os.path.join(psp, *rel.split("/"))
        if not os.path.isfile(p):  # case
            for dp, _, fs in os.walk(psp):
                for f in fs:
                    if f.upper() == name + ".PMF":
                        p = os.path.join(dp, f)
        data = open(p, "rb").read()
    else:
        data = aa.Iso(psp).read(rel)
    if data[:4] != b"PSMF":
        raise ValueError("%s is not a PSMF movie" % name)
    off = struct.unpack_from(">I", data, 8)[0] or 2048
    return data[off:]


def encode_es(ffmpeg, src, out, wide):
    """H.264 480x272 -> MPEG-2 elementary stream 512x448 like the disc's (MP@ML, closed GOPs of 15, 2 B frames)."""
    if wide:  # 16:9: the whole picture
        crop = "crop=%d:%d:0:%d" % (PSP_PIC_W, PSP_PIC_H, PSP_PIC_Y)
    else:     # 4:3: its middle three quarters (the disc's N movies are the W ones' middle, checked on SCN18)
        w = PSP_PIC_W * 3 // 4
        crop = "crop=%d:%d:%d:%d" % (w, PSP_PIC_H, (PSP_PIC_W - w) // 2, PSP_PIC_Y)
    vf = ("%s,scale=%d:%d:flags=lanczos:in_range=pc:out_range=tv,format=yuv420p,"
          "pad=%d:%d:0:%d:black,setsar=1" % (crop, PS2_W, PS2_PIC_H, PS2_W, PS2_H, PS2_PIC_Y))
    cmd = [ffmpeg, "-hide_banner", "-loglevel", "error", "-y", "-f", "mpeg", "-i", src, "-map", "0:v:0", "-an",
           "-vf", vf, "-r", "30000/1001", "-c:v", "mpeg2video", "-profile:v", "4", "-level:v", "8",
           "-b:v", "2600k", "-maxrate", "3000k", "-minrate", "0", "-bufsize", "1835008",
           "-g", "15", "-bf", "2", "-flags", "+cgop", "-sc_threshold", "1000000000",
           "-aspect", "16:9" if wide else "4:3", "-qmin", "1", "-f", "mpeg2video", out]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode or not os.path.isfile(out) or os.path.getsize(out) < 4096:
        raise RuntimeError("ffmpeg failed: %s" % (r.stderr.strip()[-400:] or r.returncode))


def pictures(es):
    """(offset, pts, dts) of every picture in an MPEG-2 elementary stream, in stream order."""
    out = []
    gop_base = 0  # display number of the current GOP's first picture
    gop_count = 0
    k = 0
    i = es.find(b"\0\0\1")
    while i >= 0 and i + 6 <= len(es):
        code = es[i + 3]
        if code == 0xB8:  # GOP: the pictures so far are done
            gop_base += gop_count
            gop_count = 0
        elif code == 0x00:
            tr = (es[i + 4] << 2) | (es[i + 5] >> 6)
            ptype = (es[i + 5] >> 3) & 7
            disp = gop_base + tr
            gop_count += 1
            pts = PTS_BASE + (disp + 1) * FRAME
            dts = PTS_BASE + k * FRAME
            out.append((i, pts, dts if ptype != 3 else pts))
            k += 1
        i = es.find(b"\0\0\1", i + 3)
    return out


def ts_bytes(prefix, t):
    return bytes([(prefix << 4) | (((t >> 30) & 7) << 1) | 1, (t >> 22) & 0xFF, (((t >> 15) & 0x7F) << 1) | 1,
                  (t >> 7) & 0xFF, ((t & 0x7F) << 1) | 1])


def pack_header(scr):
    base, ext = scr, 0
    b = bytes([0x44 | (((base >> 30) & 7) << 3) | ((base >> 28) & 3),
               (base >> 20) & 0xFF,
               (((base >> 15) & 0x1F) << 3) | 0x04 | ((base >> 13) & 3),
               (base >> 5) & 0xFF,
               ((base & 0x1F) << 3) | 0x04 | ((ext >> 7) & 3),
               ((ext & 0x7F) << 1) | 1])
    m = MUX_RATE << 2 | 3
    return b"\0\0\1\xBA" + b + bytes([(m >> 16) & 0xFF, (m >> 8) & 0xFF, m & 0xFF, 0xF8])


# the disc's system header (video only: rate bound, 1 video stream 0xE0 with a 232 KB buffer)
SYSTEM_HEADER = bytes.fromhex("000001bb0009803a9900217fe0e706")


def mux_pss(es):
    """An MPEG-2 elementary stream -> a .PSS laid out like the disc's."""
    pics = pictures(es)
    pi = 0
    out = bytearray()
    pos = 0
    npack = 0
    while pos < len(es):
        pack = bytearray(pack_header(npack * PACK * 90000 // (MUX_RATE * 50)))
        if npack == 0:
            pack += SYSTEM_HEADER
        while len(pack) < PACK and pos < len(es):
            room = PACK - len(pack)
            size = min(PES_MAX, room)
            if room - size and room - size < 6:  # leave room for a padding packet, or none
                size = room - 6
            if size <= PES_HDR:  # no room for data: pad the pack out
                break
            payload = min(size - PES_HDR, len(es) - pos)
            left = room - PES_HDR - payload
            if 0 < left < 6:  # the stream ends here but a padding packet wouldn't fit: a little less now
                payload -= 6
            while pi < len(pics) and pics[pi][0] < pos:
                pi += 1
            hdr = bytearray()
            if pi < len(pics) and pics[pi][0] < pos + payload:  # a picture starts here: its time stamps
                _, pts, dts = pics[pi]
                if pts != dts:
                    hdr += b"\x83\xC0\x0A" + ts_bytes(3, pts) + ts_bytes(1, dts)
                else:
                    hdr += b"\x83\x80\x0A" + ts_bytes(2, pts) + b"\xFF" * 5
            else:
                hdr += b"\x83\x00\x0A" + b"\xFF" * 10
            pack += b"\0\0\1\xE0" + struct.pack(">H", len(hdr) + payload) + hdr + es[pos:pos + payload]
            pos += payload
        if len(pack) < PACK:  # the end: the rest of the pack is padding
            n = PACK - len(pack)
            pack += b"\0\0\1\xBE" + struct.pack(">H", n - 6) + b"\xFF" * (n - 6)
        assert len(pack) == PACK
        out += pack
        npack += 1
    return bytes(out) + b"\0\0\1\xB9"


def make(psp, out_dir, ffmpeg, log=print):
    os.makedirs(out_dir, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="sho_movies_") as tmp:
        for clip, ps2 in CLIPS:
            src = os.path.join(tmp, clip + ".mpg")
            open(src, "wb").write(psp_clip(psp, clip))
            for wide in (False, True):
                es_path = os.path.join(tmp, "%s_%d.m2v" % (clip, wide))
                encode_es(ffmpeg, src, es_path, wide)
                es = open(es_path, "rb").read()
                name = ps2 + ("W" if wide else "N") + ".PSS"
                data = mux_pss(es)
                tmp_out = os.path.join(out_dir, name + ".part")
                open(tmp_out, "wb").write(data)
                os.replace(tmp_out, os.path.join(out_dir, name))
                log("[movies] %s from %s.PMF: %d frames, %.1f MB" % (name, clip, len(pictures(es)), len(data) / 1e6))


def auto(root, force=False, psp_override=None, log=print):
    """Makes <PS2 disc's folder>\\movies\\STAT*.PSS when missing or when the PSP copy or this tool changed.
    0 = fine (also without a PSP copy or ffmpeg: PSP CUTSCENES stays greyed out)."""
    migrate(root, log)  # port 3305
    ps2 = find_ps2(root)
    if not ps2:
        log("[movies] no PS2 disc found (build\\pc\\gamedata, or iso= in sho_pc.ini): PSP CUTSCENES not made")
        return 0
    psp = psp_override or find_psp(root)
    if not psp:
        log("[movies] no PSP copy found: PSP CUTSCENES stays greyed out")
        return 0
    out_dir = os.path.join(psp_dir(ps2), "movies")  # port 3305: psp\movies\ next to the disc
    st_path = os.path.join(out_dir, "movies.stamp")
    try:
        want = source_stamp(os.path.abspath(__file__), {"psp": psp})
    except OSError as e:
        log("[movies] %s" % e)
        return 0
    try:
        have = json.load(open(st_path))
    except (OSError, ValueError):
        have = None
    if not force and have == want and all(os.path.isfile(os.path.join(out_dir, n)) for n in OUT_NAMES):
        return 0
    ffmpeg = find_ffmpeg(root)
    if not ffmpeg:
        log("[movies] no ffmpeg found (PATH, PS2X_FFMPEG or the build's own download): PSP CUTSCENES not made")
        return 0
    log("[movies] making the PSP's ending pictures as PS2 movies (%s; under a minute, again only when the PSP copy "
        "changes)" % ffmpeg)
    try:
        make(psp, out_dir, ffmpeg, log)
        json.dump(want, open(st_path, "w"))
    except (ValueError, RuntimeError, OSError, KeyError) as e:
        log("[movies] not made: %s" % e)
        for n in OUT_NAMES:  # never half a set
            if os.path.isfile(os.path.join(out_dir, n)):
                os.remove(os.path.join(out_dir, n))
        return 1
    return 0


def main(argv):
    if argv[:1] == ["auto"]:
        rest = [a for a in argv[1:] if a != "--force"]
        return auto(ROOT, force="--force" in argv, psp_override=rest[0] if rest else None)
    if argv[:1] == ["make"] and len(argv) == 3:
        ffmpeg = find_ffmpeg(ROOT)
        if not ffmpeg:
            sys.exit("no ffmpeg found")
        make(argv[1], argv[2], ffmpeg)
        return 0
    sys.exit(__doc__)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
