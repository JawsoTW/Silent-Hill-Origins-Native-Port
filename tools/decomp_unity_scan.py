#!/usr/bin/env python3
"""decomp_unity_scan.py (port 6202): which hand-written files (decomp/src/*.cpp) are safe to compile together in
unity batches. A file is "plain" when, outside function bodies, it has only #include lines, PS2X_DECOMP(...) blocks,
and namespace blocks that only declare functions (a ';' prototype, as 5534's pollStopAnyDepth). Anything else at
file scope (static helpers, constants, #define, using, structs, anonymous namespaces) could clash with or silently
change a neighbour in the same batch, so such a file is compiled on its own as before.
Writes decomp/UNITY_SKIP.txt (one file name per line: compiled alone). Reads only decomp/src.
    python tools/decomp_unity_scan.py [decomp_dir]   (prints counts)"""
import os, re, sys

def strip(text):
    # drop comments, string and char literals (keep newlines so '#' lines stay at line starts)
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith('//', i):
            j = text.find('\n', i); i = n if j < 0 else j
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2); seg = text[i:n if j < 0 else j + 2]; out.append('\n' * seg.count('\n')); i = n if j < 0 else j + 2
        elif c == '"' or c == "'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            out.append(c + c); i = j + 1
        else:
            out.append(c); i += 1
    return ''.join(out)

PROTO = re.compile(r'^[\w\s\*&:<>,\[\]]+\([^{};]*\)\s*(noexcept\s*)?;$', re.S)

def ns_ok(body):
    # only function prototypes inside the namespace block
    for st in [s.strip() for s in body.split(';')]:
        if st and not PROTO.match(st + ';'):
            return False
    return '{' not in body

def plain(text):
    t = strip(text)
    lines = []
    for ln in t.split('\n'):
        s = ln.strip()
        if s.startswith('#'):
            if re.match(r'#\s*(include|pragma\s+once)\b', s):
                continue
            return False, 'preprocessor: ' + s[:40]
        lines.append(ln)
    t = '\n'.join(lines)
    i, n = 0, len(t)
    while i < n:
        if t[i].isspace():
            i += 1; continue
        m = re.compile(r'PS2X_DECOMP\s*\(').match(t, i)
        if m:
            depth, j = 1, m.end()
            while j < n and depth:
                depth += {'(': 1, ')': -1}.get(t[j], 0); j += 1
            k = t.find('{', j)
            if k < 0 or t[j:k].strip():
                return False, 'PS2X_DECOMP without a body'
            depth, j = 1, k + 1
            while j < n and depth:
                depth += {'{': 1, '}': -1}.get(t[j], 0); j += 1
            i = j; continue
        m = re.compile(r'namespace\s+(\w+)\s*\{').match(t, i)
        if m:
            depth, j = 1, m.end()
            while j < n and depth:
                depth += {'{': 1, '}': -1}.get(t[j], 0); j += 1
            if not ns_ok(t[m.end():j - 1]):
                return False, 'namespace ' + m.group(1) + ' with more than prototypes'
            i = j; continue
        return False, 'file scope: ' + t[i:i + 40].split('\n')[0]
    return True, ''

def main():
    d = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'decomp')
    src = os.path.join(d, 'src')
    names = sorted(f for f in os.listdir(src) if f.endswith('.cpp'))
    skip, why = [], {}
    for f in names:
        ok, reason = plain(open(os.path.join(src, f), encoding='utf-8', errors='replace').read())
        if not ok:
            skip.append(f); k = reason.split(':')[0]; why[k] = why.get(k, 0) + 1
    out = os.path.join(d, 'UNITY_SKIP.txt')
    keep = os.path.join(d, 'UNITY_SKIP_EXTRA.txt') # names added by hand (kept out too)
    if os.path.isfile(keep):
        for ln in open(keep, encoding='utf-8'):
            ln = ln.strip()
            if ln.endswith('.cpp') and not ln.startswith('#') and ln not in skip:
                skip.append(ln)
    text = ('# port 6202: hand-written files compiled on their own, not in unity batches. Written by\n'
            '# tools/decomp_unity_scan.py (build.bat runs it); to keep another file out, name it in UNITY_SKIP_EXTRA.txt.\n'
            + ''.join(f + '\n' for f in sorted(skip)))
    old = open(out, encoding='utf-8').read() if os.path.isfile(out) else None
    if old != text: # only when it changed: cmake re-runs when this file's date changes
        with open(out, 'w', newline='\n', encoding='utf-8') as o:
            o.write(text)
    print(f'unity scan: {len(names)} files: {len(names) - len(skip)} in unity batches, {len(skip)} on their own'
          + ('' if old != text else ' (list unchanged)'))
    for k, v in sorted(why.items(), key=lambda x: -x[1]):
        print(f'  {v:5d}  {k}')

if __name__ == '__main__':
    main()
