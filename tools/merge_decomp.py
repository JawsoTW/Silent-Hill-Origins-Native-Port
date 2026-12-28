#!/usr/bin/env python3
"""merge_decomp.py: fewer, bigger files for the GitHub copy's decomp, still readable.

Usage: python3 merge_decomp.py <github-copy-folder> [--per-file N] [--keep LIST]

- decomp/src: the one-function-per-file .cpp files are joined, in address order, into files of about N
  functions each (default 75), named fns_<first>-<last>.cpp. Each function keeps its code exactly as written,
  under a "// ===== 0xADDR Name =====" line, inside its own namespace (fn_<addr>) so file-local names
  (static helpers, constants) of different functions can't clash. Its #include lines go just above it.
  Each merged file starts with a contents list.
- decomp/iop/<module>: the same, per module (iop_<module>_<n>.cpp), about N functions each.
- decomp/notes/*.md and decomp/iop/notes/*.md: joined into a few NOTES_*.md files, one section per old file.
- Files listed in --keep (one file name per line) stay as they are.
- decomp/MERGED_FILES.md lists where every old file went.
The main tree keeps one file per function; this is only for the GitHub copy and is re-run at each release.
Old files are moved into <folder>/../merge_decomp_old/ (nothing is deleted).
"""
import os, re, sys, shutil, argparse

ap = argparse.ArgumentParser()
ap.add_argument('root')
ap.add_argument('--per-file', type=int, default=75)
ap.add_argument('--keep', default=None)
ap.add_argument('--old', default=None, help='where old files are moved (default: <root>/../merge_decomp_old)')
a = ap.parse_args()
root = os.path.abspath(a.root)
old_root = os.path.abspath(a.old or os.path.join(root, '..', 'merge_decomp_old'))
keep = set()
if a.keep:
    keep = {l.strip() for l in open(a.keep) if l.strip() and not l.startswith('#')}

mapping = []  # (old path, new path)


def read(p):
    with open(p, 'rb') as f:
        b = f.read()
    t = b.decode('utf-8')
    nl = '\r\n' if '\r\n' in t else '\n'
    return t.replace('\r\n', '\n'), nl


def declares_outside(rest):
    """True when the file declares something at file scope that other files define or use by name
    (an extern variable or a function prototype). Wrapping those in a namespace would change their names."""
    depth = 0
    stmt = ''
    for raw in rest:
        line = raw.split('//')[0]
        s = line.strip()
        if depth == 0 and s.startswith('#'):
            continue
        for ch in line:
            if ch == '{':
                if depth == 0:
                    stmt = ''
                depth += 1
            elif ch == '}':
                depth -= 1
                if depth == 0:
                    stmt = ''
            elif depth == 0:
                stmt += ch
                if ch == ';':
                    st = ' '.join(stmt.split())
                    stmt = ''
                    if not st or st.startswith(('static ', 'using ', 'namespace ', 'constexpr ', 'typedef ', 'struct ', 'enum ', 'class ', 'template', 'inline ', 'PS2X_DECOMP', 'IOP_DECOMP')):
                        continue
                    if st.startswith('extern ') or re.match(r'^[\w\s\*&:<>,]+\([^;]*\)\s*(noexcept\s*)?;$', st):
                        return True
        if depth == 0:
            stmt += ' '
    return False


def split_file(text):
    """Leading comment lines, hoistable #include lines, the rest. None if includes can't be hoisted safely."""
    lines = text.split('\n')
    head, incs, i = [], [], 0
    in_block = False
    while i < len(lines):
        s = lines[i].strip()
        if in_block:
            head.append(lines[i])
            if '*/' in s:
                in_block = False
            i += 1
            continue
        if s.startswith('//') or s == '':
            head.append(lines[i]); i += 1; continue
        if s.startswith('/*'):
            head.append(lines[i]); in_block = '*/' not in s; i += 1; continue
        if s.startswith('#include'):
            incs.append(lines[i]); i += 1; continue
        break
    rest = lines[i:]
    # any other include, or any #if around code, later in the file -> leave this file unwrapped
    for l in rest:
        s = l.strip()
        if s.startswith('#include'):
            return None
        # a file that adds to a named namespace (e.g. ps2x_decomp) must stay at file scope
        if re.match(r'namespace\s+[A-Za-z_]\w*(::\w+)*\s*(\{|$)', s):
            return None
    if declares_outside(rest):
        return None
    while head and head[-1].strip() == '':
        head.pop()
    while rest and rest[-1].strip() == '':
        rest.pop()
    return head, incs, rest


def merge_group(files, out_path, title, label_of, nsname_of):
    texts, nl0 = [], '\n'
    contents = []
    for p in files:
        t, nl = read(p)
        nl0 = nl
        texts.append((p, t))
        contents.append(label_of(p))
    o = []
    o.append('// ' + title)
    o.append('// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own')
    o.append('// namespace so names local to one function cannot clash with another. The main source tree keeps one')
    o.append('// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.')
    o.append('//')
    o.append('// Contents:')
    for c in contents:
        o.append('//   ' + c)
    for p, t in texts:
        parts = split_file(t)
        o.append('')
        o.append('// ===== %s (was %s) =====' % (label_of(p), os.path.basename(p)))
        if parts is None:
            o.append(t.rstrip('\n'))
            continue
        head, incs, rest = parts
        o.extend(head)
        o.extend(incs)
        ns = nsname_of(p)
        o.append('namespace %s {' % ns)
        o.extend(rest)
        o.append('} // namespace %s' % ns)
    data = (nl0.join(o) + nl0).encode('utf-8')
    with open(out_path, 'wb') as f:
        f.write(data)
    for p, _ in texts:
        mapping.append((os.path.relpath(p, root), os.path.relpath(out_path, root)))


def move_old(p):
    dst = os.path.join(old_root, os.path.relpath(p, root))
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    shutil.move(p, dst)


def chunks(lst, n):
    k = max(1, (len(lst) + n - 1) // n)
    size = (len(lst) + k - 1) // k
    return [lst[i:i + size] for i in range(0, len(lst), size)]


# ---- decomp/src
src = os.path.join(root, 'decomp', 'src')
fn_re = re.compile(r'^([0-9a-fA-F]{8})_(.+)\.cpp$')
fns = sorted(f for f in os.listdir(src) if fn_re.match(f) and f not in keep)
groups = chunks(fns, a.per_file)
for g in groups:
    first, last = fn_re.match(g[0]).group(1).lower(), fn_re.match(g[-1]).group(1).lower()
    outp = os.path.join(src, 'fns_%s-%s.cpp' % (first, last))
    paths = [os.path.join(src, f) for f in g]
    merge_group(paths, outp + '.new',
                'Hand-written game functions 0x%X to 0x%X (%d functions), in address order.' % (int(first, 16), int(last, 16), len(g)),
                lambda p: '0x%X %s' % (int(fn_re.match(os.path.basename(p)).group(1), 16), fn_re.match(os.path.basename(p)).group(2)),
                lambda p: 'fn_' + fn_re.match(os.path.basename(p)).group(1).lower())
    for p in paths:
        move_old(p)
    os.rename(outp + '.new', outp)
# fix the mapping paths (merge_group recorded the .new name)
mapping = [(o, n[:-4] if n.endswith('.new') else n) for o, n in mapping]

# ---- decomp/iop/<module>
iop = os.path.join(root, 'decomp', 'iop')
for mod in sorted(os.listdir(iop)):
    d = os.path.join(iop, mod)
    if not os.path.isdir(d) or mod in ('include', 'notes'):
        continue
    cpps = sorted(f for f in os.listdir(d) if f.endswith('.cpp') and f not in keep)
    if len(cpps) < 2:
        continue
    gs = chunks(cpps, a.per_file)
    for n, g in enumerate(gs, 1):
        outp = os.path.join(d, 'iop_%s_%d.cpp' % (mod, n))
        paths = [os.path.join(d, f) for f in g]
        base = lambda p: os.path.splitext(os.path.basename(p))[0]
        merge_group(paths, outp + '.new',
                    'IOP module %s, part %d of %d (%d functions), in offset order.' % (mod, n, len(gs), len(g)),
                    lambda p: base(p),
                    lambda p, mod=mod: 'fn_%s_%s' % (mod, re.sub(r'[^0-9A-Za-z_]', '_', base(p))))
        for p in paths:
            move_old(p)
        os.rename(outp + '.new', outp)
mapping = [(o, n[:-4] if n.endswith('.new') else n) for o, n in mapping]


# ---- notes
def merge_notes(d, prefix, per):
    if not os.path.isdir(d):
        return
    mds = sorted(f for f in os.listdir(d) if f.endswith('.md') and not f.startswith('NOTES_') and f not in keep)
    if len(mds) < 2:
        return
    for g in chunks(mds, per):
        a0, a1 = os.path.splitext(g[0])[0], os.path.splitext(g[-1])[0]
        outp = os.path.join(d, '%s%s-%s.md' % (prefix, a0, a1) if len(g) > 1 else '%s%s.md' % (prefix, a0))
        o = ['# Notes %s to %s' % (a0, a1), '', 'One section per batch of work, as written at the time. Put together for the GitHub copy by tools/merge_decomp.py.', '']
        nl0 = '\n'
        for f in g:
            t, nl = read(os.path.join(d, f))
            nl0 = nl
            o.append('---')
            o.append('')
            o.append('<!-- was %s -->' % f)
            o.append(t.rstrip('\n'))
            o.append('')
        with open(outp, 'wb') as fh:
            fh.write((nl0.join(o) + nl0).encode('utf-8'))
        for f in g:
            mapping.append((os.path.relpath(os.path.join(d, f), root), os.path.relpath(outp, root)))
            move_old(os.path.join(d, f))


merge_notes(os.path.join(root, 'decomp', 'notes'), 'NOTES_', 80)
merge_notes(os.path.join(iop, 'notes'), 'NOTES_', 80)

# ---- build scripts: the merged files are already big, so no unity batches by default (DECOMP_UNITY=1 turns them on)
def edit(rel, pairs):
    p = os.path.join(root, rel)
    if not os.path.exists(p):
        return
    with open(p, 'rb') as f:
        t = f.read().decode('utf-8')
    for o_, n_ in pairs:
        o2, n2 = (o_.replace('\n', '\r\n'), n_.replace('\n', '\r\n')) if '\r\n' in t else (o_, n_)
        if o2 in t:
            t = t.replace(o2, n2, 1)
        elif n2 not in t:
            print('WARNING: %s: line not found: %s' % (rel, o_.strip()[:70]))
    with open(p, 'wb') as f:
        f.write(t.encode('utf-8'))


edit('build.sh', [('DECOMPUNITY=ON; [ "$DECOMP_UNITY" = "0" ] && DECOMPUNITY=OFF',
                   'DECOMPUNITY=OFF; [ "$DECOMP_UNITY" = "1" ] && DECOMPUNITY=ON  # GitHub copy: decomp files are merged (tools/merge_decomp.py), so no unity batches by default')])
edit('build.bat', [('set "DECOMPUNITY=ON"\nif "%DECOMP_UNITY%"=="0" set "DECOMPUNITY=OFF"',
                    'rem GitHub copy: the decomp files are merged (tools\\merge_decomp.py), so no unity batches by default\nset "DECOMPUNITY=OFF"\nif "%DECOMP_UNITY%"=="1" set "DECOMPUNITY=ON"')])
edit('README.md', [('decompiled by hand into readable C++, one function per file named by its original address. |',
                    'decompiled by hand into readable C++. About 75 functions per file in address order (`fns_<first>-<last>.cpp`), each under a line with its address and name; `decomp/MERGED_FILES.md` lists where each old one-function file went. |')])
# the merge script itself goes into tools/ so the layout can be explained and redone
try:
    shutil.copy2(os.path.abspath(__file__), os.path.join(root, 'tools', 'merge_decomp.py'))
except Exception as e:
    print('WARNING: could not copy merge_decomp.py into tools/:', e)

# ---- where everything went
lines = ['# Where the old one-function-per-file sources went', '',
         'The GitHub copy joins the decomp\'s small files into bigger ones (tools/merge_decomp.py). Search for a',
         'function\'s address or name in decomp/src, or find its old file name here.', '',
         '| Old file | Now in |', '| --- | --- |']
for o_, n_ in mapping:
    lines.append('| %s | %s |' % (o_.replace('\\', '/'), n_.replace('\\', '/')))
with open(os.path.join(root, 'decomp', 'MERGED_FILES.md'), 'w', encoding='utf-8', newline='\n') as f:
    f.write('\n'.join(lines) + '\n')
print('merged', len(mapping), 'files; old files moved to', old_root)
