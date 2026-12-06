#!/usr/bin/env python3
"""List every call to the given functions in a 5517 trace, in order: python calls_of_5517.py trace.bin 0x24E278 0x... [--max N]"""
import struct, sys
REC = struct.Struct('<II4QII')
args = [a for a in sys.argv[1:] if not a.startswith('--')]
mx = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 200
if '--max' in sys.argv:
    args.remove(str(mx))
want = {int(a, 16) for a in args[1:]}
data = open(args[0], 'rb').read()
n = 0
for i in range(len(data) // REC.size):
    fn, th, a0, a1, a2, a3, f12, f13 = REC.unpack_from(data, i * REC.size)
    if fn in want:
        print(f'#{i} thread {th} 0x{fn:X} a0 {a0:#x} a1 {a1:#x} a2 {a2:#x} a3 {a3:#x}')
        n += 1
        if n >= mx:
            break
