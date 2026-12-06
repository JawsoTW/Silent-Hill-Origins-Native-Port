"""port 3100: compares two reference-replay folders (build\\pc\\replays\\<name> and one of its play_* runs).

    replay_compare.py <recording folder> [<play folder>]     (no play folder: the newest play_* inside the recording)

Reports, in plain words:
  - RAM hash lines: how many match, and the first pad read where they differ (the runs part there)
  - each RAM snapshot both have: how many bytes differ and in which 64 KB blocks (the first 20)
  - the sound: length of each, and how loud the difference is, second by second (the first 10 that differ)
  - the window pictures: which ones both have (look at them side by side; PNGs aren't decoded here)
  - the saves: which .sav files match byte for byte
The report also goes to compare.txt in the play folder. Standard library only (no zlib needed).
"""
import os
import struct
import sys


def out(lines, text=''):
    print(text)
    lines.append(text)


def read_hashes(folder):
    rows = {}
    try:
        with open(os.path.join(folder, 'ram_hash.txt')) as f:
            for line in f:
                p = line.split()
                if len(p) >= 6 and p[0] == 'read':
                    rows[int(p[1])] = p[5]
    except OSError:
        pass
    return rows


def read_wav(path):
    try:
        with open(path, 'rb') as f:
            data = f.read()
    except OSError:
        return None
    if len(data) < 44 or data[:4] != b'RIFF':
        return None
    return data[44:]


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    rec = sys.argv[1]
    if len(sys.argv) > 2:
        play = sys.argv[2]
    else:
        runs = sorted(d for d in os.listdir(rec) if d.startswith('play_') and os.path.isdir(os.path.join(rec, d)))
        if not runs:
            print('No play_* folder in %s yet: run play_replay.bat first.' % rec)
            return 1
        play = os.path.join(rec, runs[-1])
    lines = []
    out(lines, 'Recording: %s' % rec)
    out(lines, 'Play-back: %s' % play)
    out(lines)

    a, b = read_hashes(rec), read_hashes(play)
    both = sorted(set(a) & set(b))
    same = [n for n in both if a[n] == b[n]]
    first = next((n for n in both if a[n] != b[n]), None)
    out(lines, 'RAM hashes: %d in the recording, %d in the play-back, %d at the same reads, %d of those match.'
        % (len(a), len(b), len(both), len(same)))
    if first is None:
        out(lines, '  All the shared ones match: the game RAM was the same at every check.' if both else '  Nothing to compare.')
    else:
        out(lines, '  First difference at pad read %d (about %.1f s in at 60 reads a second).' % (first, first / 60.0))
    out(lines)

    snaps = sorted(f for f in os.listdir(rec) if f.startswith('ram_') and f.endswith('.bin'))
    for name in snaps:
        pa, pb = os.path.join(rec, name), os.path.join(play, name)
        if not os.path.exists(pb):
            continue
        with open(pa, 'rb') as fa, open(pb, 'rb') as fb:
            da, db = fa.read(), fb.read()
        blocks = []
        diff = 0
        for off in range(0, min(len(da), len(db)), 65536):
            x, y = da[off:off + 65536], db[off:off + 65536]
            if x != y:
                n = sum(1 for i in range(len(x)) if x[i] != y[i])
                diff += n
                blocks.append((off, n))
        if not blocks:
            out(lines, '%s: identical.' % name)
        else:
            out(lines, '%s: %d bytes differ in %d blocks of 64 KB; first ones: %s' % (
                name, diff, len(blocks), ', '.join('0x%07X (%d)' % (o, n) for o, n in blocks[:20])))
    if not snaps:
        out(lines, 'No RAM snapshots in the recording (it was shorter than one snapshot interval).')
    out(lines)

    wa, wb = read_wav(os.path.join(rec, 'audio.wav')), read_wav(os.path.join(play, 'audio.wav'))
    if wa is None or wb is None:
        out(lines, 'Sound: audio.wav missing in one of them.')
    else:
        sa, sb = len(wa) // 4, len(wb) // 4
        out(lines, 'Sound: %.1f s recorded, %.1f s played back.' % (sa / 48000.0, sb / 48000.0))
        shown = 0
        for sec in range(min(sa, sb) // 48000):
            x = struct.unpack('<%dh' % 96000, wa[sec * 192000:(sec + 1) * 192000])
            y = struct.unpack('<%dh' % 96000, wb[sec * 192000:(sec + 1) * 192000])
            d = (sum((x[i] - y[i]) ** 2 for i in range(0, 96000, 8)) / 12000.0) ** 0.5
            if d > 1.0:
                out(lines, '  second %d differs: about %.0f (of 32767) apart on average' % (sec, d))
                shown += 1
                if shown >= 10:
                    out(lines, '  (more not shown)')
                    break
        if shown == 0:
            out(lines, '  Every whole second both have is the same (sample for sample, near enough).')
    out(lines)

    shots = sorted(f for f in os.listdir(rec) if f.startswith('shot_') and f.endswith('.png'))
    common = [s for s in shots if os.path.exists(os.path.join(play, s))]
    out(lines, 'Pictures: %d in the recording, %d in both (compare them by eye): %s' % (
        len(shots), len(common), ', '.join(common[:10]) + (' ...' if len(common) > 10 else '')))

    sd_a, sd_b = os.path.join(rec, 'saves'), os.path.join(play, 'saves')
    if os.path.isdir(sd_a) and os.path.isdir(sd_b):
        for name in sorted(os.listdir(sd_a)):
            pb = os.path.join(sd_b, name)
            if not os.path.exists(pb):
                out(lines, 'Save %s: only in the recording.' % name)
                continue
            with open(os.path.join(sd_a, name), 'rb') as fa, open(pb, 'rb') as fb:
                out(lines, 'Save %s: %s' % (name, 'identical' if fa.read() == fb.read() else 'differs'))
    try:
        with open(os.path.join(play, 'compare.txt'), 'w') as f:
            f.write('\n'.join(lines) + '\n')
    except OSError:
        pass
    return 0


if __name__ == '__main__':
    sys.exit(main())
