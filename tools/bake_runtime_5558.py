#!/usr/bin/env python3
r"""port 5558 (12-04, PS2Recomp off completely, names step part 1): BAKE the ports into runtime\\. Run after a
build.bat whose step 2 passed (".tools\\runtime.staging" is then exactly runtime\\ + base\\patches + ports\\):
  - the old runtime\\ is MOVED (never deleted) to build\\old_runtime\\<time>\\ and the staging copy becomes runtime\;
  - base\\patches\\*.patch and ports\\*.patch are MOVED to base\\baked\\ and ports\\baked\\ (kept, no longer applied:
    prepare.py only reads *.patch directly in those two folders);
  - runtime\\BASE_VERSION.txt says what it was made from.
New ports keep going in ports\\ on top, as before. Refuses to run if step 2's stamp does not match the patches now."""
import hashlib, os, shutil, subprocess, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
rt, d = os.path.join(ROOT, 'runtime'), os.path.join(ROOT, '.tools', 'runtime')
staging = d + '.staging'
# the same hash prepare.py runtime writes, so a stale staging copy is never baked
patches = []
for sub in (('base', 'patches'), ('ports',)):
    pdir = os.path.join(ROOT, *sub)
    if os.path.isdir(pdir):
        patches += [os.path.join(pdir, p) for p in sorted(os.listdir(pdir)) if p.endswith('.patch')]
h = hashlib.sha1(b'runtime 5556 ' + open(os.path.join(rt, 'BASE_VERSION.txt'), 'rb').read())
for p in patches:
    h.update(os.path.basename(p).encode()); h.update(open(p, 'rb').read().replace(b'\r\n', b'\n'))
stamp = os.path.join(d, '.sho_clean_base')
if not (os.path.isdir(staging) and os.path.isfile(stamp) and open(stamp).read().strip() == h.hexdigest()):
    sys.exit('bake: run build.bat first (step 2 must have put the current base patches and ports on runtime\\)')
when = time.strftime('%Y%m%d_%H%M%S')
old = os.path.join(ROOT, 'build', 'old_runtime', when)
os.makedirs(os.path.dirname(old), exist_ok=True)
shutil.move(rt, old)
shutil.copytree(staging, rt, ignore=shutil.ignore_patterns('.git'))
nb = np = 0
for sub, dest in ((('base', 'patches'), ('base', 'baked')), (('ports',), ('ports', 'baked'))):
    src, dst = os.path.join(ROOT, *sub), os.path.join(ROOT, *dest)
    os.makedirs(dst, exist_ok=True)
    for p in sorted(os.listdir(src)):
        if p.endswith('.patch'):
            shutil.move(os.path.join(src, p), os.path.join(dst, p))
            if sub == ('ports',):
                np += 1
            else:
                nb += 1
base_line = open(os.path.join(old, 'BASE_VERSION.txt')).read().strip()
with open(os.path.join(rt, 'BASE_VERSION.txt'), 'w', newline='\n') as w:
    w.write('%s\nbaked %s by tools/bake_runtime_5558.py: + %d base patches (base\\baked) + %d ports (ports\\baked)\n'
            % (base_line, time.strftime('%Y-%m-%d %H:%M'), nb, np))
print('bake: runtime\\ now has the %d base patches and %d ports in it (old runtime\\ moved to %s)'
      % (nb, np, os.path.relpath(old, ROOT)))
