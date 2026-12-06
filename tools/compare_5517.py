#!/usr/bin/env python3
"""Port 5517: diff two call traces (recompiled reference vs hand-written) and list where they part.

  python compare_5517.py trace5517_ref.bin trace5517_hw.bin [functions.csv] [--out report.txt] [--floats]

v2/v3: only the arguments a function takes are compared (v3: the nargs column, counted from the game's own code;
else the args column; unknown = all 4),
two addresses on the main thread's stack count as equal, and f12/f13 only with --floats.

Each trace record = one call reaching a game function: {function, game thread, a0-a3, f12, f13}. Calls are lined
up per game thread. Where both runs call the same function at the same point but with other arguments, the
CALLER (or something it called just before) computed something different: that's the place to look. Where the
functions themselves differ, the runs took another path; the tool finds the next point where they agree again.
Plain Python 3, standard library only.
"""
import collections, csv, os, struct, sys

REC = struct.Struct('<II4QII')


def load(path):
    per = collections.defaultdict(list)
    with open(path, 'rb') as f:
        data = f.read()
    n = len(data) // REC.size
    for i in range(n):
        fn, th, a0, a1, a2, a3, f12, f13 = REC.unpack_from(data, i * REC.size)
        per[th].append((fn, (a0, a1, a2, a3), f12, f13, i))
    return per, n


def int_args(args):
    """How many of a0-a3 the function takes, from its FUNCTIONS.csv args ("(obj, x)"); None = unknown (all 4)."""
    a = (args or '').strip()
    if not a.startswith('(') or '...' in a:
        return None
    inner = a[1:a.rfind(')')].strip() if ')' in a else a[1:]
    if not inner:
        return 0
    parts = [p.strip() for p in inner.split(',') if p.strip()]
    return min(4, sum(1 for p in parts if not p.lower().startswith(('f12', 'f13', 'f14', 'f15'))))


NARGS = {}


def names(path):
    out = {}
    if path and os.path.exists(path):
        csv.field_size_limit(10 ** 8)
        with open(path, newline='', encoding='utf-8', errors='replace') as f:
            for r in csv.DictReader(f):
                try:
                    out[int(r['address'], 16)] = r['name']
                    if r.get('nargs', '').strip().isdigit():  # v3: counted from the game's code (a0-a3 read before set)
                        NARGS[int(r['address'], 16)] = int(r['nargs'])
                    elif 'args' in r:
                        NARGS[int(r['address'], 16)] = int_args(r['args'])
                except (ValueError, KeyError):
                    pass
    return out


STACK = (0x01F00000, 0x02000000)  # the main thread's stack: hand-written frames are sized differently


def differs(fn, ra, rb, floats):
    n = NARGS.get(fn)
    n = 4 if n is None else n
    for k in range(n):
        x, y = ra[1][k], rb[1][k]
        if x != y and not (STACK[0] <= (x & 0xFFFFFFFF) < STACK[1] and STACK[0] <= (y & 0xFFFFFFFF) < STACK[1]):
            return True
    return floats and (ra[2] != rb[2] or ra[3] != rb[3])


def resync(a, b, i, j, window=4000, need=8):
    """The nearest (i2, j2) (fewest calls skipped on both sides) where both runs make `need` equal calls in a row."""
    keys_b = collections.defaultdict(list)
    for jj in range(j, min(len(b), j + window)):
        k = tuple(x[0] for x in b[jj:jj + need])
        if len(k) == need:
            keys_b[k].append(jj)
    best = None
    for ii in range(i, min(len(a), i + window)):
        if best and ii - i >= best[0]:
            break
        k = tuple(x[0] for x in a[ii:ii + need])
        for jj in keys_b.get(k, ()):
            cost = (ii - i) + (jj - j)
            if not best or cost < best[0]:
                best = (cost, ii, jj)
            break  # the list is in order: the first is the nearest for this ii
    return (best[1], best[2]) if best else None


def main():
    args = [x for x in sys.argv[1:] if not x.startswith('--')]
    out = sys.argv[sys.argv.index('--out') + 1] if '--out' in sys.argv else None
    floats = '--floats' in sys.argv
    if '--out' in sys.argv:
        args.remove(out)
    if len(args) < 2:
        print(__doc__)
        return
    ref, nr = load(args[0])
    hw, nh = load(args[1])
    nm = names(args[2] if len(args) > 2 else os.path.join(os.path.dirname(os.path.abspath(__file__)), 'functions.csv'))
    N = lambda fn: f'0x{fn:X} {nm.get(fn, "")}'
    lines = [f'reference {nr} calls, hand-written {nh} calls']
    arg_diffs = []   # (first index in hw, thread, ref rec, hw rec, context)
    paths = []
    per_fn = collections.Counter()
    for th in sorted(set(ref) & set(hw)):
        a, b = ref[th], hw[th]
        i = j = 0
        same = 0
        while i < len(a) and j < len(b):
            ra, rb = a[i], b[j]
            if ra[0] == rb[0]:
                if differs(ra[0], ra, rb, floats):
                    per_fn[ra[0]] += 1
                    if len(arg_diffs) < 400:
                        ctx = [N(x[0]) for x in b[max(0, j - 12):j]]
                        arg_diffs.append((rb[4], th, ra, rb, ctx))
                else:
                    same += 1
                i += 1
                j += 1
                continue
            r = resync(a, b, i, j)
            if len(paths) < 200:
                paths.append((rb[4], th, i, j, [N(x[0]) for x in a[i:i + 6]], [N(x[0]) for x in b[j:j + 6]],
                              [N(x[0]) for x in b[max(0, j - 8):j]], r))
            if not r:
                break
            i, j = r
        lines.append(f'thread {th}: {len(a)} / {len(b)} calls, {same} lined up with the same arguments')
    lines.append(f'\n== functions called with other arguments (most often first; {len(per_fn)} functions)')
    for fn, c in per_fn.most_common(60):
        lines.append(f'{c:8d}  {N(fn)}')
    lines.append('\n== the first calls with other arguments, in the order the hand-written run made them')
    for idx, th, ra, rb, ctx in sorted(arg_diffs)[:80]:
        n = NARGS.get(rb[0])
        diff = [f'a{k} {ra[1][k]:#x} -> {rb[1][k]:#x}' for k in range(4 if n is None else n) if ra[1][k] != rb[1][k]]
        if floats and ra[2] != rb[2]:
            diff.append(f'f12 {ra[2]:#010x} -> {rb[2]:#010x}')
        if floats and ra[3] != rb[3]:
            diff.append(f'f13 {ra[3]:#010x} -> {rb[3]:#010x}')
        lines.append(f'#{idx} thread {th}: {N(rb[0])}: ' + ', '.join(diff))
        lines.append('     after: ' + ' > '.join(ctx[-6:]))
    lines.append('\n== where the runs took other paths (reference next | hand-written next | hand-written before)')
    for idx, th, i, j, na, nb, before, r in sorted(paths)[:40]:
        lines.append(f'#{idx} thread {th}: ref {" > ".join(na)}\n     hw  {" > ".join(nb)}\n     before: {" > ".join(before)}'
                     + ('' if r else '\n     (no common point found again)'))
    text = '\n'.join(lines)
    if out:
        with open(out, 'w', encoding='utf-8') as f:
            f.write(text + '\n')
    print(text)


if __name__ == '__main__':
    main()
