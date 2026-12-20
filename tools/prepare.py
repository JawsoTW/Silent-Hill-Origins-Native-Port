#!/usr/bin/env python3
r"""sho-decomp-clean build helper (called by build.bat / build.sh). Steps:
  runtime  DIR                     put our runtime\ (core\, iop\, CMakeLists.txt) + base/patches/*.patch + the
                                   ported old fixes ports/*.patch (git apply, in name order) into DIR, writing only
                                   files that came out different (so unchanged files keep their dates); then the VU1
                                   code compiled ahead of time: ps2_vu1_compiled_pairs.inc from
                                   tools/vu1/vu1_compiled_pairs.txt and ps2_vu1_blocks*.inc from tools/vu1/vu1_blocks.txt
                                   (tools/vu1/vu1_blocks.py), each written only if it changed
  stamp    check|write STAMP FILE...  check: exit 0 when FILE... (contents) are the same as when STAMP was written
                                   (build.bat/build.sh use it to skip re-running cmake when nothing changed)
  fixtimes DIR...                  give files dated in the future the current time (else ninja rebuilds them every run)
port 5559 (12-04): the old steps for the recompiled build (base = clone stock PS2Recomp, toml, sync) are gone.
"""
import hashlib, os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# port 5559: the runtime folders and names lost their PS2Recomp names (tools/rename_runtime_5559.py did the tree).
# A port written against the old names (by a thread that still had the old tree) is applied through the same
# renames, so old ports keep working. Keep this list the same as RENAMES in tools/rename_runtime_5559.py.
RENAMES_5559 = [
    (r'(?<=[ab]/)ps2xRuntime/', 'core/'), (r'(?<=[ab]/)ps2xIOP/', 'iop/'),
    (r'\bps2xRuntime\b', 'core'), (r'\bps2xIOP\b', 'iop'),
    (r'\bps2EntryRunner\b', 'sho_game'), (r'\bPS2RetroX\b', 'sho'),
    (r'\bg_ps2RecompiledFunctionTable', 'g_gameFunctionTable'), (r'\bRecompiledFunction\b', 'GameFunction'),
    (r'\brecomp_run\.log\b', 'sho_run.log'),
    (r'\bps2_recompiled_functions\b', 'ps2_game_functions'), (r'\bno_recompiled_5548\b', 'native_only_5548'),
]
def renamed_5559(text):
    for a, b in RENAMES_5559:
        text = re.sub(a, b, text)
    return text


# port 5556 (12-04, requested: PS2Recomp off completely): the runtime is our own folder. runtime\ (made once by
# tools\vendor_runtime_5556.py from the stock copy the build used, e563698: ps2xRuntime, ps2xIOP, the top
# CMakeLists.txt, LICENSE, vita, android; no recompiler, studio, analyzer or tests) is the base; the base patches and
# ports go on top of a fresh copy of it in DIR.staging, and only files that came out different are written into DIR
# (so unchanged files keep their dates and only what a port changed rebuilds). Nothing is cloned or fetched. Hunks
# for the parts that are not in runtime\ (ps2xRecomp, ps2xAnalyzer, ps2xStudio, ps2xTest) are left out; a patch that
# only touches them is skipped with a line. Files in DIR that no longer come out of base + ports are moved (never
# deleted) to build\old_port_files\, as 6406 does.
# port 10000 (12-18): ports go on in NUMBER order (the digits a name starts with, then the name), not text order,
# so 10000-... comes after 9999c-... (text order put it before 1000-...). Same order as before for 4-digit names.
def port_order(name):
    m = re.match(r'\d+', name)
    return (int(m.group()) if m else 1 << 62, name)

LEFT_OUT_5556 = ('ps2xRecomp/', 'ps2xAnalyzer/', 'ps2xStudio/', 'ps2xTest/', '.github/')
def runtime_base(d):
    src = os.path.join(ROOT, 'runtime')
    if not os.path.isfile(os.path.join(src, 'BASE_VERSION.txt')):
        sys.exit('base: runtime\\ is missing: run "%s tools\\vendor_runtime_5556.py" once (port 5556), then tools\\bake_runtime_5558.py and tools\\rename_runtime_5559.py' % os.path.basename(sys.executable))
    patches = []
    for sub in (('base', 'patches'), ('ports',)):
        pdir = os.path.join(ROOT, *sub)
        if os.path.isdir(pdir):
            patches += [os.path.join(pdir, p) for p in sorted(os.listdir(pdir), key=port_order) if p.endswith('.patch')]
    h = hashlib.sha1(b'runtime 5559 ' + open(os.path.join(src, 'BASE_VERSION.txt'), 'rb').read())
    # port 5559b (12-04): runtime\ is plain source since 5558 and is edited directly (5561), so its files count too:
    # every file's path and contents (about 20 MB, a fraction of a second), else an edit never reached .tools\runtime
    for root, dirs, files in os.walk(src):
        dirs[:] = sorted(x for x in dirs if x not in ('.git', '__pycache__'))
        for f in sorted(files):
            a = os.path.join(root, f)
            h.update(os.path.relpath(a, src).replace(os.sep, '/').encode() + b'\0')
            with open(a, 'rb') as fh:
                h.update(fh.read())
    for p in patches:
        h.update(os.path.basename(p).encode()); h.update(open(p, 'rb').read().replace(b'\r\n', b'\n'))
    stamp = os.path.join(d, '.sho_clean_base')
    nports = sum(1 for p in patches if os.path.basename(os.path.dirname(p)) == 'ports')
    if os.path.isfile(stamp) and open(stamp).read().strip() == h.hexdigest():
        print(f'base: already applied ({len(patches) - nports} base patches, {nports} ports; runtime\\, port 5556)')
        vu1(d); return
    staging = d + '.staging'
    if os.path.isdir(staging):
        shutil.rmtree(staging)   # our own scratch copy, made again from runtime\ every time
    shutil.copytree(src, staging)
    subprocess.run(['git', 'init', '-q', staging], check=True)   # so git apply works relative to the staging folder
    if os.path.isfile(stamp):
        os.remove(stamp)
    tmp = os.path.join(ROOT, 'build', 'ports_5559')
    os.makedirs(tmp, exist_ok=True)
    for p in patches:
        text = open(p, encoding='utf-8', errors='replace').read()
        new = renamed_5559(text)
        if new != text:   # a port written against the old PS2Recomp names: apply a renamed copy (port 5559)
            p2 = os.path.join(tmp, os.path.basename(p))
            open(p2, 'w', encoding='utf-8', newline='').write(new)
            print('base: old names in', os.path.basename(p), '-> applied with the new names (port 5559)')
            p, text = p2, new
        files = re.findall(r'(?m)^diff --git a/(\S+) b/(\S+)', text)
        keep = [b for a, b in files if not b.startswith(LEFT_OUT_5556)]
        if files and not keep:
            print('base: skipped', os.path.basename(p), '(only the recompiler / tools PS2Recomp had; port 5556)')
            continue
        args = ['git', '-C', staging, 'apply', '--whitespace=nowarn'] + ['--exclude=%s*' % x for x in LEFT_OUT_5556] + [p]
        if subprocess.run(args).returncode:
            sys.exit(f'base: {os.path.basename(p)} does not apply (the patches before it applied)')
        print('base: applied', os.path.basename(p))
    os.makedirs(d, exist_ok=True)
    written, same, now = 0, 0, set()
    for root, dirs, files in os.walk(staging):
        dirs[:] = [x for x in dirs if x != '.git']
        for f in files:
            a = os.path.join(root, f)
            rel = os.path.relpath(a, staging)
            now.add(rel.replace(os.sep, '/'))
            b = os.path.join(d, rel)
            data = open(a, 'rb').read()
            if os.path.isfile(b) and open(b, 'rb').read() == data:
                same += 1
                continue
            os.makedirs(os.path.dirname(b), exist_ok=True)
            open(b, 'wb').write(data)
            written += 1
    moved = 0
    for root, dirs, files in os.walk(d):
        dirs[:] = [x for x in dirs if x != '.git']
        for f in files:
            b = os.path.join(root, f)
            rel = os.path.relpath(b, d).replace(os.sep, '/')
            if rel in now or rel.startswith('.sho_') or re.match(r'.*/ps2_vu1_.*\.inc$', rel):
                continue
            dest = os.path.join(ROOT, 'build', 'old_port_files', *rel.split('/'))
            if os.path.exists(dest):
                import time
                dest += time.strftime('.%Y%m%d_%H%M%S')
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            shutil.move(b, dest)
            moved += 1
    print(f'base: runtime\\ + {len(patches)} patches -> {os.path.basename(d)}: {written} files written, {same} unchanged'
          f'{", %d no longer made moved to build\\old_port_files" % moved if moved else ""} (port 5556)')
    open(stamp, 'w').write(h.hexdigest() + '\n')
    vu1(d)

def write_if_changed(target, text):
    """write text (\\n endings) with the line endings the file on disk has; False when nothing changes"""
    raw = open(target, 'rb').read() if os.path.exists(target) else b''
    data = text.replace('\n', '\r\n' if b'\r\n' in raw else '\n').encode('utf-8')
    if data == raw:
        return False
    with open(target, 'wb') as w:
        w.write(data)
    return True



def vu1(d):
    """the VU1 pairs (old patch 0026) and blocks (old patch 0048) compiled ahead of time, as old apply_patches.py
    wrote them; without them every VU1 instruction runs the general way (the old build had 3,153 blocks)"""
    vu = os.path.join(d, 'core', 'src', 'lib', 'vu')
    here = os.path.join(ROOT, 'tools', 'vu1')
    if not os.path.isdir(vu) or not os.path.isdir(here):
        return
    lines = ['// VU1 instruction pairs compiled ahead of time (sho patch 0026), as VU1_PAIR(lower, upper).',
             "// Written by tools/prepare.py from tools/vu1/vu1_compiled_pairs.txt; don't edit."]
    for line in open(os.path.join(here, 'vu1_compiled_pairs.txt')):
        f = line.split()
        if len(f) >= 2:
            lines.append('VU1_PAIR(0x%08Xu, 0x%08Xu)' % (int(f[0], 16), int(f[1], 16)))
    pairs = write_if_changed(os.path.join(vu, 'ps2_vu1_compiled_pairs.inc'), '\n'.join(lines) + '\n')
    if pairs:
        print('vu1: %d compiled pairs (ps2_vu1_compiled_pairs.inc written)' % (len(lines) - 2))
    sys.path.insert(0, here)
    import vu1_blocks
    src = os.path.join(here, 'vu1_blocks.txt')
    files, info = vu1_blocks.generate(vu1_blocks.merge([vu1_blocks.read_blocks(src)]) if os.path.exists(src) else [])
    changed = [n for n, t in sorted(files.items()) if write_if_changed(os.path.join(vu, n), t)]
    print('vu1: compiled blocks %s (%d files written)' % (info, len(changed)) if changed else 'vu1: compiled blocks unchanged')
    if pairs or changed:
        # the .cpp files only #include these behind __has_include, so ninja may not know they depend on them: touch
        # the ones that do (all in src/lib/vu) so they are compiled again
        for n in os.listdir(vu):
            if n.endswith('.cpp'):
                os.utime(os.path.join(vu, n))



def fixtimes(*dirs):
    import time
    now, fixed = time.time(), 0
    for d in dirs:
        for root, _, files in os.walk(d):
            for f in files:
                p = os.path.join(root, f)
                if os.path.getmtime(p) > now + 60:
                    os.utime(p, (now, now)); fixed += 1
    print(f'fixtimes: {fixed} future-dated files set to now')



def stamp(mode, path, *files):
    h = hashlib.sha1()
    for f in files:
        h.update(os.path.abspath(f).encode())
        with open(f, 'rb') as fh:
            for chunk in iter(lambda: fh.read(1 << 20), b''):
                h.update(chunk)
    if mode == 'write':
        open(path, 'w').write(h.hexdigest() + '\n')
        return
    if os.path.isfile(path) and open(path).read().strip() == h.hexdigest():
        print('stamp: unchanged'); sys.exit(0)
    print('stamp: changed'); sys.exit(1)




if __name__ == '__main__':
    cmd, args = sys.argv[1], sys.argv[2:]
    {'runtime': runtime_base, 'stamp': stamp, 'fixtimes': fixtimes}[cmd](*args)
