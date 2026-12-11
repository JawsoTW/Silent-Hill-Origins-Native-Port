#!/usr/bin/env python3
"""VU1 blocks compiled ahead of time (sho patch 0048).

The VU1 executor (ps2_vu1_core.cpp, "fast path") works out every pair's timing as it goes: when its operands are
ready, when flags/Q/P become visible. A VU1 program starts with nothing in flight, so for a given stretch of code
(a block: up to and including a branch's delay slot) and a given state of what is still in flight from before
(the block's signature), every pair always issues on the same cycle and every flag read sees the same producer.
This script compiles the blocks the game ran into C++ with all of that fixed, chained to each other with gotos.

  1. play with PS2X_VU1_RECORD=1 (recomp.bat --recordvu1): the runtime writes build\\vu1_blocks.txt on exit
  2. python tools/recomp/vu1_blocks.py build/vu1_blocks.txt        (merges into tools/recomp/vu1_blocks.txt)
  3. recomp.bat writes ps2_vu1_blocks.inc into PS2Recomp from tools/recomp/vu1_blocks.txt and rebuilds

A block only runs compiled while VU1 code memory still holds the code it was compiled from; anything else runs
the general way, exactly as before. PS2X_VU1_BLOCKS=0 turns compiled blocks off.

  python vu1_blocks.py --gen OUTDIR [blocks.txt]   writes the C++ files (what apply_patches.py does)
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
LIST = os.path.join(HERE, "vu1_blocks.txt")


# ---------------------------------------------------------------- reading / merging
def read_blocks(path):
    sigs, blocks = {}, []
    for line in open(path):
        t = line.split()
        if not t or t[0].startswith('#'):
            continue
        if t[0] == 'S':
            sigs[int(t[1])] = tuple(int(w, 16) for w in t[2:])
        elif t[0] == 'B':
            pc, sig, exitSig, exitOff, count, incons = int(t[1], 16), int(t[2]), int(t[3]), int(t[4]), int(t[5]), int(t[6])
            ends = int(t[7])
            pairs = []
            for p in t[8:]:
                a, b, lo, up = p.split(':')
                pairs.append((int(a, 16), int(b), int(lo, 16), int(up, 16)))
            blocks.append(dict(pc=pc, sig=sig, exitSig=exitSig, exitOff=exitOff, count=count, incons=incons,
                               ends=ends, pairs=pairs))
    # signature ids -> the signature words themselves
    for b in blocks:
        b['sig'] = sigs[b['sig']]
        b['exitSig'] = sigs[b['exitSig']]
    return blocks


def block_key(b):
    return (b['pc'], b['sig'], tuple((p[0], p[2], p[3]) for p in b['pairs']))


def merge(lists):
    out = {}
    for blocks in lists:
        for b in blocks:
            k = block_key(b)
            if k in out:
                o = out[k]
                if (o['exitSig'], o['exitOff'], o['ends'], [p[1] for p in o['pairs']]) != \
                        (b['exitSig'], b['exitOff'], b['ends'], [p[1] for p in b['pairs']]):
                    o['incons'] = 1
                o['count'] += b['count']
                o['incons'] |= b['incons']
            else:
                out[k] = dict(b)
    return list(out.values())


def write_blocks(path, blocks):
    sigs = {(): 0}
    for b in blocks:
        for s in (b['sig'], b['exitSig']):
            sigs.setdefault(s, len(sigs))
    with open(path, 'w') as f:
        f.write("# VU1 blocks (sho patch 0048): S id words.. / B pc sig exitSig exitOff count inconsistent ends pairs(pc:cycle:lower:upper)..\n")
        for s, i in sorted(sigs.items(), key=lambda x: x[1]):
            f.write("S %d%s\n" % (i, ''.join(' %08x' % w for w in s)))
        for b in sorted(blocks, key=lambda b: (b['pc'], sigs[b['sig']])):
            f.write("B %04x %d %d %d %d %d %d %s\n" % (b['pc'], sigs[b['sig']], sigs[b['exitSig']], b['exitOff'], b['count'],
                                                      b['incons'], b['ends'],
                                                      ' '.join('%04x:%d:%08x:%08x' % p for p in b['pairs'])))


# ---------------------------------------------------------------- instruction decoding (mirrors ps2_vu1_core.cpp)
def DEST(i): return (i >> 21) & 0xF
def FT(i): return (i >> 16) & 0x1F
def FS(i): return (i >> 11) & 0x1F
def FD(i): return (i >> 6) & 0x1F
def VIT(i): return (i >> 16) & 0xF
def VIS(i): return (i >> 11) & 0xF
def VID(i): return (i >> 6) & 0xF
def lane(k): return 1 << (3 - k)


def imm11(i):
    v = i & 0x7FF
    return v - 0x800 if v & 0x400 else v


class Usage:
    def __init__(self):
        self.vfRead = {}          # reg -> lanes
        self.vfWriteReg = 0
        self.vfWriteLanes = 0
        self.viRead = 0
        self.viWrite = 0
        self.accRead = 0
        self.accWrite = 0
        self.latency = 0
        self.viLatency = 0
        self.pipe = 'none'
        self.waitQ = self.waitP = self.delaysBranch = self.reserved = False

    def read(self, reg, lanes):
        if lanes == 0:
            return
        if reg in self.vfRead:
            self.vfRead[reg] |= lanes
        elif len(self.vfRead) < 2:
            self.vfRead[reg] = lanes

    def write(self, reg, lanes):
        if reg == 0 or lanes == 0:
            return
        if self.vfWriteReg == 0:
            self.vfWriteReg, self.vfWriteLanes = reg, lanes
        elif self.vfWriteReg == reg:
            self.vfWriteLanes |= lanes

    def readLanes(self, reg):
        return self.vfRead.get(reg, 0)


def upper_usage(up):
    u = Usage()
    u.pipe = 'fmac'
    u.latency = 4
    op, dest, fs, ft, fd = up & 0x3F, DEST(up), FS(up), FT(up), FD(up)
    if op <= 0x2F:
        u.read(fs, dest)
        u.write(fd, dest)
        if op <= 0x1B:
            u.read(ft, lane(op & 3))
        elif op >= 0x28:
            u.read(ft, 0xE if op == 0x2E else dest)
        if (0x08 <= op <= 0x0F) or op in (0x21, 0x23, 0x25, 0x27, 0x29, 0x2D, 0x2E):
            u.accRead = dest
        return u
    if op >= 0x3C:
        sp = (up & 3) | ((up >> 4) & 0x7C)
        writesAcc = sp <= 0x0F or (0x18 <= sp <= 0x1C) or sp == 0x1E or (0x20 <= sp <= 0x2A) or (0x2C <= sp <= 0x2E)
        if writesAcc:
            u.read(fs, dest)
            if sp <= 0x1B:
                u.read(ft, lane(sp & 3))
            elif 0x28 <= sp <= 0x2E:
                u.read(ft, 0xE if sp == 0x2E else dest)
            u.accWrite = dest
            if (0x08 <= sp <= 0x0F) or sp in (0x21, 0x23, 0x25, 0x27, 0x29, 0x2D):
                u.accRead = dest
        elif (0x10 <= sp <= 0x17) or sp == 0x1D:
            u.read(fs, dest)
            u.write(ft, dest)
        elif sp == 0x1F:
            u.read(fs, 0xE)
            u.read(ft, 0x1)
        elif sp not in (0x2F, 0x30):
            u.reserved = True
        return u
    u.reserved = True
    return u


def lower_usage(lo):
    u = Usage()
    if lo == 0 or lo == 0x8000033C:
        return u
    opHi = (lo >> 25) & 0x7F
    vfT, vfS, viT, viS, viD, dest = FT(lo), FS(lo), VIT(lo), VIS(lo), VID(lo), DEST(lo)

    def rv(r):
        if r:
            u.viRead |= 1 << r

    def wv(r):
        if r:
            u.viWrite |= 1 << r
    if opHi == 0x00: u.pipe = 'lsu'; u.latency = 4; rv(viS); u.write(vfT, dest); return u
    if opHi == 0x01: u.pipe = 'lsu'; u.latency = 1; rv(viT); u.read(vfS, dest); return u
    if opHi == 0x04: u.pipe = 'lsu'; u.latency = 4; rv(viS); wv(viT); return u
    if opHi == 0x05: u.pipe = 'lsu'; u.latency = 1; rv(viS); rv(viT); return u
    if opHi in (0x08, 0x09): u.pipe = 'ialu'; u.latency = 1; u.delaysBranch = True; rv(viS); wv(viT); return u
    if opHi in (0x10, 0x12, 0x13): u.pipe = 'ialu'; u.latency = 1; wv(1); return u
    if opHi == 0x11: u.pipe = 'fmac'; u.latency = 4; return u
    if opHi in (0x14, 0x16, 0x17): u.pipe = 'ialu'; u.latency = 1; wv(viT); return u
    if opHi == 0x15: u.pipe = 'fmac'; u.latency = 4; return u
    if opHi in (0x18, 0x1A, 0x1B): u.pipe = 'ialu'; u.latency = 1; rv(viS); wv(viT); return u
    if opHi == 0x1C: u.pipe = 'ialu'; u.latency = 1; wv(viT); return u
    if opHi == 0x20: u.pipe = 'branch'; return u
    if opHi == 0x21: u.pipe = 'branch'; u.latency = 1; wv(viT); return u
    if opHi == 0x24: u.pipe = 'branch'; rv(viS); return u
    if opHi == 0x25: u.pipe = 'branch'; u.latency = 1; rv(viS); wv(viT); return u
    if opHi in (0x28, 0x29): u.pipe = 'branch'; rv(viS); rv(viT); return u
    if opHi in (0x2C, 0x2D, 0x2E, 0x2F): u.pipe = 'branch'; rv(viS); return u
    if opHi != 0x40:
        u.reserved = True
        return u
    direct = lo & 0x3F
    if direct in (0x30, 0x31, 0x34, 0x35):
        u.pipe = 'ialu'; u.latency = 1; u.delaysBranch = True; rv(viS); rv(viT); wv(viD)
        return u
    if direct == 0x32:
        u.pipe = 'ialu'; u.latency = 1; u.delaysBranch = True; rv(viS); wv(viT)
        return u
    if direct < 0x3C:
        u.reserved = True
        return u
    sp = (lo & 3) | ((lo >> 4) & 0x7C)
    fsfLane, ftfLane = lane((lo >> 21) & 3), lane((lo >> 23) & 3)
    if sp in (0x30, 0x31): u.pipe = 'fmac'; u.latency = 4; u.read(vfS, 0xF if sp == 0x31 else dest); u.write(vfT, dest)
    elif sp in (0x34, 0x36): u.pipe = 'lsu'; u.latency = 4; u.viLatency = 1; u.delaysBranch = True; rv(viS); wv(viS); u.write(vfT, dest)
    elif sp in (0x35, 0x37): u.pipe = 'lsu'; u.latency = 1; u.delaysBranch = True; rv(viT); wv(viT); u.read(vfS, dest)
    elif sp == 0x38: u.pipe = 'fdiv'; u.latency = 7; u.read(vfS, fsfLane); u.read(vfT, ftfLane)
    elif sp == 0x39: u.pipe = 'fdiv'; u.latency = 7; u.read(vfT, ftfLane)
    elif sp == 0x3A: u.pipe = 'fdiv'; u.latency = 13; u.read(vfS, fsfLane); u.read(vfT, ftfLane)
    elif sp == 0x3B: u.pipe = 'fdiv'; u.waitQ = True
    elif sp == 0x3C: u.pipe = 'ialu'; u.latency = 1; u.delaysBranch = True; u.read(vfS, fsfLane); wv(viT)
    elif sp == 0x3D: u.pipe = 'fmac'; u.latency = 4; rv(viS); u.write(vfT, dest)
    elif sp == 0x3E: u.pipe = 'lsu'; u.latency = 4; rv(viS); wv(viT)
    elif sp == 0x3F: u.pipe = 'lsu'; u.latency = 1; rv(viS); rv(viT)
    elif sp in (0x40, 0x41): u.pipe = 'fmac'; u.latency = 4; u.write(vfT, dest)
    elif sp in (0x42, 0x43): u.pipe = 'ialu'; u.latency = 1; u.read(vfS, fsfLane)
    elif sp == 0x64: u.pipe = 'fmac'; u.latency = 4; u.write(vfT, dest)
    elif sp in (0x68, 0x69): u.pipe = 'ialu'; u.latency = 1; wv(viT)
    elif sp == 0x6C: u.pipe = 'xgkick'; u.latency = 2; rv(viS)
    elif sp in (0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x7C, 0x7D):
        u.pipe = 'efu'
        u.latency = {0x70: 11, 0x71: 18, 0x72: 18, 0x77: 18, 0x73: 24, 0x74: 54, 0x75: 54, 0x7C: 54,
                     0x76: 12, 0x78: 12, 0x7A: 12, 0x79: 29, 0x7D: 44}[sp]
        if sp <= 0x73: u.read(vfS, 0xE)
        elif sp == 0x74: u.read(vfS, 0xC)
        elif sp == 0x75: u.read(vfS, 0xA)
        elif sp == 0x76: u.read(vfS, 0xF)
        else: u.read(vfS, fsfLane)
    elif sp == 0x7B: u.pipe = 'efu'; u.waitP = True
    else: u.reserved = True
    return u


def upper_kind(up):
    """'nop', 'minmax', 'arith' (FMAC with MAC/status flags), 'conv' (ITOF/FTOI/ABS: no flags), 'clip', 'reserved'"""
    op = up & 0x3F
    if op >= 0x3C:
        sp = (up & 3) | ((up >> 4) & 0x7C)
        if sp in (0x2F, 0x30): return 'nop'
        if 0x10 <= sp <= 0x17 or sp == 0x1D: return 'conv'
        if sp == 0x1F: return 'clip'
        ok = sp <= 0x0F or (0x18 <= sp <= 0x1B) or sp == 0x1C or sp == 0x1E or (0x20 <= sp <= 0x2A) or sp in (0x2C, 0x2D, 0x2E)
        return 'arith' if ok else 'reserved'
    if 0x30 <= op <= 0x3B: return 'reserved'
    if (0x10 <= op <= 0x17) or op in (0x1D, 0x1F, 0x2B, 0x2F): return 'minmax'
    if op <= 0x0F or (0x18 <= op <= 0x2E): return 'arith'
    return 'reserved'


def lower_op(lo):
    """a name for the lower op's handling in the compiled code"""
    if lo == 0 or lo == 0x8000033C: return 'nop'
    opHi = (lo >> 25) & 0x7F
    names = {0x10: 'fceq', 0x11: 'fcset', 0x12: 'fcand', 0x13: 'fcor', 0x14: 'fseq', 0x15: 'fsset', 0x16: 'fsand',
             0x17: 'fsor', 0x18: 'fmeq', 0x1A: 'fmand', 0x1B: 'fmor', 0x1C: 'fcget', 0x20: 'b', 0x21: 'bal', 0x24: 'jr',
             0x25: 'jalr', 0x28: 'ibeq', 0x29: 'ibne', 0x2C: 'ibltz', 0x2D: 'ibgtz', 0x2E: 'iblez', 0x2F: 'ibgez'}
    if opHi in names: return names[opHi]
    if opHi == 0x40 and (lo & 0x3F) >= 0x3C and ((lo & 3) | ((lo >> 4) & 0x7C)) == 0x6C: return 'xgkick'
    return 'other'


BRANCHES = ('b', 'bal', 'jr', 'jalr', 'ibeq', 'ibne', 'ibltz', 'ibgtz', 'iblez', 'ibgez')


def simd_info(up):
    """decodeWords' uSimd (1 SIMD arithmetic, 2 nop, 3 min/max, 0 other), uForm, uSrc, uBc"""
    op = up & 0x3F
    sp = (up & 3) | ((up >> 4) & 0x7C)
    kind, ok = op, True
    if op >= 0x3C:
        kind = sp
        ok = sp <= 0x0F or (0x18 <= sp <= 0x1C) or sp == 0x1E or (0x20 <= sp <= 0x2A) or sp in (0x2C, 0x2D)
    elif op > 0x2F:
        ok = False
    form, src = -1, 0
    if ok:
        if kind <= 0x0F:
            form, src = kind >> 2, 0
        elif 0x18 <= kind <= 0x1B:
            form, src = 4, 0
        else:
            form, src = {0x1C: (4, 1), 0x1E: (4, 2), 0x20: (0, 1), 0x21: (2, 1), 0x22: (0, 2), 0x23: (2, 2), 0x24: (1, 1),
                         0x25: (3, 1), 0x26: (1, 2), 0x27: (3, 2), 0x28: (0, 3), 0x29: (2, 3), 0x2A: (4, 3), 0x2C: (1, 3),
                         0x2D: (3, 3)}.get(kind, (-1, 0))
    nop = op >= 0x3C and sp in (0x2F, 0x30)
    minmax = op < 0x30 and ((0x10 <= op <= 0x17) or op in (0x1D, 0x1F, 0x2B, 0x2F))
    if nop:
        return 2, 0, 0, 0
    if minmax:
        return 3, (1 if ((0x10 <= op <= 0x13) or op in (0x1D, 0x2B)) else 0), (0 if op <= 0x17 else (2 if op in (0x1D, 0x1F) else 3)), op & 3
    if form >= 0:
        return 1, form, src, kind & 3
    return 0, 0, 0, 0


def clean_mask(p, clean, cleanAcc):
    """which operands of the pair's upper op hold VU-normal values in the lanes it reads (gUp's Clean)"""
    uSimd, uForm, uSrc, uBc = simd_info(p.up)
    if uSimd not in (1, 3):
        return 0
    dest, fs, ft = DEST(p.up), FS(p.up), FT(p.up)
    m = 0
    if (clean[fs] & dest) == dest:
        m |= 1
    if uSrc == 0 and clean[ft] & lane(uBc):
        m |= 2
    elif uSrc == 3 and (clean[ft] & dest) == dest:
        m |= 2
    if uSimd == 1 and uForm in (2, 3) and (cleanAcc & dest) == dest:
        m |= 4
    return m


def clean_after(p, clean, cleanAcc):
    """register lanes holding VU-normal values after the pair (results of FMAC ops always are; loads aren't)"""
    new = list(clean)
    U, L = p.U, p.L
    if U.vfWriteReg:
        up = p.up
        op = up & 0x3F
        sp = (up & 3) | ((up >> 4) & 0x7C)
        ok = True
        if op >= 0x3C and 0x14 <= sp <= 0x17:
            ok = False   # FTOI: integers
        if ok:
            new[U.vfWriteReg] |= U.vfWriteLanes
        else:
            new[U.vfWriteReg] &= ~U.vfWriteLanes
    acc = cleanAcc | U.accWrite
    if L.vfWriteReg and not p.lowerWriteSuppressed and not p.iBit:
        lo = p.lo
        opHi = (lo >> 25) & 0x7F
        lsp = (lo & 3) | ((lo >> 4) & 0x7C)
        r, lanes = L.vfWriteReg, L.vfWriteLanes
        if opHi == 0x40 and lsp == 0x30:           # MOVE
            got = clean[FS(lo)] & lanes
        elif opHi == 0x40 and lsp == 0x31:         # MR32: x<-y, y<-z, z<-w, w<-x
            c0 = clean[FS(lo)]
            rot = ((c0 << 1) & 0xE) | ((c0 >> 3) & 1)
            got = rot & lanes
        elif opHi == 0x40 and lsp in (0x40, 0x41, 0x64):   # RNEXT/RGET/MFP
            got = lanes
        else:                                      # loads, MFIR
            got = 0
        new[r] = (new[r] & ~lanes) | got
    new[0] = 0xF
    return new, acc


def upper_reads_q(up):
    op = up & 0x3F
    sp = (up & 3) | ((up >> 4) & 0x7C)
    k = sp if op >= 0x3C else op
    return k in (0x1C, 0x20, 0x21, 0x24, 0x25)


def needs_cyc(p):
    """the pair does something that looks at the cycle: Q/P, PATH1 (stores, XGKICK)"""
    if upper_reads_q(p.up):
        return True
    if p.iBit:
        return False
    lo = p.lo
    opHi = (lo >> 25) & 0x7F
    if opHi in (0x01, 0x05):
        return True
    if opHi == 0x40 and (lo & 0x3F) >= 0x3C:
        sp = (lo & 3) | ((lo >> 4) & 0x7C)
        if sp in (0x35, 0x37, 0x3F) or 0x38 <= sp <= 0x3B or sp == 0x64 or sp == 0x6C or 0x70 <= sp <= 0x7D:
            return True
    return False


class Pair:
    def __init__(self, pc, off, lo, up):
        self.pc, self.off, self.lo, self.up = pc, off, lo, up
        self.iBit = (up >> 31) & 1
        self.eBit = (up >> 30) & 1
        self.dBit = (up >> 28) & 1
        self.tBit = (up >> 27) & 1
        self.U = upper_usage(up)
        self.L = lower_usage(lo) if not self.iBit else Usage()
        self.ukind = upper_kind(up)
        self.lop = 'loi' if self.iBit else lower_op(lo)
        uw = self.U.vfWriteReg
        self.shadowReg = 0
        self.lowerWriteSuppressed = False
        if uw != 0 and (self.L.readLanes(uw) != 0 or self.L.vfWriteReg == uw):
            self.shadowReg = uw
            self.lowerWriteSuppressed = self.L.vfWriteReg == uw
        # result outputs (decodeWords' addWrite list): (index, latency)
        w = []
        if self.L.vfWriteReg != 0 and not self.lowerWriteSuppressed:
            for l in range(4):
                if self.L.vfWriteLanes & lane(l):
                    w.append((self.L.vfWriteReg * 4 + l, self.L.latency))
        if self.U.vfWriteReg != 0:
            for l in range(4):
                if self.U.vfWriteLanes & lane(l):
                    w.append((self.U.vfWriteReg * 4 + l, self.U.latency))
        for r in range(1, 16):
            if self.L.viWrite & (1 << r):
                w.append((128 + r, self.L.viLatency or self.L.latency))
        for l in range(4):
            if self.U.accWrite & lane(l):
                w.append((144 + l, 1))
        self.writes = w[:10]
        # the VI the lower op writes (one at most here)
        self.viWritten = [r for r in range(1, 16) if self.L.viWrite & (1 << r)]

    def upper_flags(self):
        """(writesMac/status, writesClip) of the upper op's flag entry"""
        if self.ukind == 'arith':
            return (DEST(self.up) != 0, False)
        if self.ukind == 'clip':
            return (False, True)
        return (False, False)


def parse_sig(words):
    s = dict(ready={}, flags=[], fdiv=None, efu={}, efuRes=None, backup=None, branch=None, ebit=False)
    for w in words:
        t = w >> 28
        if t == 0: s['ready'][w >> 16] = w & 0xFFFF
        elif t == 1: s['flags'].append(((w >> 8) & 0xFFFFF, w & 0xFF))
        elif t == 2: s['fdiv'] = w & 0xFFFFFFF
        elif t == 3: s['efu'][(w >> 16) & 0xFFF] = w & 0xFFFF
        elif t == 4: s['efuRes'] = w & 0xFFFFFFF
        elif t == 5: s['backup'] = w & 0xFF
        elif t == 6: s['branch'] = w & 0xFFFFFFF
        elif t == 7: s['ebit'] = True
    return s


class Skip(Exception):
    pass


# ---------------------------------------------------------------- the compiler
class Gen:
    def __init__(self, blocks):
        self.blocks = []
        bad = {}
        for b in blocks:
            try:
                self.check(b)
                self.blocks.append(b)
            except Skip as e:
                bad[str(e)] = bad.get(str(e), 0) + 1
        self.skipped = bad
        self.sigs = {(): 0}
        for b in self.blocks:
            for s in (b['sig'], b['exitSig']):
                self.sigs.setdefault(s, len(self.sigs))
        self.index = {}
        for n, b in enumerate(self.blocks):
            b['n'] = n
            self.index.setdefault((b['pc'], b['sig']), []).append(n)

    def check(self, b):
        if b['incons']:
            raise Skip('timing differed between runs')
        sig = parse_sig(b['sig'])
        if sig['branch'] is not None or sig['ebit']:
            raise Skip('starts in a delay slot')
        P = [Pair(*p) for p in b['pairs']]
        for i, p in enumerate(P):
            if p.U.reserved or p.L.reserved or p.ukind == 'reserved':
                raise Skip('reserved instruction')
            if p.dBit or p.tBit:
                raise Skip('D/T bit')
            if p.lop in ('fseq', 'fsset', 'fsand', 'fsor'):
                raise Skip('reads/sets status flags (compiled blocks keep status timing loose)')
            if p.lop in BRANCHES and i != len(P) - 2:
                raise Skip('branch not followed by the block end')
            if p.eBit and not (b['ends'] and i == len(P) - 2):
                raise Skip('E bit not at the end')
        if b['ends'] and (len(P) < 2 or not P[-2].eBit):
            raise Skip('end without E bit')
        if not b['ends'] and (len(P) < 2 or P[-2].lop not in BRANCHES):
            raise Skip('no branch at the end')
        b['P'] = P
        b['psig'] = sig
        b['pexit'] = parse_sig(b['exitSig'])
        # the timing model has to reproduce the recorded exit state
        ready, flags, backup = self.model(b, len(P), b['exitOff'])
        ex = b['pexit']
        if ready != ex['ready']:
            raise Skip('timing model disagrees with the recording (ready state)')
        if [(r, bits) for r, bits, _, _ in flags] != ex['flags']:
            raise Skip('timing model disagrees with the recording (flags)')
        if backup != ex['backup']:
            raise Skip('timing model disagrees with the recording (VI backup)')

    # what is in flight at cycle T (relative to the block start) after the first n pairs ran
    def model(self, b, n, T):
        sig, P = b['psig'], b['P']
        ready = dict(sig['ready'])
        ents = [(r, bits, ('in', k), None) for k, (r, bits) in enumerate(sig['flags'])]  # (ready, bits, source, pair)
        for i in range(n):
            p = P[i]
            for idx, lat in p.writes:
                ready[idx] = p.off + lat
            wm, wc = p.upper_flags()
            ue = None
            if wm or wc:
                ue = [p.off + 4, (1 if wm else 0) | (2 if wc else 0), ('up', i), i]
                ents.append(ue)
            if p.lop == 'fcset':
                for e in ents:
                    if e[3] == i and e[2][0] == 'up':
                        e[1] &= ~2
                ents.append([p.off + 4, 2, ('fcset', i), i])
        ready = {k: v - T for k, v in ready.items() if v > T}
        flags = [(e[0] - T, e[1], e[2], e[3]) for e in ents if e[0] > T and e[1]]
        backup = None
        if n > 0:
            p = P[n - 1]
            if p.L.delaysBranch and p.viWritten:
                backup = p.viWritten[0]
        elif sig['backup'] is not None:
            backup = sig['backup']
        return ready, flags, backup

    # ------------------------------------------------------------ C++
    def gen(self, nparts):
        """the generated files: {name: text}. ps2_vu1_blocks.inc goes into ps2_vu1_core.cpp (tables, the entry),
        ps2_vu1_blocks_decl.inc into every part, ps2_vu1_blocks_NN.inc are the block functions, NPARTS files so
        each compiles separately (one file with all of them is too much for MSVC)"""
        import io
        files = {}
        sigl = sorted(self.sigs.items(), key=lambda x: x[1])
        head = ("// VU1 blocks compiled ahead of time (sho patch 0048). Written by tools/recomp/vu1_blocks.py from\n"
                "// tools/recomp/vu1_blocks.txt (what the runtime records); don't edit.\n")
        # declarations shared by everything
        d = io.StringIO(); w = d.write
        w(head)
        w("struct BlkLocals\n{\n    uint64_t cyc;\n    uint32_t fm[8], fc[8];\n    int32_t bkv;\n    uint64_t pairs;\n};\n")
        w("using Vu1BlockFn = int (*)(Ctx &, VU1State &, BlkLocals &, const bool *);\n")
        for b in self.blocks:
            w("int vu1B%d(Ctx &c, VU1State &st, BlkLocals &L, const bool *valid);\n" % b['n'])
        # materialization per signature
        for s, i in sigl:
            ps = parse_sig(s)
            w("inline void vu1Mat%d(Ctx &c, uint64_t cyc, const uint32_t *fm, const uint32_t *fc, int32_t bkv)\n{\n" % i)
            w("    (void)fm; (void)fc; (void)bkv;\n")
            w("    vu1MatBegin(c, cyc);\n")
            for idx, rel in sorted(ps['ready'].items()):
                w("    c.ready[%d] = cyc + %d;\n" % (idx, rel))
            w("    c.flagHead = 0; c.flagCount = %d;\n" % len(ps['flags']))
            for k, (rel, bits) in enumerate(ps['flags']):
                w("    vu1MatFlag(c.flags[%d], cyc + %d, %s, %s, %s, %s);\n" % (k, rel, ('fm[%d]' % k) if bits & 1 else '0u', 'true' if bits & 1 else 'false',
                                                                                ('fc[%d]' % k) if bits & 2 else '0u', 'true' if bits & 2 else 'false'))
            if ps['backup'] is not None:
                w("    c.backupValid = true; c.backupReg = %d; c.backupValue = bkv;\n" % ps['backup'])
            else:
                w("    c.backupValid = false;\n")
            w("}\n")
        files['ps2_vu1_blocks_decl.inc'] = d.getvalue()
        # the block functions, in parts
        per = (len(self.blocks) + nparts - 1) // nparts if self.blocks else 0
        for k in range(nparts):
            o = io.StringIO()
            o.write(head)
            for b in self.blocks[k * per:(k + 1) * per]:
                self.gen_block(o.write, b)
            files['ps2_vu1_blocks_%02d.inc' % k] = declare_locals(o.getvalue())
        # the tables and the entry, for ps2_vu1_core.cpp
        m = io.StringIO(); w = m.write
        w(head)
        w("// %d blocks, %d pairs, %d signatures\n" % (len(self.blocks), sum(len(b['P']) for b in self.blocks), len(sigl)))
        for k, v in sorted(self.skipped.items()):
            w("// not compiled: %d blocks (%s)\n" % (v, k))
        w("#define VU1_BLOCKS_COMPILED 1\n")
        w('#include "ps2_vu1_blocks_decl.inc"\n')
        words, offs = [], []
        for s, i in sigl:
            offs.append(len(words))
            words += list(s)
        offs.append(len(words))
        w("static const uint32_t kVu1SigWords[] = {%s};\n" % ','.join('0x%xu' % x for x in (words or [0])))
        w("static const uint32_t kVu1SigOffs[] = {%s};\n" % ','.join(str(x) for x in offs))
        w("static constexpr uint32_t kVu1SigCount = %d;\n" % len(sigl))
        code, coffs = [], []
        for b in self.blocks:
            coffs.append(len(code) // 3)
            for p in b['P']:
                code += [p.pc, p.lo, p.up]
        coffs.append(len(code) // 3)
        w("static const uint32_t kVu1BlockCode[] = {%s};\n" % ','.join('0x%xu' % x for x in (code or [0])))
        w("static const uint32_t kVu1BlockCodeOffs[] = {%s};\n" % ','.join(str(x) for x in coffs))
        w("static constexpr uint32_t kVu1BlockCount = %d;\n" % len(self.blocks))
        bm = [0] * (0x4000 // 64)
        for b in self.blocks:
            bm[(b['pc'] & 0x3FF8) >> 6] |= 1 << ((b['pc'] >> 3) & 7)
        w("// pcs where a compiled block starts\n")
        w("static const uint8_t kVu1BlockPcs[] = {%s};\n" % ','.join(str(x) for x in bm))
        w("static const Vu1BlockFn kVu1BlockFns[] = {%s};\n" % ','.join(['vu1B%d' % b['n'] for b in self.blocks] or ['nullptr']))
        w("// returns 1: the program ended; 0: left the compiled code at a block start (st.pc, state as the general\n")
        w("// executor keeps it); 3/4: left before an XGKICK that waits (4: in a delay slot); 2: (pc, signature) isn't compiled\n")
        w("static int vu1CompiledRun(Ctx &c, VU1State &st, uint32_t sigId, const bool *valid)\n{\n")
        w("    int target = -1;\n")
        w("    switch ((static_cast<uint64_t>(st.pc) << 32) | sigId)\n    {\n")
        for (pc, s), ns in sorted(self.index.items()):
            if len(ns) == 1:
                w("    case 0x%xull: target = %d; break;\n" % ((pc << 32) | self.sigs[s], ns[0]))
            else:
                w("    case 0x%xull: target = vu1PickBlock(valid, {%s}); break;\n" % ((pc << 32) | self.sigs[s], ','.join(map(str, ns))))
        w("    default: break;\n    }\n")
        w("    if (target < 0 || !valid[target])\n        return 2;\n")
        w("    BlkLocals L;\n    L.cyc = c.cyc;\n    L.pairs = 0;\n")
        w("    std::memset(L.fm, 0, sizeof L.fm);\n    std::memset(L.fc, 0, sizeof L.fc);\n")
        w("    vu1LoadFlags(c, st, L.fm, L.fc);\n")
        w("    L.bkv = c.backupValue;\n")
        w("    int n = target;\n    while (n >= 0)\n        n = kVu1BlockFns[n](c, st, L, valid);\n")
        w("    g_ps2xStatVu1BlockPairs.fetch_add(L.pairs, std::memory_order_relaxed);\n")
        w("    return n == -2 ? 1 : n == -3 ? 3 : n == -4 ? 4 : 0;\n}\n")
        files['ps2_vu1_blocks.inc'] = m.getvalue()
        return files

    def label_for(self, pc, sig):
        ns = self.index.get((pc, sig), [])
        return ns

    def gen_jump(self, w, pc_expr, pc_static, sig, ind):
        """go on to (pc, sig) - another compiled block or back to the general executor"""
        sid = self.sigs[sig]
        if pc_static is not None:
            ns = self.label_for(pc_static, sig)
            if len(ns) == 1:
                w(ind + "return %d;\n" % ns[0])
                return
            if len(ns) > 1:
                for n in ns:
                    w(ind + "if (valid[%d]) return %d;\n" % (n, n))
            w(ind + "{ vu1Mat%d(c, cyc, fm, fc, bkv); st.pc = 0x%x; return -1; }\n" % (sid, pc_static))
            return
        # dynamic target (JR/JALR)
        targets = sorted(set(pc for (pc, s) in self.index if s == sig))
        if targets:
            w(ind + "switch (%s)\n" % pc_expr + ind + "{\n")
            for t in targets:
                ns = self.label_for(t, sig)
                w(ind + "case 0x%x:" % t)
                for n in ns:
                    w(" if (valid[%d]) return %d;" % (n, n))
                w(" break;\n")
            w(ind + "default: break;\n" + ind + "}\n")
        w(ind + "{ vu1Mat%d(c, cyc, fm, fc, bkv); st.pc = %s; return -1; }\n" % (sid, pc_expr))

    def gen_block(self, w, b):
        n, P, sig = b['n'], b['P'], b['psig']
        sid = self.sigs[b['sig']]
        w("// %04x sig %d, %d pairs, ran %d times\n" % (b['pc'], sid, len(P), b['count']))
        w("int vu1B%d(Ctx &c, VU1State &st, BlkLocals &L, const bool *valid)\n{\n" % n)
        w("    uint64_t cyc = L.cyc;\n    uint32_t *fm = L.fm, *fc = L.fc;\n    int32_t &bkv = L.bkv;\n")
        w("    (void)fm; (void)fc; (void)bkv; (void)valid;\n")
        w("    if (!valid[%d])\n    { vu1Mat%d(c, cyc, fm, fc, bkv); st.pc = 0x%x; return -1; }\n" % (n, sid, b['pc']))
        w("    L.pairs += %d;\n" % len(P))
        w("    {\n")
        ind = "        "
        # flag entries in flight, in order: dict(ready, mac expr, clip expr)
        ents = []
        for k, (rel, bits) in enumerate(sig['flags']):
            ents.append(dict(ready=rel, mac=('fm[%d]' % k) if bits & 1 else None, clip=('fc[%d]' % k) if bits & 2 else None, src=('in', k)))

        def apply_due(t):
            lm = lc = None
            while ents and ents[0]['ready'] <= t:
                e = ents.pop(0)
                if e['mac'] is not None:
                    lm = e['mac']
                if e['clip'] is not None:
                    lc = e['clip']
            if lm is not None:
                w(ind + "st.mac = %s;\n" % lm)
            if lc is not None:
                w(ind + "st.clip = %s;\n" % lc)
        # which pairs need their VI value from before the write kept (branch reads, side exits, block exit)
        last = len(P) - 1
        clean, cleanAcc = [0xF] + [0] * 31, 0
        for i, p in enumerate(P):
            w(ind + "// %04x +%d  %08x %08x\n" % (p.pc, p.off, p.lo, p.up))
            w(ind + "{\n")
            jn = ind + "    "
            pre = P[i - 1].off + 1 if i > 0 else 0
            if p.lop == 'xgkick':
                # an XGKICK waits for the one before: leave to the general executor, which does that
                w(jn + "if (c.kickActive)\n" + jn + "{\n")
                self.gen_side_exit(w, b, i, pre, jn + "    ")
                w(jn + "}\n")
            if needs_cyc(p):
                w(jn + "c.cyc = cyc + %d;\n" % p.off)
            w(jn + "__m128 ur; uint32_t um = 0, uc = 0; LowerOut lw; (void)um; (void)uc;\n")
            wm, wc = p.upper_flags()
            w(jn + "gUp<0x%08xu, 0x%08xu, NM%d, %du>(c, st, ur, um, uc, sCur, sStk);\n" % (p.lo, p.up, i, clean_mask(p, clean, cleanAcc)))
            clean, cleanAcc = clean_after(p, clean, cleanAcc)
            if wm:
                w(jn + "m%d = um;\n" % i)
            if wc:
                w(jn + "k%d = uc;\n" % i)
            upEnt = None
            if wm or wc:
                upEnt = dict(ready=p.off + 4, mac=('m%d' % i) if wm else None, clip=('k%d' % i) if wc else None, src=('up', i))
            # lower
            op = p.lop
            t = p.off
            # VI as a branch reads it: the value before the previous pair's write, if that pair delays branches
            def bvi(r):
                if r == 0:
                    return '0'
                if i > 0:
                    q = P[i - 1]
                    if q.L.delaysBranch and r in q.viWritten:
                        return 'bk%d' % (i - 1)
                elif sig['backup'] == r:
                    return 'bkv'
                return 'st.vi[%d]' % r
            if op == 'loi':
                w(jn + "gLoi<0x%08xu>(st);\n" % p.lo)
            elif op == 'nop':
                pass
            elif op in ('fmeq', 'fmand', 'fmor', 'fceq', 'fcand', 'fcor', 'fcget'):
                apply_due(t)
                w(jn + "gFlagRead<0x%08xu>(st, lw);\n" % p.lo)
            elif op == 'fcset':
                if upEnt is not None and upEnt['clip'] is not None:
                    upEnt['clip'] = None
                w(jn + "c.workingClip = 0x%xu;\n" % (p.lo & 0xFFFFFF))
            elif op in BRANCHES:
                opHi = (p.lo >> 25) & 0x7F
                tgt = (p.pc + 8 + imm11(p.lo) * 8) & 0x3FFF
                s_, t_ = VIS(p.lo), VIT(p.lo)
                if op == 'b':
                    w(jn + "taken = true; tgt = 0x%x;\n" % tgt)
                elif op == 'bal':
                    w(jn + "taken = true; tgt = 0x%x;\n" % tgt)
                    if t_:
                        w(jn + "lw.viReg = %d; lw.viValue = %d;\n" % (t_, (p.pc + 16) // 8))
                elif op in ('jr', 'jalr'):
                    w(jn + "taken = true; tgt = (static_cast<uint32_t>(static_cast<uint16_t>(%s)) * 8u) & 0x3FFFu;\n" % bvi(s_))
                    if op == 'jalr' and t_:
                        w(jn + "lw.viReg = %d; lw.viValue = %d;\n" % (t_, (p.pc + 16) // 8))
                else:
                    a = "static_cast<int16_t>(%s)" % bvi(s_)
                    cond = {'ibeq': "%s == static_cast<int16_t>(%s)" % (a, bvi(t_)),
                            'ibne': "%s != static_cast<int16_t>(%s)" % (a, bvi(t_)),
                            'ibltz': "%s < 0" % a, 'ibgtz': "%s > 0" % a, 'iblez': "%s <= 0" % a, 'ibgez': "%s >= 0" % a}[op]
                    w(jn + "taken = %s; tgt = 0x%x;\n" % (cond, tgt))
            else:
                w(jn + "gLower<0x%08xu>(c, st, lw);\n" % p.lo)
            if upEnt is not None:
                ents.append(upEnt)
            if op == 'fcset':
                ents.append(dict(ready=p.off + 4, mac=None, clip='0x%xu' % (p.lo & 0xFFFFFF), src=('fcset', i)))
            # keep the VI value from before this pair's write where the next reader needs it
            need_bk = False
            if p.L.delaysBranch and p.viWritten:
                r = p.viWritten[0]
                if i < last:
                    q = P[i + 1]
                    if q.lop in BRANCHES or q.lop == 'xgkick':
                        need_bk = True
                else:
                    need_bk = True
            if need_bk:
                r = p.viWritten[0]
                if i < last:
                    w(jn + "bk%d = st.vi[%d];\n" % (i, r))
                else:
                    w(jn + "bkv = st.vi[%d];\n" % r)
            w(jn + "gWb<0x%08xu, 0x%08xu>(st, ur, lw);\n" % (p.lo, p.up))
            if p.eBit:
                w(jn + "st.ebit = true;\n")
            w(ind + "}\n")
            p.need_bk = need_bk
        # declarations: put at the top of the block scope (emitted text is assembled below)
        # block end
        E = b['exitOff']
        w(ind + "vu1Flush(st, sCur, sStk);\n")
        apply_due(E)
        # flags still in flight become the next block's fm/fc, in order
        ex = b['pexit']
        ents[:] = [e for e in ents if e['mac'] is not None or e['clip'] is not None]
        if [(e['ready'] - E, (1 if e['mac'] is not None else 0) | (2 if e['clip'] is not None else 0)) for e in ents] != ex['flags']:
            raise SystemExit('block %04x: pending flags %s vs recorded %s' % (b['pc'], ents, ex['flags']))
        if ents:
            tmps = []
            for k, e in enumerate(ents):
                if e['mac'] is not None:
                    w(ind + "const uint32_t nm%d = %s;\n" % (k, e['mac']))
                if e['clip'] is not None:
                    w(ind + "const uint32_t nc%d = %s;\n" % (k, e['clip']))
            for k, e in enumerate(ents):
                if e['mac'] is not None:
                    w(ind + "fm[%d] = nm%d;\n" % (k, k))
                if e['clip'] is not None:
                    w(ind + "fc[%d] = nc%d;\n" % (k, k))
        w(ind + "cyc += %d;\n" % E)
        w(ind + "L.cyc = cyc;\n")
        last_p = P[-1]
        if b['ends']:
            w(ind + "vu1Mat%d(c, cyc, fm, fc, bkv);\n" % self.sigs[b['exitSig']])
            w(ind + "st.pc = 0x%x;\n" % ((last_p.pc + 8) & 0x3FFF))
            w(ind + "return -2;\n")
        else:
            br = P[-2]
            fall = (last_p.pc + 8) & 0x3FFF
            if br.lop in ('b', 'bal'):
                tgt = (br.pc + 8 + imm11(br.lo) * 8) & 0x3FFF
                self.gen_jump(w, None, tgt, b['exitSig'], ind)
            elif br.lop in ('jr', 'jalr'):
                self.gen_jump(w, 'tgt', None, b['exitSig'], ind)
            else:
                tgt = (br.pc + 8 + imm11(br.lo) * 8) & 0x3FFF
                w(ind + "if (taken)\n" + ind + "{\n")
                self.gen_jump(w, None, tgt, b['exitSig'], ind + "    ")
                w(ind + "}\n")
                self.gen_jump(w, None, fall, b['exitSig'], ind)
        w("    }\n}\n")

    def gen_side_exit(self, w, b, i, pre, ind):
        """leave before pair i (an XGKICK), with the state as the general executor has it at cycle `pre`"""
        P = b['P']
        ready, flags, backup = self.model(b, i, pre)
        w(ind + "vu1Flush(st, sCur, sStk);\n")
        w(ind + "vu1MatBegin(c, cyc + %d);\n" % pre)
        for idx, rel in sorted(ready.items()):
            w(ind + "c.ready[%d] = cyc + %d;\n" % (idx, pre + rel))
        # flags: due ones applied, the rest queued
        due = self.flag_exprs(b, i, pre)
        for e in due['applied']:
            w(ind + e + "\n")
        w(ind + "c.flagHead = 0; c.flagCount = %d;\n" % len(due['pending']))
        for k, (rel, mac, clip) in enumerate(due['pending']):
            w(ind + "vu1MatFlag(c.flags[%d], cyc + %d, %s, %s, %s, %s);\n" % (k, pre + rel, mac or '0u', 'true' if mac else 'false', clip or '0u', 'true' if clip else 'false'))
        if backup is not None and i > 0:
            w(ind + "c.backupValid = true; c.backupReg = %d; c.backupValue = bk%d;\n" % (backup, i - 1))
        elif backup is not None:
            w(ind + "c.backupValid = true; c.backupReg = %d; c.backupValue = bkv;\n" % backup)
        else:
            w(ind + "c.backupValid = false;\n")
        inDelay = i > 0 and P[i - 1].lop in BRANCHES
        if inDelay:
            w(ind + "if (taken) { st.branchPending = true; st.branchTarget = tgt; st.branchDelay = 0; }\n")
        w(ind + "st.pc = 0x%x;\n" % P[i].pc)
        w(ind + "return %d;\n" % (-4 if inDelay else -3))

    def flag_exprs(self, b, n, T):
        """flag entries after n pairs at cycle T: statements applying the due ones, and the pending (rel, mac, clip)"""
        sig, P = b['psig'], b['P']
        ents = [dict(ready=rel, mac=('fm[%d]' % k) if bits & 1 else None, clip=('fc[%d]' % k) if bits & 2 else None)
                for k, (rel, bits) in enumerate(sig['flags'])]
        applied = []
        # entries due before pair j were already applied in the code where a reader came; replay all of it
        for j in range(n):
            p = P[j]
            wm, wc = p.upper_flags()
            ue = None
            if wm or wc:
                ue = dict(ready=p.off + 4, mac=('m%d' % j) if wm else None, clip=('k%d' % j) if wc else None)
            if p.lop == 'fcset' and ue is not None:
                ue['clip'] = None
            if ue is not None:
                ents.append(ue)
            if p.lop == 'fcset':
                ents.append(dict(ready=p.off + 4, mac=None, clip='0x%xu' % (p.lo & 0xFFFFFF)))
        pending = []
        lm = lc = None
        for e in ents:
            if e['ready'] <= T:
                if e['mac'] is not None:
                    lm = e['mac']
                if e['clip'] is not None:
                    lc = e['clip']
            elif e['mac'] is not None or e['clip'] is not None:
                pending.append((e['ready'] - T, e['mac'], e['clip']))
        if lm is not None:
            applied.append("st.mac = %s;" % lm)
        if lc is not None:
            applied.append("st.clip = %s;" % lc)
        return dict(applied=applied, pending=pending)


NPARTS = 16   # ps2_vu1_blocks_00.cpp .. _15.cpp in PS2Recomp (patch 0048)


def generate(blocks):
    """the generated files ({name: text}) for these blocks, and a one-line summary"""
    g = Gen(blocks)
    files = g.gen(NPARTS)
    info = "%d blocks (%d pairs), %d signatures" % (len(g.blocks), sum(len(b['P']) for b in g.blocks), len(g.sigs))
    for k, v in sorted(g.skipped.items()):
        info += "; not compiled: %d (%s)" % (v, k)
    return files, info


def gen_files(blocks, outdir):
    files, info = generate(blocks)
    for name, text in files.items():
        with open(os.path.join(outdir, name), 'w') as f:
            f.write(text)
    print(info + " -> " + outdir)


def declare_locals(text):
    """each block's scope declares the m#/k#/bk# variables it uses (so the gotos never cross an initialisation)"""
    import re
    out = []
    lines = text.split('\n')
    i = 0
    while i < len(lines):
        line = lines[i]
        out.append(line)
        if re.match(r'^int vu1B\d+\(', line):
            # the block body: up to the closing "    }" at block level
            j = i + 1
            body = []
            while not (lines[j] == '    }'):
                body.append(lines[j])
                j += 1
            body.append(lines[j])
            txt = '\n'.join(body)
            # an upper op's MAC flags are only worked out when something reads them
            def nm(mo):
                k = mo.group(1)
                uses = len(re.findall(r'\bm%s\b' % k, txt))
                return 'true' if uses > 1 else 'false'
            txt = re.sub(r'\bNM(\d+)\b', nm, txt)
            txt = '\n'.join(l for l in txt.split('\n')
                            if not (re.match(r'^\s*m(\d+) = um;$', l) and len(re.findall(r'\bm%s\b' % re.match(r'^\s*m(\d+)', l).group(1), txt)) == 1))
            body = txt.split('\n')
            names = sorted(set(re.findall(r'\b([mk]\d+|bk\d+)\b(?= =)', txt)), key=lambda s: (s[0], int(re.sub(r'\D', '', s))))
            # insert after the "    {" line that opens the block scope
            k = body.index('    {')
            decl = []
            mk = [x for x in names if not x.startswith('bk')]
            bk = [x for x in names if x.startswith('bk')]
            if mk:
                decl.append('        uint32_t %s;' % ', '.join(x + ' = 0' for x in mk))
            if bk:
                decl.append('        int32_t %s;' % ', '.join(x + ' = 0' for x in bk))
            decl.append('        bool taken = false; uint32_t tgt = 0; (void)taken; (void)tgt;')
            decl.append('        uint32_t sCur = 0x10u, sStk = 0;')
            body = body[:k + 1] + decl + body[k + 1:]
            out.extend(body)
            i = j + 1
            continue
        i += 1
    return '\n'.join(out)


def main():
    args = sys.argv[1:]
    if args and args[0] == '--gen':
        out = args[1]
        src = args[2:] or [LIST]
        blocks = merge([read_blocks(p) for p in src])
        gen_files(blocks, out)
        return
    lists = [read_blocks(LIST)] if os.path.exists(LIST) else []
    before = len(lists[0]) if lists else 0
    lists += [read_blocks(p) for p in args]
    blocks = merge(lists)
    write_blocks(LIST, blocks)
    print("%d blocks (%d new) in %s" % (len(blocks), len(blocks) - before, LIST))
    print("run recomp.bat to rebuild with them")


if __name__ == "__main__":
    main()
