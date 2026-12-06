#!/usr/bin/env python3
r"""port 5559 (12-04, Jared: no PS2Recomp code, tools or names): run ONCE, after tools\bake_runtime_5558.py.
Gives the project's own runtime\ our own names:
  folders   runtime\ps2xRuntime -> runtime\core, runtime\ps2xIOP -> runtime\iop
  files     ps2_recompiled_functions.h -> ps2_game_functions.h, cmake\no_recompiled_5548.py -> native_only_5548.py
            (a generated ps2_recompiled_stubs.h left in runtime\ is moved to build\old_runtime_files\)
  text      in runtime\, decomp\ and tools\ (text files only): the RENAMES below (folder names, the game target
            ps2EntryRunner -> sho_game, project PS2RetroX -> sho, g_ps2RecompiledFunctionTable -> g_gameFunctionTable,
            RecompiledFunction -> GameFunction, recomp_run.log -> sho_run.log)
  top CMakeLists.txt  the add_subdirectory lines for the recompiler, analyzer, tests and studio (not in runtime\)
            are taken out.
Kept on purpose: the ps2x prefix, the PS2X_* options, and // PS2RECOMP-QUIRK: notes (they record where the old
recompiled code differed from a real PS2). Every file changed is first copied to build\old_runtime_files\<time>\
(nothing is deleted). Prints, and writes to build\rename_5559_left.txt, every place that still says PS2Recomp or a
ps2x folder name, for a later clean-up. Refuses to run twice (runtime\core is there already).
tools\prepare.py (5559) applies the same RENAMES to any port still written against the old names."""
import os, re, shutil, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RT = os.path.join(ROOT, 'runtime')
STAMP = time.strftime('%Y%m%d_%H%M%S')
OLD = os.path.join(ROOT, 'build', 'old_runtime_files', STAMP)

# keep in step with RENAMES_5559 in tools/prepare.py
RENAMES = [
    (r'(?<=[ab]/)ps2xRuntime/', 'core/'), (r'(?<=[ab]/)ps2xIOP/', 'iop/'),
    (r'\bps2xRuntime\b', 'core'), (r'\bps2xIOP\b', 'iop'),
    (r'\bps2EntryRunner\b', 'sho_game'), (r'\bPS2RetroX\b', 'sho'),
    (r'\bg_ps2RecompiledFunctionTable', 'g_gameFunctionTable'), (r'\bRecompiledFunction\b', 'GameFunction'),
    (r'\brecomp_run\.log\b', 'sho_run.log'),
    (r'\bps2_recompiled_functions\b', 'ps2_game_functions'), (r'\bno_recompiled_5548\b', 'native_only_5548'),
]
TEXT = ('.c', '.cc', '.cpp', '.cxx', '.h', '.hpp', '.inc', '.txt', '.cmake', '.py', '.bat', '.sh', '.md', '.json',
        '.gradle', '.xml', '.in', '.rc', '.toml', '.ini', '.kts', '.pro', '.mk', '.yml', '.yaml')
SKIP_DIRS = {'.git', 'build', '__pycache__'}


def backup(path):
    dest = os.path.join(OLD, os.path.relpath(path, ROOT))
    if not os.path.exists(dest):
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        shutil.copy2(path, dest)


def move_aside(path):
    dest = os.path.join(OLD, os.path.relpath(path, ROOT))
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    shutil.move(path, dest)


def is_text(path):
    name = os.path.basename(path)
    return name == 'CMakeLists.txt' or name.endswith(TEXT)


def main():
    if not os.path.isfile(os.path.join(RT, 'BASE_VERSION.txt')):
        sys.exit('rename 5559: runtime\\ is missing (run tools\\vendor_runtime_5556.py, then bake_runtime_5558.py)')
    if os.path.isdir(os.path.join(RT, 'core')):
        sys.exit('rename 5559: runtime\\core is there already: nothing done')
    for d in ('base\\patches', 'ports'):
        p = os.path.join(ROOT, *d.split('\\'))
        if os.path.isdir(p) and any(f.endswith('.patch') for f in os.listdir(p)):
            print('rename 5559: note: %s\\ still has patches; prepare.py applies them through the same renames' % d)

    # 1. folders
    for a, b in (('ps2xRuntime', 'core'), ('ps2xIOP', 'iop')):
        if os.path.isdir(os.path.join(RT, a)):
            os.rename(os.path.join(RT, a), os.path.join(RT, b))
            print('rename 5559: runtime\\%s -> runtime\\%s' % (a, b))

    # 2. files
    for root, dirs, files in os.walk(RT):
        dirs[:] = [x for x in dirs if x not in SKIP_DIRS]
        for f in files:
            p = os.path.join(root, f)
            if f == 'ps2_recompiled_stubs.h':
                move_aside(p); print('rename 5559: generated %s moved to build\\old_runtime_files' % os.path.relpath(p, ROOT))
            elif f == 'ps2_recompiled_functions.h':
                os.rename(p, os.path.join(root, 'ps2_game_functions.h')); print('rename 5559: %s -> ps2_game_functions.h' % os.path.relpath(p, ROOT))
            elif f == 'no_recompiled_5548.py':
                os.rename(p, os.path.join(root, 'native_only_5548.py')); print('rename 5559: %s -> native_only_5548.py' % os.path.relpath(p, ROOT))

    # 3. text
    changed = 0
    for top in ('runtime', 'decomp', 'tools'):
        for root, dirs, files in os.walk(os.path.join(ROOT, top)):
            dirs[:] = [x for x in dirs if x not in SKIP_DIRS]
            for f in files:
                p = os.path.join(root, f)
                if not is_text(p) or os.path.abspath(p) == os.path.abspath(__file__) or f == 'prepare.py':
                    continue
                raw = open(p, 'rb').read()
                if b'\0' in raw:
                    continue
                text = raw.decode('utf-8', errors='surrogateescape')
                new = text
                for a, b in RENAMES:
                    new = re.sub(a, b, new)
                if new != text:
                    backup(p)
                    open(p, 'wb').write(new.encode('utf-8', errors='surrogateescape'))
                    changed += 1
    print('rename 5559: %d text files changed (old copies in build\\old_runtime_files\\%s)' % (changed, STAMP))

    # 4. top CMakeLists.txt: no recompiler / analyzer / tests / studio
    top = os.path.join(RT, 'CMakeLists.txt')
    if os.path.isfile(top):
        text = open(top, encoding='utf-8', errors='surrogateescape').read()
        new = re.sub(r'(?m)^([ \t]*)add_subdirectory\((ps2xRecomp|ps2xAnalyzer|ps2xTest|ps2xStudio)\)[ \t]*$',
                     r'\1# port 5559: \2 is not part of this project', text)
        if new != text:
            backup(top)
            open(top, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(new)
            print('rename 5559: top CMakeLists.txt no longer adds the recompiler, analyzer, tests or studio')

    # 5. what still says the old names
    pat = re.compile(r'(?i:PS2Recomp)|ps2xRecomp|ps2xRuntime|ps2xIOP\b|ps2_recomp\b|g_ps2Recompiled')
    left = []
    for top in ('runtime', 'decomp', 'tools', 'build.bat', 'build.sh'):
        tp = os.path.join(ROOT, top)
        walk = [(os.path.dirname(tp), [], [os.path.basename(tp)])] if os.path.isfile(tp) else os.walk(tp)
        for root, dirs, files in walk:
            dirs[:] = [x for x in dirs if x not in SKIP_DIRS]
            for f in files:
                p = os.path.join(root, f)
                if not is_text(p):
                    continue
                for n, line in enumerate(open(p, encoding='utf-8', errors='replace'), 1):
                    if pat.search(line) and 'PS2RECOMP-QUIRK' not in line:
                        left.append('%s:%d: %s' % (os.path.relpath(p, ROOT), n, line.strip()[:160]))
    os.makedirs(os.path.join(ROOT, 'build'), exist_ok=True)
    out = os.path.join(ROOT, 'build', 'rename_5559_left.txt')
    with open(out, 'w', encoding='utf-8', newline='\n') as w:
        w.write('\n'.join(left) + '\n')
    files_left = sorted({l.split(':', 1)[0] for l in left})
    print('rename 5559: %d lines in %d files still name PS2Recomp or an old folder (mostly comments): build\\rename_5559_left.txt'
          % (len(left), len(files_left)))
    for f in files_left[:40]:
        print('   ', f)
    with open(os.path.join(RT, 'BASE_VERSION.txt'), 'a', newline='\n') as w:
        w.write('renamed %s by tools/rename_runtime_5559.py: ps2xRuntime -> core, ps2xIOP -> iop, ps2EntryRunner -> sho_game\n'
                % time.strftime('%Y-%m-%d'))
    print('rename 5559: done. Move .tools\\runtime aside (old folder names) and run build.bat')


if __name__ == '__main__':
    main()
