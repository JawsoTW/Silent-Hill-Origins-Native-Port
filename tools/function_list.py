#!/usr/bin/env python3
"""function_list.py (port 6100): one list of every hand-written game function, kept up to date by a script.

Run it with function_list.bat in the project folder (no Claude needed). It reads only files already in the folder:

  decomp\\FUNCTIONS.csv           what each function is (name, area, batch, test kit, file)
  decomp\\src\\*.cpp               the hand-written functions themselves (PS2X_DECOMP line, markers, "port NNNN" notes,
                                  .beforeNNNN copies that a source-changing patch left behind)
  decomp\\BATCHES.txt, SET_ASIDE.md  how each was tested in the cloud kit
  tools\\sho_functions.csv        each function's start and end in the game code
  ports\\**\\*.patch, ports\\README.md   which patch changed which hand-written file, and the patch names
  decomp\\HANDWRITTEN_CHANGES.csv patch -> file list for the big source changes delivered without a .patch (5508,
                                  5516, 5519...), kept and added to by this script
  decomp\\HANDWRITTEN_NOTES.csv   hand-kept findings (bad / fixed / watch / ok + a note); never overwritten, only read
  .tools\\PS2Recomp\\core   the PC code: every place it names an address INSIDE a hand-written function (a
                                  call-site hook, a register read at a return address, like librw's kAfterWorld at
                                  0x19DB14 in NewKeyObject_19DAC8). Hand-written code never passes those spots.
  the game ELF (tools\\elf_path.txt)  to tell a jal call site (port 5514 passes those) from any other inside address
  build\\pc\\decomp.ini, newest build\\pc\\logs\\*.log  which are in use, and what the in-game checker said
  build\\pc\\logs\\decomp_search*\\RESULT.txt  functions the find_stuck searches named

Writes (in decomp\\):
  HANDWRITTEN.md          summary + the functions to look at first + the full table
  HANDWRITTEN.csv         one row per function (open in Excel)
  HANDWRITTEN_IOP.csv     the hand-written IOP functions (decomp\\iop)
  HANDWRITTEN_STATE.csv   each file's hash from this run, so the next run lists what changed since

  function_list.bat                     rebuild the list, print the summary and what to look at first
  function_list.bat 19DAC8 EntryUnlink  rebuild, then show everything known about these (address or name part)
  function_list.bat --fast 19DAC8       just look up in the last HANDWRITTEN.csv (no rebuild)
  function_list.bat --problems          rebuild, print every flagged function
"""
import argparse, bisect, csv, glob, hashlib, os, re, struct, sys, time

ap = argparse.ArgumentParser(description='list of every hand-written game function (port 6100)')
ap.add_argument('find', nargs='*', help='addresses or name parts to show in full')
ap.add_argument('--root', default=os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ap.add_argument('--fast', action='store_true', help="don't rebuild, only look up in the last HANDWRITTEN.csv")
ap.add_argument('--problems', action='store_true', help='print every flagged function, not only the first 40')
ap.add_argument('--runtime', action='append', help='PC source folder(s) (default .tools\\runtime\\core)')
ap.add_argument('--log', help='game log to read (default: newest build\\pc\\logs\\*.log with [decomp] lines)')
ap.add_argument('--elf', help='game ELF (default: tools\\elf_path.txt)')
a = ap.parse_args()
R = os.path.abspath(a.root)
D = os.path.join(R, 'decomp')
OUT_CSV = os.path.join(D, 'HANDWRITTEN.csv')
COLS = ['address', 'name', 'file', 'kind', 'status', 'why', 'in_use', 'tested', 'patches', 'pc_inside', 'pc_names_it',
        'checker', 'ran', 'time', 'game_checks', 'search_partners', 'calls_hw', 'called_by_hw', 'changed', 'markers', 'list_diff', 'note', 'area', 'batch', 'size']


def p(*parts):
    return os.path.join(R, *parts)


def read(path):
    try:
        with open(path, encoding='utf-8', errors='replace') as f:
            return f.read()
    except OSError:
        return ''


def hx(v):
    return f'0x{v:06X}'


def show(rows):
    for r in rows:
        print(f"\n{r['address']} {r['name']}  [{r['status']}]")
        for k in COLS[2:]:
            if r.get(k):
                v = r[k] if len(r[k]) <= 400 else r[k][:400] + ' ... (full list in HANDWRITTEN.csv)'
                print(f'  {k:15} {v}')


def match(rows, words):
    out = []
    for w in words:
        wl = w.lower().removeprefix('0x')
        try:
            v = int(wl, 16)
        except ValueError:
            v = None
        for r in rows:
            if (v is not None and int(r['address'], 16) == v) or wl in r['name'].lower() or wl in r['file'].lower():
                if r not in out:
                    out.append(r)
    return out


if a.fast:
    if not os.path.exists(OUT_CSV):
        sys.exit('no decomp\\HANDWRITTEN.csv yet: run function_list.bat without --fast once')
    with open(OUT_CSV, newline='', encoding='utf-8') as f:
        rows = list(csv.DictReader(f))
    m = match(rows, a.find)
    show(m[:60])
    print(f'\n{len(m)} found' + (' (first 60 shown)' if len(m) > 60 else ''))
    sys.exit(0)

t0 = time.time()

# ---------- what the function list says ----------
listed = {}
fpath = os.path.join(D, 'FUNCTIONS.csv')
if os.path.exists(fpath):
    with open(fpath, newline='', encoding='utf-8') as f:
        for r in csv.DictReader(f):
            try:
                listed[int(r['address'], 16)] = r
            except (KeyError, ValueError):
                pass

# the game's function bounds (the recompiler's map)
bounds = {}
for cand in (p('tools', 'sho_functions.csv'), p('build', 'pc', 'sho_functions.csv')):
    if os.path.exists(cand):
        with open(cand, newline='', encoding='utf-8') as f:
            for r in csv.DictReader(f):
                try:
                    s, e = int(r['Start'], 16), int(r['End'], 16)
                    bounds[s] = max(e, s + 4)
                except (KeyError, ValueError):
                    pass
        break

# ---------- the hand-written files ----------
src = os.path.join(D, 'src')
macro = re.compile(r'PS2X_DECOMP\w*\(\s*(0x[0-9A-Fa-f]+)u?\s*,\s*(\w+)\s*,\s*([^)]*)\)')
portrx = re.compile(r'\bports?\s+(\d{4})\b')
def refs_of(text):
    # every game address the code names (calls, jal, function pointers), comments and the PS2X_DECOMP line left out
    out = set()
    for line in text.split('\n'):
        st = line.strip()
        if st.startswith(('//', '*', '/*')) or 'PS2X_DECOMP' in st:
            continue
        for m in re.finditer(r'\b0x([0-9A-Fa-f]{5,8})u?\b', line.split('//')[0]):
            x = int(m.group(1), 16)
            if 0x100000 <= x < 0x340000:
                out.add(x)
    return out


def lines_where(text, rx):
    # 1-based line numbers whose text matches rx
    r = re.compile(rx)
    return [n for n, line in enumerate(text.split('\n'), 1) if r.search(line)]


def lines_txt(ns, limit=6):
    if not ns:
        return ''
    return ('line ' if len(ns) == 1 else 'lines ') + ', '.join(str(n) for n in ns[:limit]) + (f' +{len(ns) - limit}' if len(ns) > limit else '')


def sets_of(text):
    # registers the file writes by number (setReg / setReg64 / ctx->r[n] =)
    out = set(int(n) for n in re.findall(r'setReg(?:64)?\(\s*\w+\s*,\s*(\d+)\s*,', text))
    out |= set(int(n) for n in re.findall(r'->r\[(\d+)\]\s*=[^=]', text))
    return out


files = {}      # addr -> info
extra = []      # notes about files that don't fit
before = {}     # file -> set(patch) from .beforeNNNN copies
for name in sorted(os.listdir(src)) if os.path.isdir(src) else []:
    m = re.match(r'^(.+\.cpp)\.before(\d{4})', name)
    if m:
        before.setdefault(m.group(1), set()).add(m.group(2))
        continue
    if not name.endswith('.cpp'):
        continue
    raw = open(os.path.join(src, name), 'rb').read()
    text = raw.decode('utf-8', 'replace')
    mm = macro.search(text)
    fm = re.match(r'^([0-9a-fA-F]{8})_', name)
    if not mm and not fm:
        extra.append(f'{name}: no PS2X_DECOMP line and no address in the name')
        continue
    addr = int(mm.group(1), 16) if mm else int(fm.group(1), 16)
    if mm and fm and int(fm.group(1), 16) != addr:
        extra.append(f'{name}: file name says 0x{fm.group(1)}, PS2X_DECOMP says {mm.group(1)}')
    if not mm:   # 1700 cleanup placeholders and the like
        kind = 'placeholder'
    else:
        fl = mm.group(3)
        kind = 'Leaf' if 'Leaf' in fl else 'Calls' if 'Calls' in fl else fl.strip()[:20]
    info = {
        'file': name, 'name': mm.group(2) if mm else '', 'kind': kind,
        'hash': hashlib.sha1(raw.replace(b'\r\n', b'\n')).hexdigest()[:12],
        'quirk': text.count('PS2RECOMP-QUIRK'), 'untested': 'UNTESTED' in text[:3000],
        'ports': sorted(set(portrx.findall(text))),
        'port_lines': {n: lines_where(text, r'\bports?\s+' + n + r'\b') for n in set(portrx.findall(text))},
        'quirk_lines': lines_where(text, 'PS2RECOMP-QUIRK'),
        'frame_lines': lines_where(text, r'\bFrame\s+\w+\s*[({]\s*ctx\s*,'),
        'kit_lines': lines_where(text, r'\b0x4[01][0-9A-Fa-f]{4}u?\b'),
        'mtime': os.path.getmtime(os.path.join(src, name)),
        'refs': refs_of(text),
        'frames': sorted(set(int(v, 0) for v in re.findall(r'\bFrame\s+\w+\s*[({]\s*ctx\s*,\s*(0x[0-9A-Fa-f]+|\d+)', text))),
        'sets': sets_of(text),
        'calls_any': bool(re.search(r'\b\w*(?:call|jal)\w*\(\s*rdram', text)),
        'kitaddr': sorted(x for x in refs_of(text) if 0x400000 <= x < 0x420000),
        'pollstop': 'pollStop' in text, 'keeps_s': bool(re.search(r'r\[1[6-9]|r\[2[0-3]|setReg64\(ctx,\s*(1[6-9]|2[0-3])\b', text)),
    }
    if addr in files:
        old = files[addr]
        if old['kind'] == 'placeholder' and kind != 'placeholder':
            files[addr] = info      # a 1700-cleanup placeholder gives way to the real file
        elif kind != 'placeholder':
            # two real files for one address: the game only uses one (the log says "a second hand-written one")
            want = listed.get(addr, {}).get('file')
            if want == name:
                files[addr] = info
            extra.append(f'{name}: a second file for {hx(addr)} (also {old["file"]}; FUNCTIONS.csv names {want or "neither"})')
        continue
    files[addr] = info

# ---------- tested in the cloud kit ----------
batch_of, kit_of = {}, {}
for line in read(os.path.join(D, 'BATCHES.txt')).splitlines():
    parts = line.split()
    if len(parts) >= 3 and not line.startswith('#'):
        batch_of[parts[2]], kit_of[parts[2]] = parts[0], parts[1]
set_aside = set(int(x, 16) for x in re.findall(r'^\|\s*(0x[0-9A-Fa-f]+)', read(os.path.join(D, 'SET_ASIDE.md')), re.M))

# ---------- which patch changed which hand-written file ----------
changes = {}   # file -> {patch: how}
def add_change(fname, patch, how):
    changes.setdefault(fname, {}).setdefault(patch, how)

chg_path = os.path.join(D, 'HANDWRITTEN_CHANGES.csv')
if os.path.exists(chg_path):
    with open(chg_path, newline='', encoding='utf-8') as f:
        for r in csv.DictReader(f):
            add_change(r['file'], r['patch'], r.get('how', 'list'))
patch_names = {}
hunks = {}      # (file, patch) -> line ranges the patch's hunks cover in the file (as the patch left it)
patch_files = sorted(set(glob.glob(p('ports', '**', '*.patch'), recursive=True) +
                         glob.glob(p('decomp', '**', '*.patch'), recursive=True)))
diffrx = re.compile(r'(?m)^(?:diff --git a/\S+ b/|\+\+\+ b/)(\S*decomp/(?:src|iop)/\S+)')
for pf in patch_files:
    base = os.path.basename(pf)
    m = re.match(r'^(\d{4})', base)
    if not m:
        continue
    num = m.group(1)
    patch_names.setdefault(num, base[:-6])
    cur = None
    for line in read(pf).splitlines():
        mt = diffrx.match(line)
        if mt:
            cur = os.path.basename(mt.group(1))
            add_change(cur, num, 'patch' + ('' if '/wip/' not in pf.replace('\\', '/') else ' (wip)'))
            continue
        if line.startswith('diff ') or line.startswith('+++ '):
            cur = None
        mh = re.match(r'^@@ -\d+(?:,\d+)? \+(\d+)(?:,(\d+))? @@', line)
        if mh and cur:
            a0, cnt = int(mh.group(1)), int(mh.group(2) or 1)
            hunks.setdefault((cur, num), []).append(f'{a0}-{a0 + max(cnt, 1) - 1}' if cnt > 1 else str(a0))
for fname, nums in before.items():
    for n in nums:
        add_change(fname, n, '.before copy')
for addr, info in files.items():
    for n in info['ports']:
        add_change(info['file'], n, 'noted in file')
        hunks.setdefault((info['file'], n), []).extend(f'{x}*' for x in info['port_lines'].get(n, [])[:6])
for readme in glob.glob(p('ports', '**', 'README*.md'), recursive=True):
    for m in re.finditer(r'(?m)^\|?\s*(\d{4})\s*\|\s*([\w-]+)', read(readme)):
        patch_names.setdefault(m.group(1), m.group(1) + '-' + m.group(2))

# ---------- the game ELF: is an inside address a jal call site? ----------
elf_words = None
elf = a.elf or read(p('tools', 'elf_path.txt')).strip().strip('"')
if elf and not os.path.isabs(elf):
    elf = p(elf)
if elf and os.path.isfile(elf):
    d = open(elf, 'rb').read()
    phoff = struct.unpack_from('<I', d, 0x1C)[0]
    nph = struct.unpack_from('<H', d, 0x2C)[0]
    segs = [struct.unpack_from('<8I', d, phoff + i * 32) for i in range(nph)]
    def elf_words(va):
        for s in segs:
            if s[0] == 1 and s[2] <= va < s[2] + s[4]:
                return struct.unpack_from('<I', d, s[1] + va - s[2])[0]
        return None

def site_kind(x):
    if not elf_words:
        return ''
    for off, k in ((0, 'jal'), (-8, 'return address of a jal')):
        w = elf_words(x + off)
        if w is not None and (w >> 26 == 3 or (w & 0xFC1FFFFF) == 0x0000F809):   # jal / jalr ra
            return k
    return ''

# ---------- the PC code: addresses inside hand-written functions ----------
starts = sorted(set(files) | set(bounds))
def end_of(fn):
    if fn in bounds:
        return bounds[fn]
    i = bisect.bisect_right(starts, fn)
    return starts[i] if i < len(starts) else fn + 4
hw = sorted(files)
hw_end = [end_of(x) for x in hw]
def owner(x):
    i = bisect.bisect_right(hw, x) - 1
    return hw[i] if i >= 0 and x < hw_end[i] else None

runtime_dirs = a.runtime or [p('.tools', 'runtime', 'core'), p('decomp', 'runtime')]
skipdirs = {'runner', 'generated', 'out', 'build', '.git', 'out-clang', 'third_party', '_deps'}
hexrx = re.compile(r'\b0x([0-9A-Fa-f]{5,8})u?\b')
strong = re.compile(r'sourcepc|targetpc|returnpc|retpc|->pc|\.pc\b|kafter|callsite|call_site|\bsite|\bra\b|r\[31\]', re.I)
inside, names_it = {}, {}
scanned = 0
for root in runtime_dirs:
    if not os.path.isdir(root):
        continue
    for dp, dn, fns in os.walk(root):
        dn[:] = [x for x in dn if x not in skipdirs]
        for fn in fns:
            if not fn.endswith(('.cpp', '.h', '.inc', '.c', '.hpp')):
                continue
            path = os.path.join(dp, fn)
            rel = os.path.relpath(path, R).replace('\\', '/')
            scanned += 1
            for n, line in enumerate(read(path).split('\n'), 1):
                if len(line) > 600:
                    continue
                st = line.strip()
                if st.startswith(('//', '*', '/*', '#include')):
                    continue
                code = line.split('//')[0]
                for m in hexrx.finditer(code):
                    x = int(m.group(1), 16)
                    if not (0x100000 <= x < 0x340000):
                        continue
                    f = owner(x)
                    if f is None:
                        continue
                    where = f'{rel}:{n}'
                    if x == f:
                        names_it.setdefault(f, []).append(where)
                    elif strong.search(code):
                        inside.setdefault(f, []).append((x, where, site_kind(x)))

# ---------- in use (decomp.ini) and what the game log said ----------
ini = {}
for line in read(p('build', 'pc', 'decomp.ini')).splitlines():
    line = line.split('#')[0]
    if '=' in line:
        k, v = line.split('=', 1)
        ini[k.strip().lower()] = [w.lower().removeprefix('0x') for w in re.split(r'[\s,;]+', v.strip()) if w]
def ini_has(key, addr, name):
    ws = ini.get(key, [])
    return f'{addr:x}' in [w.lstrip('0') for w in ws] or name.lower() in ws
use = ini.get('use')
logfile = a.log
if not logfile:
    logs = sorted(glob.glob(p('build', 'pc', 'logs', '*.log')), key=os.path.getmtime, reverse=True)
    for lf in logs[:12]:
        if '[decomp]' in read(lf)[:400000]:
            logfile = lf
            break
checker, log_use = {}, {}
log_time = 0
if logfile and os.path.exists(logfile):
    log_time = os.path.getmtime(logfile)
    for line in read(logfile).splitlines():
        if '[decomp]' not in line:
            continue
        m = re.search(r'\[decomp\]\s+0x([0-9a-f]{8})\s+\S+\s+(on|off)(, checked)?', line)
        if m:
            log_use[int(m.group(1), 16)] = m.group(2) + (' (checked)' if m.group(3) else '')
            continue
        m = re.search(r'\(0x([0-9a-f]+)[,)]', line)
        if not m:
            continue
        x = int(m.group(1), 16)
        if 'MISMATCH' in line:
            checker[x] = 'MISMATCH (' + re.sub(r'^.*?on check', 'check', line.split(': back')[0])[:120] + ')'
        elif 'checks matched' in line:
            checker.setdefault(x, re.search(r'(\d+) checks matched', line).group(0))
        elif "can't be" in line:
            checker.setdefault(x, "can't be checked in game (" + ('waits' if 'waited' in line else 'calls others') + ')')
        elif 'marked Leaf but' in line:
            checker.setdefault(x, 'marked Leaf but calls something: not checked')
        elif 'not used' in line:
            log_use[x] = 'not used (' + line.split(':')[-1].strip().split(';')[0] + ')'
        elif 'left recompiled' in line:
            log_use[x] = 'kept recompiled (5509 wait loop)'
        elif "didn't come back" in line:
            checker.setdefault(x, "a call to it didn't come back")

found_by, partners = {}, {}
for res in glob.glob(p('build', 'pc', 'logs', 'decomp_search*', 'RESULT.txt')):
    tag = os.path.basename(os.path.dirname(res))
    with_ = None   # the function a partner search runs with: named as "+ xxxxxxxx" in its run lines
    for line in read(res).splitlines():
        mw = re.search(r'\+\s+([0-9a-f]{8})\b', line, re.I)
        if mw and line.lstrip().startswith('run'):
            with_ = int(mw.group(1), 16)
        for m in re.finditer(r'\b([0-9a-f]{8})\s+\1_\w+\.cpp', line, re.I):
            x = int(m.group(1), 16)
            word = line.split()[0] if line.split() else ''
            found_by.setdefault(x, f'{tag}: {word}')
            if word == 'PARTNER' and with_ is not None and with_ != x:
                how = 'break the game together' if 'break it' in line else 'together with others'
                partners.setdefault(x, {})[with_] = f'{tag}: {how}'
                partners.setdefault(with_, {})[x] = f'{tag}: {how}'

# ---------- hand-kept notes ----------
notes = {}
npath = os.path.join(D, 'HANDWRITTEN_NOTES.csv')
if os.path.exists(npath):
    with open(npath, newline='', encoding='utf-8') as f:
        for r in csv.DictReader(f):
            try:
                notes[int(r['address'], 16)] = r
            except (KeyError, ValueError):
                pass

# ---------- last run ----------
spath = os.path.join(D, 'HANDWRITTEN_STATE.csv')
last = {}
if os.path.exists(spath):
    with open(spath, newline='', encoding='utf-8') as f:
        last = {r['file']: r['hash'] for r in csv.DictReader(f)}

# ---------- hand-written functions that call / point to each other ----------
callers = {}
for addr, info in files.items():
    info['calls_hw'] = sorted(x for x in info['refs'] if x in files and x != addr)
    for x in info['calls_hw']:
        callers.setdefault(x, []).append(addr)

def addr_list(xs):
    return ' '.join(hx(x) + ' ' + files[x]['name'] for x in sorted(xs))

# ---------- checks against the game's own code (needs the ELF) ----------
REGN = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
        's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']
LEFTOVER = {1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25}   # caller-saved, not v0


def reads_writes(w):
    # GPRs an EE instruction reads and writes; stop=True for jumps/branches/calls (the scan ends there)
    op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
    if op == 0:
        if fn in (8, 9):
            return {rs}, set(), True
        if fn in (12, 13, 15):
            return set(), set(), fn != 15
        if fn in (0, 2, 3, 0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F):
            return {rt}, {rd}, False
        if fn in (0x10, 0x12):
            return set(), {rd}, False
        if fn in (0x11, 0x13):
            return {rs}, set(), False
        if 0x18 <= fn <= 0x1F:
            return {rs, rt}, ({rd} if rd else set()), False
        if fn in (0x0A, 0x0B):
            return {rs, rt, rd}, {rd}, False
        return {rs, rt}, {rd}, False
    if op in (2, 3):
        return set(), set(), True
    if op == 1:
        return {rs}, set(), True
    if op in (4, 5, 0x14, 0x15):
        return {rs, rt}, set(), True
    if op in (6, 7, 0x16, 0x17):
        return {rs}, set(), True
    if op == 0x0F:
        return set(), {rt}, False
    if 0x08 <= op <= 0x0E or op in (0x18, 0x19):
        return {rs}, {rt}, False
    if 0x20 <= op <= 0x27 or op in (0x1A, 0x1B, 0x1E, 0x37):
        return {rs}, {rt}, False
    if 0x28 <= op <= 0x2F or op in (0x1F, 0x3F):
        return {rs, rt}, set(), False
    if op in (0x31, 0x35, 0x39, 0x3D, 0x36, 0x3E):
        return {rs}, set(), False
    if op == 0x10:              # COP0: mfc0 writes rt, mtc0 reads it (ei / di / eret touch no GPR)
        return (set(), {rt}, False) if rs == 0 else (({rt}, set(), False) if rs == 4 else (set(), set(), rs == 8))
    if op in (0x11, 0x12):
        if rs in (0, 1, 2):     # mfc1 / dmfc1 / cfc1, qmfc2 / cfc2
            return set(), {rt}, False
        if rs in (4, 5, 6):
            return {rt}, set(), False
        return set(), set(), op == 0x11 and rs == 8   # bc1x branch
    if op == 0x1C:
        return {rs, rt}, {rd}, False
    return set(), set(), False


expects = {}    # hand-written fn -> {reg: [call sites whose caller reads it right after the call]}
game_frame = {}
if elf_words:
    for f in files:
        for va in range(f, min(end_of(f), f + 0x200), 4):
            w = elf_words(va)
            if w is None:
                break
            if (w >> 16) in (0x27BD, 0x67BD) and w & 0x8000:    # addiu / daddiu sp, sp, -N
                game_frame[f] = 0x10000 - (w & 0xFFFF)
                break
    va, code_end = 0x100000, (max(bounds.values()) if bounds else 0x329F2C)
    while va < code_end:
        w = elf_words(va)
        if w is None:
            break
        if w >> 26 == 3:
            t = ((va + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if t in files:
                written = set()
                for a2 in range(va + 8, va + 8 + 4 * 16, 4):
                    w2 = elf_words(a2)
                    if w2 is None:
                        break
                    rd_, wr_, stop = reads_writes(w2)
                    for r in rd_ - written:
                        if r in LEFTOVER:
                            expects.setdefault(t, {}).setdefault(r, []).append(va)
                    written |= wr_
                    if stop:
                        break
        va += 4


def game_checks(addr, info):
    out, bad = [], False
    for r, sites in sorted(expects.get(addr, {}).items()):
        if r not in info['sets']:
            out.append(f'game reads {REGN[r]} after calling it ({len(sites)} site(s), first {hx(sites[0])}); the file never sets {REGN[r]}'
                       + (' (maybe left by its own last call)' if info['kind'] == 'Calls' else ''))
            bad = True
    gf = game_frame.get(addr)
    if gf and info['kind'] == 'Calls' and info['calls_any']:   # a frame only matters to the functions it calls
        if not info['frames']:
            out.append(f'game frame 0x{gf:X}, the file has no Frame')
            bad = True
        elif gf not in info['frames']:
            out.append(f'game frame 0x{gf:X}, the file uses ' + '/'.join(f'0x{x:X}' for x in info['frames']) + f" ({lines_txt(info['frame_lines'])})")
            bad = True
    if info['kitaddr']:
        out.append('test-kit address? ' + ' '.join(hx(x) for x in info['kitaddr']) + f" ({lines_txt(info['kit_lines'])})" + ' (game gp is 0x6BB070, the kit used 0x410000)')
        bad = True
    return '; '.join(out), bad


# ---------- which ran (port 6101) and where the time goes (decomp_profile.txt) ----------
ran = {}
ranfile = p('build', 'pc', 'logs', 'decomp_ran.txt')
for line in read(ranfile).splitlines():
    m = re.match(r'0x([0-9a-fA-F]+)\s+(\d+)\s+(\w+)', line)
    if m:
        ran[int(m.group(1), 16)] = (int(m.group(2)), m.group(3))
prof = {}
for line in read(p('build', 'pc', 'logs', 'decomp_profile.txt')).splitlines():
    m = re.match(r'\s*\d+\s+([\d.]+)%\s+[\d.]+%\s+0x([0-9a-fA-F]+)\s+\d+\s+(\d+)\s+(\S+)', line)
    if m:
        prof[int(m.group(2), 16)] = (float(m.group(1)), int(m.group(3)), m.group(4))

# ---------- one row per function ----------
rows = []
for addr in sorted(set(files) | {x for x, r in listed.items() if r.get('file')}):
    info = files.get(addr)
    lr = listed.get(addr, {})
    fname = info['file'] if info else lr.get('file', '')
    name = (info and info['name']) or lr.get('name', '')
    diffs = []
    if not info:
        diffs.append('in FUNCTIONS.csv but no file in decomp\\src')
    elif not lr:
        diffs.append('not in FUNCTIONS.csv')
    else:
        if lr.get('file') and lr['file'] != fname:
            diffs.append(f"FUNCTIONS.csv file {lr['file']}")
        if lr.get('name') and info['name'] and lr['name'] != info['name']:
            diffs.append(f"FUNCTIONS.csv name {lr['name']}")
        if lr.get('kind') and info['kind'] in ('Leaf', 'Calls') and lr['kind'] != info['kind']:
            diffs.append(f"FUNCTIONS.csv says {lr['kind']}")
    pats = changes.get(fname, {})
    def one_patch(n, h):
        t = n + (f' ({h})' if h not in ('patch', 'list') else '')
        hs = hunks.get((fname, n))
        return t + (f' [lines {", ".join(dict.fromkeys(hs))}]' if hs else '')
    pat_txt = '; '.join(one_patch(n, h) for n, h in sorted(pats.items()))
    ins = inside.get(addr, [])
    ins_txt = '; '.join(f'{hx(x)}{" " + k if k else ""} @ {w}' for x, w, k in ins[:4]) + (f'; +{len(ins) - 4} more' if len(ins) > 4 else '')
    nm = names_it.get(addr, [])
    nm_txt = f'{len(nm)}: ' + ', '.join(nm[:3]) if nm else ''
    # tested in the cloud kit
    if not info:
        tested = ''
    elif info['untested'] or addr in set_aside:
        tested = 'set aside / untested in kit'
    elif kit_of.get(fname):
        tested = f'kit {kit_of[fname]}'
    elif lr.get('kit'):
        tested = f"kit {lr['kit']}"
    else:
        tested = 'no kit recorded'
    # in use
    if addr in log_use:
        in_use = log_use[addr]
    elif use is None:
        in_use = '? (no decomp.ini)'
    elif use == ['none']:
        in_use = 'off (use = none)'
    else:
        on = (not use or use == ['all'] or ini_has('use', addr, name)) and not ini_has('off', addr, name)
        in_use = 'on' if on else 'off (decomp.ini)'
    chk = checker.get(addr, '')
    if chk and info and log_time and info['mtime'] > log_time:
        chk += ' [file changed after this log]'
    changed = '' if not info else ('new' if last and fname not in last else 'CHANGED' if last.get(fname, info['hash']) != info['hash'] else '')
    marks = []
    if info:
        if info['quirk']:
            marks.append(f"PS2RECOMP-QUIRK ({lines_txt(info['quirk_lines'])})")
        if info['pollstop']:
            marks.append('pollStop')
        if info['keeps_s']:
            marks.append('sets s-registers')
    gchk, gchk_bad = game_checks(addr, info) if info else ('', False)
    note = notes.get(addr, {})
    nstat = (note.get('status') or '').strip().lower()
    # status: the one word to sort by
    why = []
    if 'MISMATCH' in chk and '[file changed' not in chk:
        status = 'BAD'; why.append('checker MISMATCH')
    elif nstat == 'bad':
        status = 'BAD'; why.append('note')
    elif addr in found_by and nstat not in ('fixed', 'ok'):
        status = 'BAD?'; why.append('named by ' + found_by[addr])
        if addr in partners:
            why.append('partner of ' + ' '.join(hx(x) for x in sorted(partners[addr])))
    elif nstat == 'watch':
        status = 'WATCH'; why.append('note')
    elif ins and nstat not in ('fixed', 'ok') and any(k != 'jal' for _, _, k in ins):
        status = 'RISK'; why.append('PC code reads a spot inside it')
    elif ins and nstat not in ('fixed', 'ok'):
        status = 'CHECK'; why.append('PC hooks a call inside it (5514 passes the call; check the registers it reads)')
    elif info and gchk_bad and nstat not in ('fixed', 'ok'):
        status = 'LOOK'; why.append('differs from the game code: ' + gchk.split(';')[0])
    elif diffs and not info:
        status = 'MISSING'; why.append(diffs[0])
    elif nstat == 'fixed':
        status = 'FIXED'; why.append(note.get('patch', '') or 'note')
    elif 'matched' in chk:
        status = 'OK-IN-GAME'
    elif info and info['quirk']:
        status = 'KNOWN-DIFF'; why.append('PS2Recomp quirk kept on purpose')
    elif tested.startswith('kit'):
        status = 'KIT-OK'
        if pats:
            why.append('changed after its kit test by ' + ' '.join(sorted(pats)))
    else:
        status = 'UNCHECKED'
    if changed == 'CHANGED' and status in ('OK-IN-GAME', 'KIT-OK', 'KNOWN-DIFF', 'FIXED'):
        why.append('file changed since the last list: retest')
    rows.append({
        'address': hx(addr), 'name': name, 'file': ('decomp\\src\\' + fname) if fname else '', 'kind': info['kind'] if info else '', 'status': status,
        'why': '; '.join(why), 'in_use': in_use, 'tested': tested, 'patches': pat_txt, 'pc_inside': ins_txt,
        'pc_names_it': nm_txt, 'checker': chk,
        'ran': (f'{ran[addr][0]:,} calls ({ran[addr][1]})' if addr in ran else '') if ran else '',
        'time': f'{prof[addr][0]:.2f}% of game time ({prof[addr][2]})' if addr in prof else '',
        'game_checks': gchk,
        'search_partners': '; '.join(f'{hx(x)} {files[x]["name"] if x in files else ""} ({h})' for x, h in sorted(partners.get(addr, {}).items())),
        'calls_hw': addr_list(info['calls_hw']) if info else '', 'called_by_hw': addr_list(callers.get(addr, [])),
        'changed': changed, 'markers': ', '.join(marks),
        'list_diff': '; '.join(diffs), 'note': (note.get('patch', '') + ' ' + note.get('note', '')).strip(),
        'area': lr.get('area', ''), 'batch': lr.get('batch') or batch_of.get(fname, ''),
        'size': str(end_of(addr) - addr) if addr in bounds else '',
    })

# ---------- IOP ----------
iop_rows = []
iop_batch = {}
for line in read(os.path.join(D, 'iop', 'IOP_BATCHES.txt')).splitlines():
    parts = line.split()
    if len(parts) >= 3 and not line.startswith('#'):
        iop_batch[(parts[1], parts[2])] = parts[0]
for path in sorted(glob.glob(os.path.join(D, 'iop', '*', '*.cpp'))):
    mod, fn = os.path.basename(os.path.dirname(path)), os.path.basename(path)
    m = re.match(r'^([0-9A-Fa-f]{5,8})_(\w+)\.cpp$', fn)
    if not m:
        continue
    pats = changes.get(fn, {})
    iop_rows.append({'module': mod, 'offset': '0x' + m.group(1).upper(), 'name': m.group(2), 'file': f'{mod}/{fn}',
                     'batch': iop_batch.get((mod, fn), ''), 'patches': ' '.join(sorted(pats))})

# ---------- write ----------
with open(OUT_CSV, 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, COLS)
    w.writeheader()
    w.writerows(rows)
with open(os.path.join(D, 'HANDWRITTEN_IOP.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, ['module', 'offset', 'name', 'file', 'batch', 'patches'])
    w.writeheader()
    w.writerows(iop_rows)
with open(spath, 'w', newline='', encoding='utf-8') as f:
    w = csv.writer(f)
    w.writerow(['file', 'hash'])
    for addr in sorted(files):
        w.writerow([files[addr]['file'], files[addr]['hash']])
# patches found this run are kept in HANDWRITTEN_CHANGES.csv, so they stay listed after the patch files go
with open(chg_path, 'w', newline='', encoding='utf-8') as f:
    w = csv.writer(f)
    w.writerow(['patch', 'file', 'how'])
    for fname in sorted(changes):
        for n, how in sorted(changes[fname].items()):
            w.writerow([n, fname, how])

ORDER = ['BAD', 'BAD?', 'RISK', 'WATCH', 'CHECK', 'LOOK', 'MISSING', 'UNCHECKED', 'FIXED', 'KNOWN-DIFF', 'KIT-OK', 'OK-IN-GAME']
MEAN = {
    'BAD': 'the in-game checker or a note says it is wrong',
    'BAD?': 'a find_stuck search named it and no note clears it',
    'RISK': 'PC code reads a spot inside it that hand-written code never passes (the 5530 kind of bug)',
    'WATCH': 'a note says to keep an eye on it',
    'CHECK': 'PC code hooks a jal inside it; 5514 passes the call, but any register the hook reads must be set as the game does',
    'LOOK': "differs from the game's code: a register the game's callers read after the call is never set, a different stack frame, or a test-kit address (needs the ELF)",
    'MISSING': 'FUNCTIONS.csv lists a file that is not in decomp\\src',
    'UNCHECKED': 'never tested (set aside in the kit, or no kit) and not seen by the in-game checker',
    'FIXED': 'a note says a patch fixed it',
    'KNOWN-DIFF': 'copies a PS2Recomp quirk on purpose (RECOMP_QUIRKS.md)',
    'KIT-OK': 'matched the recompiled one in the cloud kit',
    'OK-IN-GAME': "the in-game checker's first calls matched",
}
count = {s: sum(1 for r in rows if r['status'] == s) for s in ORDER}
flag = [r for r in rows if r['status'] in ORDER[:7]]
flag.sort(key=lambda r: (ORDER.index(r['status']), r['address']))
nchanged = sum(1 for r in rows if r['changed'] == 'CHANGED')
npatched = sum(1 for r in rows if r['patches'])
md = ['# Hand-written game functions (made by function_list.bat, port 6100)', '',
      f'Made {time.strftime("%Y-%m-%d %H:%M")} from {len(files):,} files in decomp\\src, {len(listed):,} rows of '
      f'FUNCTIONS.csv, {len(patch_files)} patch files, {scanned:,} PC source files'
      + (f', log {os.path.relpath(logfile, R)}' if logfile else ', no game log') + ('' if elf_words else ', no ELF (call sites not told apart)') + '.',
      'Edit decomp\\HANDWRITTEN_NOTES.csv (address,status,patch,note; status bad / watch / fixed / ok) to record what we '
      'learn; this file is remade every run. Full data: HANDWRITTEN.csv.', '', '| status | count | meaning |', '|---|---|---|']
md += [f'| {s} | {count[s]:,} | {MEAN[s]} |' for s in ORDER]
md += ['', f'{npatched:,} functions were changed by a later patch; {nchanged:,} files changed since the last list.', '']
if extra:
    md += ['## Files that do not fit', ''] + [f'- {e}' for e in extra] + ['']
md += ['## Look at these first', '', '| address | name | status | why | PC code inside | patches | in use |', '|---|---|---|---|---|---|---|']
md += [f"| {r['address']} | {r['name']} | {r['status']} | {r['why']} | {r['pc_inside']} | {r['patches']} | {r['in_use']} |" for r in flag]
if ran:
    never = [r for r in rows if r['ran'].startswith('0 calls') or (not r['ran'] and r['kind'] not in ('', 'placeholder'))]
    md += ['', f'## Ran this session (port 6101, {os.path.basename(ranfile)})', '',
           f"{sum(1 for v in ran.values() if v[0]):,} of {len(ran):,} installed hand-written functions were called; "
           f"{len(never):,} never ran, so the game hasn't tested them yet (ran column of HANDWRITTEN.csv)."]
if prof:
    top = sorted(((v[0], a_) for a_, v in prof.items() if a_ in files), reverse=True)[:30]
    md += ['', '## Most game time in hand-written functions (decomp_profile.txt): where speed-ups pay', '', '| address | name | share | samples | state |', '|---|---|---|---|---|']
    md += [f"| {hx(a_)} | {files[a_]['name']} | {sh:.2f}% | {prof[a_][1]} | {prof[a_][2]} |" for sh, a_ in top]
pairs = sorted({tuple(sorted((x, y))) for x, d in partners.items() for y in d})
if pairs:
    md += ['', '## Partners found by the find_stuck searches (fine alone, wrong together)', '', '| function | partner | result |', '|---|---|---|']
    md += [f"| {hx(x)} {files.get(x, {}).get('name', '')} | {hx(y)} {files.get(y, {}).get('name', '')} | {partners[x][y]} |" for x, y in pairs]
md += ['', 'Call partners: the calls_hw / called_by_hw columns of HANDWRITTEN.csv list, for each function, the hand-written '
       'functions it calls or points to, and the hand-written ones that call it (read from the code in decomp\\src). When '
       'one is wrong, its called_by_hw are the next suspects; function_list.bat ADDRESS shows them.']
md += ['', '## Every function', '', '| address | name | kind | status | tested | patches | calls (hw) | called by (hw) | file |', '|---|---|---|---|---|---|---|---|---|']
md += [f"| {r['address']} | {r['name']} | {r['kind']} | {r['status']} | {r['tested']} | {r['patches']} | "
       f"{len(files[int(r['address'], 16)]['calls_hw']) if int(r['address'], 16) in files else 0} | "
       f"{len(callers.get(int(r['address'], 16), []))} | {r['file']} |" for r in rows]
md += ['', f'## IOP ({len(iop_rows):,} hand-written IOP functions, decomp\\iop; full list HANDWRITTEN_IOP.csv)', '']
mods = {}
for r in iop_rows:
    mods[r['module']] = mods.get(r['module'], 0) + 1
md += [f'- {m}: {n}' for m, n in sorted(mods.items())]
with open(os.path.join(D, 'HANDWRITTEN.md'), 'w', encoding='utf-8') as f:
    f.write('\n'.join(md) + '\n')

print(f'{len(rows):,} hand-written functions (+{len(iop_rows):,} IOP), list made in {time.time() - t0:.1f} s: decomp\\HANDWRITTEN.md / .csv')
print('  ' + ', '.join(f'{s} {count[s]:,}' for s in ORDER if count[s]))
print(f'  {npatched:,} changed by later patches, {nchanged:,} files changed since the last list'
      + (f', log {os.path.basename(logfile)}' if logfile else ', no game log found')
      + (f', {sum(1 for v in ran.values() if v[0]):,} of {len(ran):,} ran (decomp_ran.txt)' if ran else '')
      + ('' if elf_words else ', no ELF (tools\\elf_path.txt)'))
for e in extra[:10]:
    print('  file:', e)
if a.find:
    m = match(rows, a.find)
    show(m[:60])
    print(f'\n{len(m)} found')
else:
    lim = None if a.problems else 40
    print(f'\nLook at these first ({len(flag)}):' if flag else '\nNothing flagged.')
    for r in flag[:lim]:
        print(f"  {r['status']:8} {r['address']} {r['name'][:34]:34} {r['why'][:90]}")
    if lim and len(flag) > lim:
        print(f'  ... {len(flag) - lim} more (function_list.bat --problems, or decomp\\HANDWRITTEN.md)')
